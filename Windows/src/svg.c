#include "job.h"
#include <stdio.h>
#include <stdlib.h>

/* Cut-ready standalone labels at their native physical size, no external assets. */
bool ext_vectorImage_call_write_vectorImage_x_x_bool_x(FILE *prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x,
    const file_job_call_x_recJob_val_als_job_x *prm_vectorImage_call_bor_job_ptrC_in_job_x,
    size_t prm_vectorImage_call_x_size_val_idx_codeIndex_elem) {
    const unsigned char *loc_vectorImage_call_bor_uChr_ptrC_res_moduleBuffer_byte =
        prm_vectorImage_call_bor_job_ptrC_in_job_x
            ->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[prm_vectorImage_call_x_size_val_idx_codeIndex_elem]
            .fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte;
    const char *loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte =
        prm_vectorImage_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte;
    file_job_call_x_recLabelSize_val_als_labelSize_x loc_vectorImage_call_x_labelSize_val_size_labelSize_x =
        loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte
            ? (file_job_call_x_recLabelSize_val_als_labelSize_x){20, 3}
            : stickerSize(&prm_vectorImage_call_bor_job_ptrC_in_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[prm_vectorImage_call_x_size_val_idx_codeIndex_elem],
                  prm_vectorImage_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                      .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_markerMode_x);
    int loc_vectorImage_call_x_int_val_cnt_moduleCount_elem = loc_vectorImage_call_bor_uChr_ptrC_res_moduleBuffer_byte[0],
        loc_vectorImage_call_x_int_val_size_cutSize_mm =
            int_job_call_calculate_cutSize_x_x_int_mm(loc_vectorImage_call_x_labelSize_val_size_labelSize_x);
    double loc_vectorImage_call_x_dbl_val_size_margin_mm =
               loc_vectorImage_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_margin_mm,
           loc_vectorImage_call_x_dbl_val_size_moduleSize_mm =
               (double)loc_vectorImage_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_symbolSide_mm /
               loc_vectorImage_call_x_int_val_cnt_moduleCount_elem;
    fprintf(prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%dmm\" height=\"%dmm\" viewBox=\"0 0 %d %d\">\n",
        loc_vectorImage_call_x_int_val_size_cutSize_mm,
        loc_vectorImage_call_x_int_val_size_cutSize_mm,
        loc_vectorImage_call_x_int_val_size_cutSize_mm,
        loc_vectorImage_call_x_int_val_size_cutSize_mm);
    if(loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte){
        static const char *const loc_vectorImage_call_bor_char_arr4CPtrC_buffer_positionName_elem[]={"左上 TL","右上 TR","右下 BR","左下 BL"};
        fprintf(prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x,
            "<rect width=\"26\" height=\"26\" fill=\"white\" stroke=\"#999\" stroke-width=\".12\"/>\n"
            "<svg x=\"1\" width=\"24\" height=\"26\" overflow=\"hidden\">"
            "<g font-family=\"Microsoft YaHei UI,sans-serif\" text-anchor=\"middle\" font-weight=\"600\">"
            "<text x=\"12\" y=\"2.08\" font-size=\"1.90\">%s</text>"
            "<text x=\"12\" y=\"24.58\" dominant-baseline=\"central\" font-size=\"%.3f\">",
            loc_vectorImage_call_bor_char_arr4CPtrC_buffer_positionName_elem[prm_vectorImage_call_x_size_val_idx_codeIndex_elem],
            int_job_call_calculate_captionHeight_x_x_dbl_mm(loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte));
        for(;*loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte;loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte++){
            switch(*loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte){
            case '&':fputs("&amp;",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);break;
            case '<':fputs("&lt;",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);break;
            case '>':fputs("&gt;",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);break;
            default:
                if((unsigned char)*loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte >= 32)
                    fputc(
                        *loc_vectorImage_call_bor_char_ptrC_res_cabinetModel_byte, prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);
            }
        }
        fputs("</text></g></svg>\n",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);
    }else fputs("<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);
    fprintf(prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x,
        "<path transform=\"translate(%.1f %.1f) scale(%.10f)\" fill=\"black\" d=\"",
        loc_vectorImage_call_x_dbl_val_size_margin_mm,
        loc_vectorImage_call_x_dbl_val_size_margin_mm,
        loc_vectorImage_call_x_dbl_val_size_moduleSize_mm);
    for(int loc_vectorImage_call_x_int_val_idx_rowIndex_row = 0;
        loc_vectorImage_call_x_int_val_idx_rowIndex_row < loc_vectorImage_call_x_int_val_cnt_moduleCount_elem;
        loc_vectorImage_call_x_int_val_idx_rowIndex_row++) {
        for(int loc_vectorImage_call_x_int_val_idx_columnIndex_col = 0;
            loc_vectorImage_call_x_int_val_idx_columnIndex_col < loc_vectorImage_call_x_int_val_cnt_moduleCount_elem;) {
            if(!int_job_call_get_module_x_x_int_bit(loc_vectorImage_call_bor_uChr_ptrC_res_moduleBuffer_byte,
                   loc_vectorImage_call_x_int_val_idx_columnIndex_col,
                   loc_vectorImage_call_x_int_val_idx_rowIndex_row)) {
                loc_vectorImage_call_x_int_val_idx_columnIndex_col++;
                continue;
            }
            int loc_vectorImage_call_x_int_val_res_firstColumn_col=loc_vectorImage_call_x_int_val_idx_columnIndex_col;
            do {
                loc_vectorImage_call_x_int_val_idx_columnIndex_col++;
            } while(loc_vectorImage_call_x_int_val_idx_columnIndex_col < loc_vectorImage_call_x_int_val_cnt_moduleCount_elem &&
                    int_job_call_get_module_x_x_int_bit(loc_vectorImage_call_bor_uChr_ptrC_res_moduleBuffer_byte,
                        loc_vectorImage_call_x_int_val_idx_columnIndex_col,
                        loc_vectorImage_call_x_int_val_idx_rowIndex_row));
            fprintf(prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x,
                "M%d %dh%dv1H%dz",
                loc_vectorImage_call_x_int_val_res_firstColumn_col,
                loc_vectorImage_call_x_int_val_idx_rowIndex_row,
                loc_vectorImage_call_x_int_val_idx_columnIndex_col - loc_vectorImage_call_x_int_val_res_firstColumn_col,
                loc_vectorImage_call_x_int_val_res_firstColumn_col);
        }
    }
    fputs("\"/>\n</svg>\n",prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);
    return !ferror(prm_vectorImage_call_bor_file_ptr_hdl_outputFile_x);
}
