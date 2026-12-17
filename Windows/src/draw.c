#include "draw.h"
#include <math.h>

#define WHITE RGB(255,255,255)
#define INK RGB(27,31,32)
static const COLORREF phase[]={RGB(247,190,42), RGB(41,186,96), RGB(243,73,60)};
static int px(const Page *p,double a){return (int)lround(a*p->scale);}
static void block(Page *p,double x,double y,double w,double h,COLORREF color){
    RECT r={px(p,x),px(p,y),px(p,x+w),px(p,y+h)};
    if(SetDCBrushColor(p->dc,color)==CLR_INVALID ||
       !FillRect(p->dc,&r,(HBRUSH)GetStockObject(DC_BRUSH)))p->failed=true;
}
static HFONT internal_draw_callerThread_transferred_HFONT_function_create_font_x(int parameter_draw_callerThread_x_int_value_size_height_px){
    return CreateFontW(-parameter_draw_callerThread_x_int_value_size_height_px,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,
        DEFAULT_PITCH,L"Microsoft YaHei UI");
}

static void text(Page *p,double x,double y,double w,double h,const wchar_t *str,COLORREF color){
    RECT r={px(p,x-w/2),px(p,y-h),px(p,x+w/2),px(p,y+h)};
    HFONT f=internal_draw_callerThread_transferred_HFONT_function_create_font_x(px(p,h));
    HGDIOBJ old=SelectObject(p->dc,f);
    SetTextColor(p->dc,color);
    if(!DrawTextW(p->dc,str,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX|DT_END_ELLIPSIS))
        p->failed=true;
    SelectObject(p->dc,old);
    DeleteObject(f);
}

static void internal_draw_callerThread_x_void_function_paint_position_x(
        Page *parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x,const wchar_t *parameter_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x,double parameter_draw_callerThread_x_double_value_coord_x_mm,double parameter_draw_callerThread_x_double_value_coord_y_mm){
    /* Intersect the slot caption with the gap between the corner labels.
       Retain the slot centre whenever the measured text fits on both sides. */
    double local_draw_callerThread_x_double_value_size_pad_mm=parameter_draw_callerThread_x_double_value_coord_y_mm+5>parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->cy+170-34?35:0;
    double local_draw_callerThread_x_double_value_size_left_mm=fmax(parameter_draw_callerThread_x_double_value_coord_x_mm-32.5,parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->cx-130+local_draw_callerThread_x_double_value_size_pad_mm);
    double local_draw_callerThread_x_double_value_size_right_mm=fmin(parameter_draw_callerThread_x_double_value_coord_x_mm+32.5,parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->cx+130-local_draw_callerThread_x_double_value_size_pad_mm);
    double local_draw_callerThread_x_double_value_size_width_mm=local_draw_callerThread_x_double_value_size_right_mm-local_draw_callerThread_x_double_value_size_left_mm;
    double local_draw_callerThread_x_double_value_size_half_mm;
    int local_draw_callerThread_x_int_value_size_font_px=px(parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x,5);
    for(;;){
        HFONT local_draw_callerThread_owned_HFONT_value_font_face_x=internal_draw_callerThread_transferred_HFONT_function_create_font_x(local_draw_callerThread_x_int_value_size_font_px);
        HGDIOBJ local_draw_callerThread_borrowed_HGDIOBJ_value_font_old_x=SelectObject(parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->dc,local_draw_callerThread_owned_HFONT_value_font_face_x);
        SIZE local_draw_callerThread_x_SIZE_value_size_extent_px={0};
        GetTextExtentPoint32W(parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->dc,parameter_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x,(int)wcslen(parameter_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x),&local_draw_callerThread_x_SIZE_value_size_extent_px);
        SelectObject(parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->dc,local_draw_callerThread_borrowed_HGDIOBJ_value_font_old_x);
        DeleteObject(local_draw_callerThread_owned_HFONT_value_font_face_x);
        local_draw_callerThread_x_double_value_size_half_mm=local_draw_callerThread_x_SIZE_value_size_extent_px.cx/(2*parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->scale)+.5;
        if(2*local_draw_callerThread_x_double_value_size_half_mm<=local_draw_callerThread_x_double_value_size_width_mm)break;
        if(local_draw_callerThread_x_int_value_size_font_px==1){local_draw_callerThread_x_double_value_size_half_mm=local_draw_callerThread_x_double_value_size_width_mm/2;break;}
        local_draw_callerThread_x_int_value_size_font_px=(int)fmax(1.,floor(local_draw_callerThread_x_int_value_size_font_px*(local_draw_callerThread_x_double_value_size_width_mm-1)*parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->scale/local_draw_callerThread_x_SIZE_value_size_extent_px.cx));
    }
    double local_draw_callerThread_x_double_value_size_height_mm=local_draw_callerThread_x_int_value_size_font_px/parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x->scale;
    double local_draw_callerThread_x_double_value_size_center_mm=fmin(local_draw_callerThread_x_double_value_size_right_mm-local_draw_callerThread_x_double_value_size_half_mm,fmax(local_draw_callerThread_x_double_value_size_left_mm+local_draw_callerThread_x_double_value_size_half_mm,parameter_draw_callerThread_x_double_value_coord_x_mm));
    text(parameter_draw_callerThread_borrowed_structPage_ptr_page_page_x,local_draw_callerThread_x_double_value_size_center_mm,parameter_draw_callerThread_x_double_value_coord_y_mm,2*local_draw_callerThread_x_double_value_size_half_mm,local_draw_callerThread_x_double_value_size_height_mm,parameter_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x,WHITE);
}

