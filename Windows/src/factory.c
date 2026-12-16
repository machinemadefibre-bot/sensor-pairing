#include "factory.h"
#include "draw.h"
#include <winspool.h>
#include <stdlib.h>

enum {
    PRINTER_FAILED=20, START_FAILED, PRINT_UNCERTAIN,
    REPORT_FAILED, REPORT_UNCERTAIN, SUBMITTED_WITHOUT_REPORT
};

typedef struct {
    HANDLE file;
    LARGE_INTEGER offset;
    const char *stage;
    int id;
    size_t pages,labels,codes,completed;
    DWORD error;
    bool aborted;
} Receipt;

static bool write_bytes(HANDLE file,const char *data,DWORD length){
    DWORD written;
    return WriteFile(file,data,length,&written,NULL) && written==length;
}

static bool write_name(HANDLE file,const wchar_t *name){
    int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,name,-1,NULL,0,NULL,NULL);
    if(!n)return false;
    char *s=malloc((size_t)n);
    if(!s)return false;
    bool ok=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,name,-1,s,n,NULL,NULL)==n;
    int start=0;
    for(int i=0;ok && i<n-1;i++){
        unsigned char c=(unsigned char)s[i];
        if(c<32 || c=='"' || c=='\\'){
            char escape[7];
            snprintf(escape,sizeof(escape),"\\u%04x",(unsigned)c);
            ok=write_bytes(file,s+start,(DWORD)(i-start)) && write_bytes(file,escape,6);
            start=i+1;
        }
    }
    ok=ok && write_bytes(file,s+start,(DWORD)(n-1-start));
    free(s);
    return ok;
}

/* The exclusive file and the immutable name prefix survive a lost process. */
static bool begin_receipt(Receipt *r,const wchar_t *printer,const wchar_t *order){
    static const char a[]="{\"order\":\"",b[]="\",\"printer\":\"",c[]="\",";
    return GetFileType(r->file)==FILE_TYPE_DISK &&
        write_bytes(r->file,a,sizeof(a)-1) && write_name(r->file,order) &&
        write_bytes(r->file,b,sizeof(b)-1) && write_name(r->file,printer) &&
        write_bytes(r->file,c,sizeof(c)-1) &&
        SetFilePointerEx(r->file,(LARGE_INTEGER){0},&r->offset,FILE_CURRENT);
}

static bool checkpoint(const Receipt *r,int status){
    char tail[320];
    const char *submitted=status==0?"true":r->id || status==REPORT_UNCERTAIN?"null":"false";
    int length=snprintf(tail,sizeof(tail),
        "\"status\":%d,\"stage\":\"%s\",\"submitted\":%s,\"jobId\":%d,"
        "\"pages\":%zu,\"labels\":%zu,\"qrCodes\":%zu,\"pagesCompleted\":%zu,"
        "\"win32Error\":%lu,\"aborted\":%s}\n",
        status,r->stage,submitted,r->id,r->pages,r->labels,r->codes,r->completed,
        r->error,r->aborted?"true":"false");
    return length>0 && (size_t)length<sizeof(tail) &&
        SetFilePointerEx(r->file,r->offset,NULL,FILE_BEGIN) &&
        write_bytes(r->file,tail,(DWORD)length) &&
        SetEndOfFile(r->file) && FlushFileBuffers(r->file);
}

static void stage(Receipt *r,const char *name){
    r->stage=name;
    SetLastError(ERROR_SUCCESS);
}

/* Merge this job's sheet settings with the driver's private DEVMODE. */
static HDC printer_dc(Receipt *r,wchar_t *name){
    HANDLE printer;
    stage(r,"openPrinter");
    if(!OpenPrinterW(name,&printer,NULL)){
        r->error=GetLastError();
        return NULL;
    }
    stage(r,"documentProperties");
    LONG bytes=DocumentPropertiesW(NULL,printer,name,NULL,NULL,0);
    DEVMODEW *mode=bytes>0?calloc(1,max((size_t)bytes,sizeof(*mode))):NULL;
    HDC dc=NULL;
    if(mode && DocumentPropertiesW(NULL,printer,name,mode,NULL,DM_OUT_BUFFER)==IDOK){
        mode->dmFields=DM_ORIENTATION|DM_PAPERSIZE|DM_COPIES|DM_SCALE|DM_DUPLEX;
        mode->dmOrientation=DMORIENT_PORTRAIT;
        mode->dmPaperSize=DMPAPER_A4;
        mode->dmCopies=1;
        mode->dmScale=100;
        mode->dmDuplex=DMDUP_SIMPLEX;
        if(DocumentPropertiesW(NULL,printer,name,mode,mode,DM_IN_BUFFER|DM_OUT_BUFFER)==IDOK){
            stage(r,"createDC");
            dc=CreateDCW(NULL,name,NULL,mode);
        }
    }
    if(!dc)r->error=bytes>0 && !mode?ERROR_NOT_ENOUGH_MEMORY:GetLastError();
    free(mode);
    ClosePrinter(printer);
    return dc;
}

static int submit(Receipt *r,HDC dc,const wchar_t *order,const Job *job){
    DOCINFOW info={.cbSize=sizeof(info),.lpszDocName=order};
    stage(r,"startDoc");
    int id=StartDocW(dc,&info);
    if(id<=0){
        r->error=GetLastError();
        return START_FAILED;
    }
    r->id=id;
    stage(r,"report");
    int status=REPORT_UNCERTAIN;
    if(!checkpoint(r,status))goto abort;
    status=PRINT_UNCERTAIN;
    for(;r->completed<r->pages;r->completed++){
        stage(r,"startPage");
        if(StartPage(dc)<=0)goto abort;
        stage(r,"draw");
        if(!draw_stickers(dc,job,r->completed))goto abort;
        stage(r,"endPage");
        if(EndPage(dc)<=0)goto abort;
    }
    stage(r,"endDoc");
    if(EndDoc(dc)>0){
        r->stage="submitted";
        return 0;
    }
abort:
    r->error=GetLastError();
    r->aborted=AbortDoc(dc)>0;
    return status;
}

int factory_print(const wchar_t *printer,const wchar_t *order,const wchar_t *report,
                  const Job *job,int status){
    if(!report || !*report)return 2;
    if(!printer)printer=L"";
    if(!order)order=L"";
    if(!status && (!*printer || !*order || !job))status=2;
    Receipt r={.stage="input"};
    r.file=CreateFileW(report,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(r.file==INVALID_HANDLE_VALUE)return REPORT_FAILED;
    bool ok=begin_receipt(&r,printer,order);
    if(ok && !status){
        r.pages=pages(job);
        r.labels=sticker_count(job);
        r.codes=qr_count(job);
        r.stage="pending";
        ok=checkpoint(&r,REPORT_UNCERTAIN);
        if(ok){
            HDC dc=printer_dc(&r,(wchar_t *)printer);
            status=dc?submit(&r,dc,order,job):PRINTER_FAILED;
            if(dc)DeleteDC(dc);
        }
    }
    ok=ok && checkpoint(&r,status);
    if(!CloseHandle(r.file) || !ok){
        if(!r.id)return REPORT_FAILED;
        return status?REPORT_UNCERTAIN:SUBMITTED_WITHOUT_REPORT;
    }
    return status;
}
