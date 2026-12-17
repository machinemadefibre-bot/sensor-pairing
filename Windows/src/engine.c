/* No file or network imports. The interpreter loads only the built-in module. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include "wasm3.h"
#include "job.h"

extern IMAGE_DOS_HEADER __ImageBase;
static IM3Environment env;
static IM3Runtime runtime;
static IM3Function encoder;
static uint32_t buffer;

void end_engine(void){
    if(runtime)m3_FreeRuntime(runtime);
    if(env)m3_FreeEnvironment(env);
    runtime=NULL;env=NULL;
}

int start_engine(void){
    HMODULE image=(HMODULE)&__ImageBase;
    HRSRC res=FindResourceW(image,MAKEINTRESOURCEW(101),MAKEINTRESOURCEW(10));
    HGLOBAL global=LoadResource(image,res);
    const uint8_t *wasm=LockResource(global);
    if (!wasm)return 1;
    env=m3_NewEnvironment();
    if(!env)return 2;
    runtime=m3_NewRuntime(env,256*1024,NULL);
    if(!runtime)return 3;
    IM3Module module;
    if(m3_ParseModule(env,&module,wasm,SizeofResource(image,res)))return 4;
    if(m3_LoadModule(runtime,module)){
        m3_FreeModule(module);return 5;
    }
    IM3Function input;
    if(m3_FindFunction(&input,runtime,"input") ||
       m3_FindFunction(&encoder,runtime,"encode") ||
       m3_CallV(input) || m3_GetResultsV(input,&buffer))return 6;
    return 0;
}

bool qr_make(unsigned char *dst,const char *text,bool quality,bool parameter_qr_callerThread_x_bool_value_flag_marker_x){
    size_t n=strlen(text);
    uint32_t size,offset;
    uint8_t *mem=m3_GetMemory(runtime,&size,0);
    if(!mem || n>CODE_LIMIT || size<buffer || n>size-buffer)return false;
    memcpy(mem+buffer,text,n);
    if(m3_CallV(encoder,(uint32_t)n,(uint32_t)quality+2u*parameter_qr_callerThread_x_bool_value_flag_marker_x) ||
       m3_GetResultsV(encoder,&offset) || !offset)return false;
    mem=m3_GetMemory(runtime,&size,0);
    if(size<offset || size-offset<CODE_LIMIT)return false;
    memcpy(dst,mem+offset,CODE_LIMIT);
    return true;
}