static void code(Page *p, const Code *c, double x,double y, bool anchor,bool face,bool parameter_draw_callerThread_x_bool_value_flag_bound_x) {
    if(!c->text) return;
    LabelSize size=parameter_draw_callerThread_x_bool_value_flag_bound_x?(LabelSize){20,3}:label_size(anchor);
    double side=size.ink,cut=cut_size(size);
    if(!p->vector)block(p,x-cut/2,y-cut/2,cut,cut,WHITE);
    if(!face)return;
    int n=c->bits[0];
    double u=side/n;
    for(int row=0;row<n;row++){
        int col=0;
        while(col<n){
            if(!cell(c->bits,col,row)){col++;continue;}
            int start=col;
            do {col++;} while(col<n && cell(c->bits,col,row));
            double l=x-side/2+start*u,t=y-side/2+row*u;
            if(p->vector)fprintf(p->vector,"%.5f %.5f %.5f %.5f re\n",l,t,(col-start)*u,u);
            else block(p,l,t,(col-start)*u,u,RGB(0,0,0));
        }
    }
    if(p->vector)fputs("f\n",p->vector);
}

static void well(Page *p,double x,double y,double w,double h){
    SetDCBrushColor(p->dc,RGB(24,27,27));
    RoundRect(p->dc,px(p,x-w/2),px(p,y-h/2),px(p,x+w/2),px(p,y+h/2),px(p,10),px(p,10));
}

static void internal_draw_callerThread_x_void_function_paint_marker_x(Page *p,const Job *job,int i,double x,double y,bool parameter_draw_callerThread_x_bool_value_flag_cut_x){
    static const wchar_t *const position[]={L"左上 TL",L"右上 TR",L"右下 BR",L"左下 BL"};
    if(parameter_draw_callerThread_x_bool_value_flag_cut_x){
        int dx=px(p,x-13),rx=px(p,x+13),t=px(p,y-13),b=px(p,y+13);
        POINT local_draw_callerThread_owned_POINT_array_path_outline_x[]={{dx,t},{rx,t},{rx,b},{dx,b},{dx,t}};
        HGDIOBJ old=SelectObject(p->dc,GetStockObject(DC_PEN));
        SetDCPenColor(p->dc,RGB(154,154,154));
        if(!Polyline(p->dc,local_draw_callerThread_owned_POINT_array_path_outline_x,5))p->failed=true;
        SelectObject(p->dc,old);
    }
    wchar_t local_draw_callerThread_owned_wcharT_array_caption_cabinet_x[CODE_LIMIT+1];
    MultiByteToWideChar(CP_UTF8,0,job->member_job_callerThread_owned_char_ptr_caption_cabinet_x,-1,local_draw_callerThread_owned_wcharT_array_caption_cabinet_x,CODE_LIMIT+1);
    text(p,x,y-11.58,23,1.90,position[i],INK);
    text(p,x,y+11.58,23,internal_label_callerThread_x_double_function_size_caption_mm(job->member_job_callerThread_owned_char_ptr_caption_cabinet_x),local_draw_callerThread_owned_wcharT_array_caption_cabinet_x,INK);
}

