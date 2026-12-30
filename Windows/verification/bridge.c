/* Exercise the production C interface with resource faults isolated to this driver. */
#include "label.h"
#include "draw.h"
#include "wasm3.h"
#include <assert.h>
#include <stdlib.h>
#include <zlib.h>
static int int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem,
    int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem, int_testBridge_call_x_int_val_flag_shouldFailCompression_x;
static int int_testBridge_call_x_int_val_res_setupFailureStage_x;
IM3Environment __real_m3_NewEnvironment(void);
IM3Runtime __real_m3_NewRuntime(IM3Environment,uint32_t,void *);
M3Result __real_m3_LoadModule(IM3Runtime,IM3Module);
IM3Environment __wrap_m3_NewEnvironment(void){
    return int_testBridge_call_x_int_val_res_setupFailureStage_x==1?NULL:__real_m3_NewEnvironment();
}
IM3Runtime __wrap_m3_NewRuntime(IM3Environment prm_testBridge_call_bor_im3Environment_val_hdl_environment_x,
    uint32_t prm_testBridge_call_x_u32_val_size_stackSize_byte,
    void *prm_testBridge_call_bor_void_ptr_io_userContext_x) {
    return int_testBridge_call_x_int_val_res_setupFailureStage_x == 2
               ? NULL
               : __real_m3_NewRuntime(prm_testBridge_call_bor_im3Environment_val_hdl_environment_x,
                     prm_testBridge_call_x_u32_val_size_stackSize_byte,
                     prm_testBridge_call_bor_void_ptr_io_userContext_x);
}
M3Result __wrap_m3_LoadModule(
    IM3Runtime prm_testBridge_call_bor_im3Runtime_val_hdl_runtime_x, IM3Module prm_testBridge_call_bor_im3Module_val_hdl_module_x) {
    return int_testBridge_call_x_int_val_res_setupFailureStage_x == 3
               ? "test load failure"
               : __real_m3_LoadModule(
                     prm_testBridge_call_bor_im3Runtime_val_hdl_runtime_x, prm_testBridge_call_bor_im3Module_val_hdl_module_x);
}
void *__real_malloc(size_t);
void *__real_calloc(size_t,size_t);
int __real_compress2(Bytef*,uLongf*,const Bytef*,uLong,int);
void *__wrap_malloc(size_t prm_testJob_call_x_size_val_len_length_byte) {
    if(int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem &&
        !--int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem)
        return NULL;
    return __real_malloc(prm_testJob_call_x_size_val_len_length_byte);
}
void *__wrap_calloc(
    size_t prm_testJob_call_x_size_val_cnt_elementCount_elem, size_t prm_testJob_call_x_size_val_size_elementSize_byte) {
    if(int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem &&
        !--int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem)
        return NULL;
    return __real_calloc(prm_testJob_call_x_size_val_cnt_elementCount_elem, prm_testJob_call_x_size_val_size_elementSize_byte);
}
int __wrap_compress2(Bytef *prm_testBridge_call_bor_bytef_ptr_io_destinationBuffer_byte,
    uLongf *prm_testBridge_call_bor_uLongf_ptr_len_destinationLength_byte,
    const Bytef *prm_testBridge_call_bor_bytef_ptrC_in_sourceBuffer_byte,
    uLong prm_testBridge_call_x_uLong_val_len_sourceLength_byte,
    int prm_testBridge_call_x_int_val_in_compressionLevel_x) {
    return int_testBridge_call_x_int_val_flag_shouldFailCompression_x
               ? Z_MEM_ERROR
               : __real_compress2(prm_testBridge_call_bor_bytef_ptr_io_destinationBuffer_byte,
                     prm_testBridge_call_bor_uLongf_ptr_len_destinationLength_byte,
                     prm_testBridge_call_bor_bytef_ptrC_in_sourceBuffer_byte,
                     prm_testBridge_call_x_uLong_val_len_sourceLength_byte,
                     prm_testBridge_call_x_int_val_in_compressionLevel_x);
}
int main(void){
    for(int_testBridge_call_x_int_val_res_setupFailureStage_x = 3; int_testBridge_call_x_int_val_res_setupFailureStage_x;
        int_testBridge_call_x_int_val_res_setupFailureStage_x--)
        assert(label_start() != 0);
    assert(!label_start());
    assert(label_slots(file_job_call_x_int_val_cnst_fifteenPointSecondPass_x) == -3 &&
           label_slots(file_job_call_x_int_val_cnst_eighteenPointSecondPass_x) == -6 &&
           label_slots(file_job_call_x_int_val_cnst_twelvePointCombined_x) == 12);
    assert(!label_slots(-1) && label_page_size()==35);
    int loc_testBridge_call_x_int_val_size_width_px, loc_testBridge_call_x_int_val_size_height_px;
    char loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte[] = "",
         loc_testBridge_call_own_char_arr2_buffer_slotIdentifier_byte[] = "A";
    extern int label_device_sizes(void);
    char loc_testBridge_call_own_char_arr_buffer_dualManifest_byte[] = "YT|S1|123\t卡扣\n-\nYT|S2|234";
    assert(!label_build(file_job_call_x_int_val_cnst_plateMode_x, file_job_call_x_int_val_cnst_frontLayout_x, 0, 0, 0, loc_testBridge_call_own_char_arr_buffer_dualManifest_byte));
    assert(label_device_sizes()==3 && label_sticker_count()==2 && !strcmp(label_text(0),"MOLD|FRONT16|TL"));
    assert(label_preview(0,&loc_testBridge_call_x_int_val_size_width_px,&loc_testBridge_call_x_int_val_size_height_px));
    assert(loc_testBridge_call_x_int_val_size_width_px==1380 && loc_testBridge_call_x_int_val_size_height_px==1536);
    assert(label_dimensions(2, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) == 20 &&
           loc_testBridge_call_x_int_val_size_width_px == 3 && loc_testBridge_call_x_int_val_size_height_px == 26);
    assert(!label_build_cabinet(
        file_job_call_x_int_val_cnst_markerMode_x, 0, 0, 0, 0, loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte, "柜:A"));
    assert(!strcmp(label_text(0),"V3:TL:5:柜:A") && !strcmp(label_text(3),"V3:BL:5:柜:A"));
    assert(!label_build(file_job_call_x_int_val_cnst_plateMode_x,
        file_job_call_x_int_val_cnst_fifteenPointSecondPass_x,
        0,
        1,
        0,
        loc_testBridge_call_own_char_arr2_buffer_slotIdentifier_byte));
    assert(!label_text(4) && !strcmp(label_text(5),"YT|S2|A"));
    assert(label_preview(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px == 1290 && loc_testBridge_call_x_int_val_size_height_px == 1536);
    assert(label_sticker_count() == 13 &&
           label_stickers(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px == 1470 && loc_testBridge_call_x_int_val_size_height_px == 2079);
    char loc_testBridge_call_own_char_arr9_buffer_trayManifest_byte[]="GW\nA\n-\nB";
    assert(!label_build(file_job_call_x_int_val_cnst_plateMode_x,
        file_job_call_x_int_val_cnst_twelvePointCombined_x,
        0,
        1,
        0,
        loc_testBridge_call_own_char_arr9_buffer_trayManifest_byte));
    assert(label_sticker_count() == 17 &&
           label_stickers(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px == 1470 && loc_testBridge_call_x_int_val_size_height_px == 2079);
    assert(label_save(L"build/bridge-plate.pdf",file_graphics_call_x_int_val_cnst_portableDocumentFormat_x,0));
    assert(!label_build(file_job_call_x_int_val_cnst_plateMode_x,
        file_job_call_x_int_val_cnst_threePointCable_x,
        0,
        0,
        0,
        loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte));
    assert(label_sticker_count() == 11 &&
           label_save(L"build/bridge-empty.pdf", file_graphics_call_x_int_val_cnst_portableDocumentFormat_x, 0));
    assert(!label_save(L"bad.svg",file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x,0));
    assert(label_build(
               file_job_call_x_int_val_cnst_deviceMode_x, 0, 0, 0, 0, loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte) &&
           !label_count());
    assert(!label_sticker_count() && !label_save(L"empty.pdf",file_graphics_call_x_int_val_cnst_portableDocumentFormat_x,0));
    assert(!label_preview(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           !loc_testBridge_call_x_int_val_size_width_px && !loc_testBridge_call_x_int_val_size_height_px && !label_pages());
    assert(label_build(
               file_job_call_x_int_val_cnst_deviceMode_x, 0, -1, 0, 0, loc_testBridge_call_own_char_arr2_buffer_slotIdentifier_byte) &&
           label_build(
               file_job_call_x_int_val_cnst_plateMode_x, -1, 0, 0, 0, loc_testBridge_call_own_char_arr2_buffer_slotIdentifier_byte));
    assert(label_build(-1, 0, 0, 0, 0, loc_testBridge_call_own_char_arr2_buffer_slotIdentifier_byte) &&
           label_build(file_job_call_x_int_val_cnst_markerMode_x, 0, 0, 0, 0, NULL));
    char loc_testBridge_call_own_char_arr16_buffer_rawManifest_byte[]="YT|raw\noriginal";
    assert(!label_build(
               file_job_call_x_int_val_cnst_deviceMode_x, 0, 5, 0, 0, loc_testBridge_call_own_char_arr16_buffer_rawManifest_byte) &&
           label_sticker_count() == 2);
    assert(label_stickers(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px > loc_testBridge_call_x_int_val_size_height_px);
    char loc_testBridge_call_own_char_arr73_buffer_multiplePageManifest_byte[2 * (file_job_call_x_int_val_cnst_labelCountPerPage_elem +
                                                                                     1) +
                                                                             1];
    for(int loc_testBridge_call_x_int_val_idx_codeIndex_elem = 0;
        loc_testBridge_call_x_int_val_idx_codeIndex_elem < file_job_call_x_int_val_cnst_labelCountPerPage_elem + 1;
        loc_testBridge_call_x_int_val_idx_codeIndex_elem++)
        memcpy(
            loc_testBridge_call_own_char_arr73_buffer_multiplePageManifest_byte + 2 * loc_testBridge_call_x_int_val_idx_codeIndex_elem,
            "A\n",
            2);
    loc_testBridge_call_own_char_arr73_buffer_multiplePageManifest_byte
        [sizeof loc_testBridge_call_own_char_arr73_buffer_multiplePageManifest_byte - 1] = 0;
    assert(!label_build(
        file_job_call_x_int_val_cnst_deviceMode_x, 0, 0, 0, 1, loc_testBridge_call_own_char_arr73_buffer_multiplePageManifest_byte));
    assert(label_pages()==2 && label_count()==36 && !label_text(-1));
    assert(label_preview(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px < loc_testBridge_call_x_int_val_size_height_px);
    const unsigned char *loc_testBridge_call_bor_uChr_ptrC_res_pixelBuffer_byte =
        label_preview(1, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px);
    assert(loc_testBridge_call_bor_uChr_ptrC_res_pixelBuffer_byte && loc_testBridge_call_x_int_val_size_width_px == 1560 &&
           loc_testBridge_call_x_int_val_size_height_px == loc_testBridge_call_x_int_val_size_width_px &&
           loc_testBridge_call_bor_uChr_ptrC_res_pixelBuffer_byte[3] == 255);
    assert(!label_save(L"bad.svg", file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x, 36) &&
           !label_save(L"bad.png", file_graphics_call_x_int_val_cnst_portableNetworkGraphic_x, 2));
    assert(label_save(L"bad.svg",file_graphics_call_x_int_val_cnst_portableDocumentFormat_x,0)==-1 && label_save(L"bad.svg",-1,0)==-1);
    assert(label_save(L"build/bridge-last.svg",file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x,35)==1);
    int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem = 1;
    assert(label_build(
        file_job_call_x_int_val_cnst_markerMode_x, 0, 0, 0, 0, loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte));
    int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem = 1;
    assert(label_build(
        file_job_call_x_int_val_cnst_markerMode_x, 0, 0, 0, 0, loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte));
    assert(!label_build(file_job_call_x_int_val_cnst_markerMode_x,0,0,0,0,loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte));
    assert(label_preview(0, &loc_testBridge_call_x_int_val_size_width_px, &loc_testBridge_call_x_int_val_size_height_px) &&
           loc_testBridge_call_x_int_val_size_width_px == 1470 && loc_testBridge_call_x_int_val_size_height_px == 2079);
    assert(label_sticker_count()==23);
    int loc_testBridge_call_x_int_val_size_margin_mm,loc_testBridge_call_x_int_val_size_cutSize_mm;
    assert(label_dimensions(0, &loc_testBridge_call_x_int_val_size_margin_mm, &loc_testBridge_call_x_int_val_size_cutSize_mm) == 10 &&
           loc_testBridge_call_x_int_val_size_margin_mm == 2 && loc_testBridge_call_x_int_val_size_cutSize_mm == 14);
    assert(label_dimensions(1, &loc_testBridge_call_x_int_val_size_margin_mm, &loc_testBridge_call_x_int_val_size_cutSize_mm) == 18 &&
           loc_testBridge_call_x_int_val_size_margin_mm == 4 && loc_testBridge_call_x_int_val_size_cutSize_mm == 26);
    file_job_call_x_recJob_val_als_job_x loc_testBridge_call_x_job_val_res_markerJob_x;
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testBridge_call_x_job_val_res_markerJob_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x},
        loc_testBridge_call_own_char_arr1_buffer_emptyManifest_byte));
    HDC loc_testBridge_call_own_hdc_val_hdl_deviceContext_x=CreateCompatibleDC(NULL);
    HBITMAP loc_testBridge_call_own_hbitmap_val_hdl_bitmap_x=CreateBitmap(1500,2100,1,1,NULL);
    HGDIOBJ loc_testBridge_call_bor_hgdiobj_val_hdl_previousBitmap_x =
        SelectObject(loc_testBridge_call_own_hdc_val_hdl_deviceContext_x, loc_testBridge_call_own_hbitmap_val_hdl_bitmap_x);
    assert(!ext_graphics_call_draw_stickerSheet_x_x_bool_x(NULL, &loc_testBridge_call_x_job_val_res_markerJob_x, 0) &&
           ext_graphics_call_draw_stickerSheet_x_x_bool_x(
               loc_testBridge_call_own_hdc_val_hdl_deviceContext_x, &loc_testBridge_call_x_job_val_res_markerJob_x, 0));
    SelectObject(loc_testBridge_call_own_hdc_val_hdl_deviceContext_x,loc_testBridge_call_bor_hgdiobj_val_hdl_previousBitmap_x);
    DeleteObject(loc_testBridge_call_own_hbitmap_val_hdl_bitmap_x);
    DeleteDC(loc_testBridge_call_own_hdc_val_hdl_deviceContext_x);
    ext_job_call_release_job_x_x_void_x(&loc_testBridge_call_x_job_val_res_markerJob_x);
    FILE *loc_testBridge_call_own_file_ptr_hdl_outputFile_x = fopen("build/bridge-keep.pdf", "wb");
    assert(loc_testBridge_call_own_file_ptr_hdl_outputFile_x);
    fputs("keep", loc_testBridge_call_own_file_ptr_hdl_outputFile_x);
    assert(!fclose(loc_testBridge_call_own_file_ptr_hdl_outputFile_x));
    for(int loc_testBridge_call_x_int_val_idx_faultIndex_elem = 1; loc_testBridge_call_x_int_val_idx_faultIndex_elem <= 5;
        loc_testBridge_call_x_int_val_idx_faultIndex_elem++) {
        int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem =
            loc_testBridge_call_x_int_val_idx_faultIndex_elem <= 2 ? loc_testBridge_call_x_int_val_idx_faultIndex_elem : 0;
        int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem =
            loc_testBridge_call_x_int_val_idx_faultIndex_elem >= 3 && loc_testBridge_call_x_int_val_idx_faultIndex_elem <= 4
                ? loc_testBridge_call_x_int_val_idx_faultIndex_elem - 2
                : 0;
        int_testBridge_call_x_int_val_flag_shouldFailCompression_x = loc_testBridge_call_x_int_val_idx_faultIndex_elem == 5;
        assert(!label_save(L"build/bridge-keep.pdf",file_graphics_call_x_int_val_cnst_portableDocumentFormat_x,0));
        assert(!int_testBridge_call_x_int_val_idx_zeroedAllocationFailureIndex_elem &&
               !int_testBridge_call_x_int_val_idx_allocationFailureIndex_elem);
    }
    assert(!label_save(L"build/bridge-keep.png",file_graphics_call_x_int_val_cnst_portableNetworkGraphic_x,0));
    int_testBridge_call_x_int_val_flag_shouldFailCompression_x=0;
    char *loc_testBridge_call_own_char_ptr_res_storedContent_byte=label_read(L"build/bridge-keep.pdf");
    assert(loc_testBridge_call_own_char_ptr_res_storedContent_byte &&
           !strcmp(loc_testBridge_call_own_char_ptr_res_storedContent_byte, "keep"));
    label_free(loc_testBridge_call_own_char_ptr_res_storedContent_byte);
    label_end();label_end();
    puts("Bridge OK");return 0;
}
