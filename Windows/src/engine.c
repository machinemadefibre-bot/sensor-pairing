/* No file or network imports. The interpreter loads only the built-in module. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include "wasm3.h"
#include "job.h"

extern IMAGE_DOS_HEADER __ImageBase;
static IM3Environment int_encoding_call_own_im3Environment_val_hdl_environment_x;
static IM3Runtime int_encoding_call_own_im3Runtime_val_hdl_runtime_x;
static IM3Function int_encoding_call_bor_im3Function_val_hdl_encoder_x;
static uint32_t int_encoding_call_x_u32_val_off_inputOffset_byte;

void ext_encoding_call_deinitialize_encoder_x_x_void_x(void){
    if(int_encoding_call_own_im3Runtime_val_hdl_runtime_x)m3_FreeRuntime(int_encoding_call_own_im3Runtime_val_hdl_runtime_x);
    if(int_encoding_call_own_im3Environment_val_hdl_environment_x)
        m3_FreeEnvironment(int_encoding_call_own_im3Environment_val_hdl_environment_x);
    int_encoding_call_own_im3Runtime_val_hdl_runtime_x=NULL;int_encoding_call_own_im3Environment_val_hdl_environment_x=NULL;
}

int ext_encoding_call_initialize_encoder_x_x_int_x(void){
    HMODULE loc_encoding_call_bor_hmodule_val_hdl_executableModule_x=(HMODULE)&__ImageBase;
    HRSRC loc_encoding_call_bor_hrsrc_val_hdl_moduleResource_x =
        FindResourceW(loc_encoding_call_bor_hmodule_val_hdl_executableModule_x, MAKEINTRESOURCEW(101), MAKEINTRESOURCEW(10));
    HGLOBAL loc_encoding_call_bor_hglobal_val_hdl_resourceMemory_x =
        LoadResource(loc_encoding_call_bor_hmodule_val_hdl_executableModule_x, loc_encoding_call_bor_hrsrc_val_hdl_moduleResource_x);
    const uint8_t *loc_encoding_call_bor_u8_ptrC_res_moduleBytecode_byte =
        LockResource(loc_encoding_call_bor_hglobal_val_hdl_resourceMemory_x);
    if (!loc_encoding_call_bor_u8_ptrC_res_moduleBytecode_byte)return 1;
    int_encoding_call_own_im3Environment_val_hdl_environment_x=m3_NewEnvironment();
    if(!int_encoding_call_own_im3Environment_val_hdl_environment_x)return 2;
    int_encoding_call_own_im3Runtime_val_hdl_runtime_x =
        m3_NewRuntime(int_encoding_call_own_im3Environment_val_hdl_environment_x, 256 * 1024, NULL);
    if(!int_encoding_call_own_im3Runtime_val_hdl_runtime_x)return 3;
    IM3Module loc_encoding_call_bor_im3Module_val_hdl_module_x;
    if(m3_ParseModule(int_encoding_call_own_im3Environment_val_hdl_environment_x,
           &loc_encoding_call_bor_im3Module_val_hdl_module_x,
           loc_encoding_call_bor_u8_ptrC_res_moduleBytecode_byte,
           SizeofResource(
               loc_encoding_call_bor_hmodule_val_hdl_executableModule_x, loc_encoding_call_bor_hrsrc_val_hdl_moduleResource_x)))
        return 4;
    if(m3_LoadModule(int_encoding_call_own_im3Runtime_val_hdl_runtime_x,loc_encoding_call_bor_im3Module_val_hdl_module_x)){
        m3_FreeModule(loc_encoding_call_bor_im3Module_val_hdl_module_x);return 5;
    }
    IM3Function loc_encoding_call_bor_im3Function_val_hdl_inputFunction_x;
    if(m3_FindFunction(
           &loc_encoding_call_bor_im3Function_val_hdl_inputFunction_x, int_encoding_call_own_im3Runtime_val_hdl_runtime_x, "input") ||
        m3_FindFunction(
            &int_encoding_call_bor_im3Function_val_hdl_encoder_x, int_encoding_call_own_im3Runtime_val_hdl_runtime_x, "encode") ||
        m3_CallV(loc_encoding_call_bor_im3Function_val_hdl_inputFunction_x) ||
        m3_GetResultsV(loc_encoding_call_bor_im3Function_val_hdl_inputFunction_x, &int_encoding_call_x_u32_val_off_inputOffset_byte))
        return 6;
    return 0;
}

bool ext_encoding_call_encode_matrixCode_x_x_bool_x(unsigned char *prm_encoding_call_bor_uChr_ptr_out_destinationBuffer_byte,
    const char *prm_encoding_call_bor_char_ptrC_in_codeText_byte,
    bool prm_encoding_call_x_bool_val_flag_hasEnhancedCorrection_x,
    bool prm_encoding_call_x_bool_val_flag_isMarker_x) {
    size_t loc_encoding_call_x_size_val_len_length_byte=strlen(prm_encoding_call_bor_char_ptrC_in_codeText_byte);
    uint32_t loc_encoding_call_x_u32_val_cap_memoryCapacity_byte,loc_encoding_call_x_u32_val_off_resultOffset_byte;
    uint8_t *loc_encoding_call_bor_u8_ptr_res_linearMemory_byte =
        m3_GetMemory(int_encoding_call_own_im3Runtime_val_hdl_runtime_x, &loc_encoding_call_x_u32_val_cap_memoryCapacity_byte, 0);
    if(!loc_encoding_call_bor_u8_ptr_res_linearMemory_byte ||
        loc_encoding_call_x_size_val_len_length_byte > file_job_call_x_int_val_cnst_maximumCodeLength_byte ||
        loc_encoding_call_x_u32_val_cap_memoryCapacity_byte < int_encoding_call_x_u32_val_off_inputOffset_byte ||
        loc_encoding_call_x_size_val_len_length_byte >
            loc_encoding_call_x_u32_val_cap_memoryCapacity_byte - int_encoding_call_x_u32_val_off_inputOffset_byte)
        return false;
    memcpy(loc_encoding_call_bor_u8_ptr_res_linearMemory_byte + int_encoding_call_x_u32_val_off_inputOffset_byte,
        prm_encoding_call_bor_char_ptrC_in_codeText_byte,
        loc_encoding_call_x_size_val_len_length_byte);
    if(m3_CallV(int_encoding_call_bor_im3Function_val_hdl_encoder_x,
           (uint32_t)loc_encoding_call_x_size_val_len_length_byte,
           (uint32_t)prm_encoding_call_x_bool_val_flag_hasEnhancedCorrection_x + 2u * prm_encoding_call_x_bool_val_flag_isMarker_x) ||
        m3_GetResultsV(int_encoding_call_bor_im3Function_val_hdl_encoder_x, &loc_encoding_call_x_u32_val_off_resultOffset_byte) ||
        !loc_encoding_call_x_u32_val_off_resultOffset_byte)
        return false;
    loc_encoding_call_bor_u8_ptr_res_linearMemory_byte =
        m3_GetMemory(int_encoding_call_own_im3Runtime_val_hdl_runtime_x, &loc_encoding_call_x_u32_val_cap_memoryCapacity_byte, 0);
    if(loc_encoding_call_x_u32_val_cap_memoryCapacity_byte < loc_encoding_call_x_u32_val_off_resultOffset_byte ||
        loc_encoding_call_x_u32_val_cap_memoryCapacity_byte - loc_encoding_call_x_u32_val_off_resultOffset_byte <
            file_job_call_x_int_val_cnst_maximumCodeLength_byte)
        return false;
    memcpy(prm_encoding_call_bor_uChr_ptr_out_destinationBuffer_byte,
        loc_encoding_call_bor_u8_ptr_res_linearMemory_byte + loc_encoding_call_x_u32_val_off_resultOffset_byte,
        file_job_call_x_int_val_cnst_maximumCodeLength_byte);
    return true;
}