static void tray(Page *p,const Job *job,bool parameter_draw_callerThread_x_bool_value_flag_premultiply_x){
    static const wchar_t *const names[][4]={
        {L"电缆头"}, {L"母排"}, {L"上触头",L"下触头"}, {L"上触头",L"下触头",L"电缆头"},
        {L"上动触头",L"上静触头",L"下动触头",L"下静触头"},
        {L"上触头",L"下触头",L"电缆头",L"母排"},
        {L"电缆头Ⅱ"}, {L"电缆头Ⅱ",L"电缆头Ⅲ"},
        {L"R1",L"R2",L"R3",L"R4"}
    };
    int pattern=job->cfg.pattern;
    double x=p->cx-130,y=p->cy-170;
    block(p,x,y,260,340,RGB(51,57,57));
    well(p,x+130,y+29,70,23);
    text(p,x+130,y+10,110,4.5,L"采集器   /   GW",WHITE);
    block(p,x+105,y+318,50,.25,WHITE);
    block(p,x+105,y+317,.2,2,WHITE);
    block(p,x+154.8,y+317,.2,2,WHITE);
    text(p,x+130,y+322,50,3,L"50 mm",WHITE);
    for(int col=0;col<3;col++){
        double cx=x+44+86*col;
        block(p,cx-33,y+47,66,9,phase[col]);
        wchar_t label[]={L'A'+col,L' ',L'相',0};
        text(p,cx,y+51.5,66,6,label,INK);
    }
    for(int i=0;i<4;i++){
        double cx=x+((i==1||i==2)?239:21),cy=y+(i>=2?319:21);
        code(p,job->codes+i,cx,cy,true,true,job->member_job_callerThread_owned_char_ptr_caption_cabinet_x!=NULL);
        if(job->member_job_callerThread_owned_char_ptr_caption_cabinet_x)internal_draw_callerThread_x_void_function_paint_marker_x(p,job,i,cx,cy,false);
    }
    code(p,job->codes+GATEWAY,x+130,y+29,false,true,false);
    for (int i=0;i<12;i++){
        int row=i/3,col=i%3;
        double cx=x+44+86*col,cy=y+83+65*row;
        well(p,cx,cy,66,45);
        wchar_t slot[]={L'A'+col,L'1'+row,0};
        text(p,cx-21,cy,20,6,slot,phase[col]);
        bool enabled=i<slots[pattern];
        const wchar_t *local_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x=job->member_job_callerThread_owned_wcharT_arrayPtr_caption_positions_x[i];
        if(local_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x)
            internal_draw_callerThread_x_void_function_paint_position_x(p,local_draw_callerThread_borrowed_wcharT_ptrConst_input_position_x,cx,cy+29);
        else text(p,cx,cy+29,65,5,enabled?names[pattern][row]:L"—",WHITE);
        if(!enabled)block(p,cx-4,cy,8,0.6,RGB(98,101,101));
        code(p,job->codes+SENSOR+i,cx,cy,false,true,false);
    }
    /* GDI leaves alpha undefined. Clip to R20 with one pixel of coverage.
       PNG needs straight RGBA, WinUI premultiplied BGRA. */
    GdiFlush();
    p->member_draw_callerThread_x_bool_value_flag_alpha_x=true;
    const int local_draw_callerThread_x_int_value_size_radius_px=px(p,20);
    const int local_draw_callerThread_x_int_value_offset_left_px=(p->width-px(p,260))/2;
    const int local_draw_callerThread_x_int_value_offset_top_px=(p->height-px(p,340))/2;
    unsigned char *local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x=p->pixels;
    for(int local_draw_callerThread_x_int_value_index_row_px=0;local_draw_callerThread_x_int_value_index_row_px<p->height;local_draw_callerThread_x_int_value_index_row_px++){
        int local_draw_callerThread_x_int_value_distance_vertical_px=local_draw_callerThread_x_int_value_offset_top_px+local_draw_callerThread_x_int_value_size_radius_px-min(local_draw_callerThread_x_int_value_index_row_px,p->height-1-local_draw_callerThread_x_int_value_index_row_px);
        for(int local_draw_callerThread_x_int_value_index_column_px=0;local_draw_callerThread_x_int_value_index_column_px<p->width;local_draw_callerThread_x_int_value_index_column_px++,local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x+=4){
            int local_draw_callerThread_x_int_value_distance_horizontal_px=local_draw_callerThread_x_int_value_offset_left_px+local_draw_callerThread_x_int_value_size_radius_px-min(local_draw_callerThread_x_int_value_index_column_px,p->width-1-local_draw_callerThread_x_int_value_index_column_px);
            int local_draw_callerThread_x_int_value_opacity_alpha_x=255;
            if(local_draw_callerThread_x_int_value_distance_horizontal_px>local_draw_callerThread_x_int_value_size_radius_px || local_draw_callerThread_x_int_value_distance_vertical_px>local_draw_callerThread_x_int_value_size_radius_px)local_draw_callerThread_x_int_value_opacity_alpha_x=0;
            else if(local_draw_callerThread_x_int_value_distance_horizontal_px>0 && local_draw_callerThread_x_int_value_distance_vertical_px>0){
                double local_draw_callerThread_x_double_value_ratio_coverage_x=
                    local_draw_callerThread_x_int_value_size_radius_px+.5-sqrt((local_draw_callerThread_x_int_value_distance_horizontal_px-.5)*(local_draw_callerThread_x_int_value_distance_horizontal_px-.5)+(local_draw_callerThread_x_int_value_distance_vertical_px-.5)*(local_draw_callerThread_x_int_value_distance_vertical_px-.5));
                local_draw_callerThread_x_int_value_opacity_alpha_x=(int)lround(255*fmin(1,fmax(0,local_draw_callerThread_x_double_value_ratio_coverage_x)));
            }
            local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x[3]=(unsigned char)local_draw_callerThread_x_int_value_opacity_alpha_x;
            if(local_draw_callerThread_x_int_value_opacity_alpha_x<255){
                if(parameter_draw_callerThread_x_bool_value_flag_premultiply_x){
                    for(int local_draw_callerThread_x_int_value_index_channel_x=0;local_draw_callerThread_x_int_value_index_channel_x<3;local_draw_callerThread_x_int_value_index_channel_x++)
                        local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x[local_draw_callerThread_x_int_value_index_channel_x]=(unsigned char)((local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x[local_draw_callerThread_x_int_value_index_channel_x]*local_draw_callerThread_x_int_value_opacity_alpha_x+127)/255);
                }else if(!local_draw_callerThread_x_int_value_opacity_alpha_x)memset(local_draw_callerThread_borrowed_unsignedChar_ptr_pixel_color_x,255,3);
            }
        }
    }
}

/* Physical dimensions and colours from the 12P_V1 tray artwork. */
static const COLORREF strip[]={RGB(242,193,58),RGB(5,131,84),RGB(205,55,50)};
#define TAG RGB(29,37,38)
static void slot_text(wchar_t *name,int index){
    if(index==GATEWAY){wcscpy(name,L"GW");return;}
    int i=index-SENSOR;
    name[0]=L'A'+i%PHASES;
    name[1]=L'1'+i/PHASES;
    name[2]=0;
}
static void slot_tag(Page *p,int index,double x,double y){
    wchar_t name[3];
    slot_text(name,index);
    block(p,x-8,y-2.9,16,5.8,TAG);
    if(index!=GATEWAY)block(p,x-6,y-1.7,1.6,3.4,strip[(index-SENSOR)%PHASES]);
    text(p,x+(index!=GATEWAY),y,12,3.7,name,WHITE);
}

static void accessories(Page *p,bool plate){
    for(int col=0;col<PHASES;col++){
        double x=42+63*col,y=plate?201:72;
        wchar_t name[]={L'A'+col,L' ',L'相',0};
        block(p,x-27,y-4.5,54,9,strip[col]);
        text(p,x,y,50,5.2,name,col?WHITE:TAG);
    }
    for(int row=0;row<ROWS;row++){
        double x=78+18*row,y=plate?235:194;
        wchar_t n[]={L'1'+row,0};
        block(p,x-3.8,y-17,7.6,34,TAG);
        text(p,x,y-9,7,4.3,L"第",WHITE);
        text(p,x,y,7,5.4,n,strip[0]);
        text(p,x,y+9,7,4.3,L"排",WHITE);
    }
    if(!plate){
        slot_tag(p,GATEWAY,105,29);
        for(int i=0;i<PHASES*ROWS;i++)
            slot_tag(p,SENSOR+i,42+63*(i%PHASES),95+20*(i/PHASES));
    }
}

static void identifier(Page *p,const Code *c,int index,bool plate,double x,double y){
    const char *id=c->text;
    size_t n=strlen(id);
    if(!strncmp(id,"YT|",3)){
        const char *part=strchr(id+3,'|');
        if(part){id=part+1;n=strcspn(id,"|");}
    }
    wchar_t line[CODE_LIMIT+32];
    int prefix;
    if(plate){
        wchar_t slot[3];
        slot_text(slot,index);
        prefix=swprintf(line,32,L"%ls  ",slot);
        slot_tag(p,index,x+26,y);
    }else prefix=swprintf(line,32,L"#%zu  ",c->source);
    int count=MultiByteToWideChar(CP_UTF8,0,id,(int)n,line+prefix,CODE_LIMIT);
    line[prefix+count]=0;
    text(p,x,y+13,plate?30:36,2.7,line,TAG);
}

static void labels(Page *p,const Job *job,size_t page,bool face){
    static const wchar_t *const position[]={L"TL  左上",L"TR  右上",L"BR  右下",L"BL  左下"};
    bool plate=job->cfg.mode==PLATE;
    bool trayParts=job->cfg.mode!=DEVICE;
    for(size_t i=0;i<PER_PAGE && page*PER_PAGE+i<job->count;i++){
        const Code *c=job->codes+page*PER_PAGE+i;
        if(!c->text)continue;
        bool anchor=trayParts && i<CORNERS;
        Center center=anchor?corner_center((int)i,plate):
            plate?plate_center((int)i,job->cfg.gw):
            (Center){29+38*(int)(i%SHEET_COLS),27+39*(int)(i/SHEET_COLS)};
        double x=center.x,y=center.y,s=cut_size(label_size(anchor))/2.;
        bool local_draw_callerThread_x_bool_value_flag_bound_x=anchor && job->member_job_callerThread_owned_char_ptr_caption_cabinet_x;
        if(!p->vector && !local_draw_callerThread_x_bool_value_flag_bound_x){
            for(int dx=-1;dx<=1;dx+=2)for(int dy=-1;dy<=1;dy+=2){
                double lx=x+dx*s,ly=y+dy*s;
                block(p,lx+(dx<0?-2.5:0.5),ly-.10,2,.20,INK);
                block(p,lx-.10,ly+(dy<0?-2.5:0.5),.20,2,INK);
            }
            if(anchor)text(p,x+(x<105?28:-28),y,23,4,position[i],TAG);
            else identifier(p,c,(int)i,plate,x,y);
        }
        code(p,c,x,y,anchor,face,local_draw_callerThread_x_bool_value_flag_bound_x);
        if(local_draw_callerThread_x_bool_value_flag_bound_x && !p->vector)internal_draw_callerThread_x_void_function_paint_marker_x(p,job,(int)i,x,y,true);
    }
    if(!p->vector){
        if(trayParts)accessories(p,plate);
        block(p,20,280,50,.25,INK);
        block(p,20,279,.2,2,INK);
        block(p,69.8,279,.2,2,INK);
        text(p,45,284,50,3,L"50 mm",INK);
    }
}
size_t pages(const Job *job){return (job->count+PER_PAGE-1)/PER_PAGE;}
void overlays(Page *p,const Job *job,size_t page,FILE *vector){
    p->vector=vector;
    labels(p,job,page,true);
}

/* The printer DC starts at the printable margin. Draw in units of 0.01 mm
   with the same physical paper origin and rectangles as the PDF. */
bool draw_stickers(HDC dc,const Job *job,size_t page){
    int saved=SaveDC(dc);
    if(!saved)return false;
    Page p={.dc=dc,.scale=100};
    bool ok=SetMapMode(dc,MM_ANISOTROPIC) && SetWindowExtEx(dc,2540,2540,NULL) &&
        SetViewportExtEx(dc,GetDeviceCaps(dc,LOGPIXELSX),GetDeviceCaps(dc,LOGPIXELSY),NULL) &&
        SetViewportOrgEx(dc,-GetDeviceCaps(dc,PHYSICALOFFSETX),-GetDeviceCaps(dc,PHYSICALOFFSETY),NULL) &&
        SetBkMode(dc,TRANSPARENT);
    if(ok)labels(&p,job,page,true);
    return RestoreDC(dc,saved) && ok && !p.failed;
}

static bool canvas(Page *p,int w,int h,int scale){
    *p=(Page){.width=w*scale,.height=h*scale,.scale=scale,.cx=w/2.,.cy=h/2.};
    BITMAPINFO info={.bmiHeader={.biSize=sizeof(BITMAPINFOHEADER),.biWidth=p->width,
        .biHeight=-p->height,.biPlanes=1,.biBitCount=32,.biCompression=BI_RGB}};
    p->dc=CreateCompatibleDC(NULL);
    if(!p->dc)return false;
    p->bitmap=CreateDIBSection(p->dc,&info,DIB_RGB_COLORS,(void**)&p->pixels,NULL,0);
    if(!p->bitmap){release_page(p);return false;}
    p->old=SelectObject(p->dc,p->bitmap);
    SelectObject(p->dc,GetStockObject(DC_BRUSH));
    SelectObject(p->dc,GetStockObject(NULL_PEN));
    SetBkMode(p->dc,TRANSPARENT);
    block(p,0,0,w,h,WHITE);
    return true;
}

bool draw_page(Page *p, const Job *job,size_t page,int scale,bool print){
    bool plate=job->cfg.mode==PLATE && !print;
    int w=plate?300:210,h=plate?400:297;
    if(!canvas(p,w,h,scale))return false;
    if(plate)tray(p,job,false);
    else labels(p,job,page,!print);
    GdiFlush();
    return true;
}

/* Draw directly into the same cropped area that is visible in the preview. */
bool draw_preview(Page *p,const Job *job,size_t page,bool stickers){
    size_t left=job->count-page*PER_PAGE;
    int mode=stickers && job->cfg.mode==PLATE?MARKS:job->cfg.mode;
    Preview area=preview_area(mode,(int)min(left,PER_PAGE));
    if(!canvas(p,area.width,area.height,area.scale))return false;
    if(mode==PLATE){tray(p,job,true);return true;}
    else{
        if(mode==DEVICE)SetViewportOrgEx(p->dc,-9*area.scale,-7*area.scale,NULL);
        labels(p,job,page,true);
    }
    GdiFlush();
    size_t bytes=(size_t)p->width*p->height*4;
    for(size_t i=3;i<bytes;i+=4)p->pixels[i]=255;
    return true;
}

void release_page(Page *p){
    if(p->old)SelectObject(p->dc,p->old);
    if(p->bitmap)DeleteObject(p->bitmap);
    if(p->dc)DeleteDC(p->dc);
    *p=(Page){0};
}
