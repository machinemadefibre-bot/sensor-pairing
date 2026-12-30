#include "draw.h"
#include <math.h>

#define mac_graphics_call_x_colorref_val_cnst_paperColor_x RGB(255,255,255)
#define mac_graphics_call_x_colorref_val_cnst_inkColor_x RGB(27,31,32)
static const COLORREF int_graphics_call_x_colorref_arr3C_cnst_phaseColor_elem[]={RGB(247,190,42), RGB(41,186,96), RGB(243,73,60)};
static int int_graphics_call_convert_length_x_x_int_px(
    const file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptrC_in_page_x,
    double prm_graphics_call_x_dbl_val_len_length_mm) {
    return (int)lround(prm_graphics_call_x_dbl_val_len_length_mm *
                       prm_graphics_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm);
}
static void int_graphics_call_draw_rectangle_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_size_width_mm,
    double prm_graphics_call_x_dbl_val_size_height_mm,
    COLORREF prm_graphics_call_x_colorref_val_in_color_x) {
    RECT loc_graphics_call_x_rect_val_res_rectangle_px = {
        int_graphics_call_convert_length_x_x_int_px(
            prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm),
        int_graphics_call_convert_length_x_x_int_px(
            prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + prm_graphics_call_x_dbl_val_size_width_mm),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + prm_graphics_call_x_dbl_val_size_height_mm)};
    if(SetDCBrushColor(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
           prm_graphics_call_x_colorref_val_in_color_x) == CLR_INVALID ||
        !FillRect(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            &loc_graphics_call_x_rect_val_res_rectangle_px,
            (HBRUSH)GetStockObject(DC_BRUSH)))
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_bool_val_flag_hasFailed_x = true;
}
static HFONT int_graphics_call_create_font_x_give_hfont_x(int prm_graphics_call_x_int_val_size_height_px){
    return CreateFontW(-prm_graphics_call_x_int_val_size_height_px,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,
        DEFAULT_PITCH,L"Microsoft YaHei UI");
}

static void int_graphics_call_draw_text_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_size_width_mm,
    double prm_graphics_call_x_dbl_val_size_height_mm,
    const wchar_t *prm_graphics_call_bor_wChr_ptrC_in_caption_elem,
    COLORREF prm_graphics_call_x_colorref_val_in_color_x) {
    RECT loc_graphics_call_x_rect_val_res_rectangle_px = {
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - prm_graphics_call_x_dbl_val_size_width_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - prm_graphics_call_x_dbl_val_size_height_mm),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + prm_graphics_call_x_dbl_val_size_width_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + prm_graphics_call_x_dbl_val_size_height_mm)};
    HFONT loc_graphics_call_own_hfont_val_hdl_font_x =
        int_graphics_call_create_font_x_give_hfont_x(int_graphics_call_convert_length_x_x_int_px(
            prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_size_height_mm));
    HGDIOBJ loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x =
        SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            loc_graphics_call_own_hfont_val_hdl_font_x);
    SetTextColor(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
        prm_graphics_call_x_colorref_val_in_color_x);
    if(!DrawTextW(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
           prm_graphics_call_bor_wChr_ptrC_in_caption_elem,
           -1,
           &loc_graphics_call_x_rect_val_res_rectangle_px,
           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS))
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_bool_val_flag_hasFailed_x=true;
    SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
        loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x);
    DeleteObject(loc_graphics_call_own_hfont_val_hdl_font_x);
}

static void int_graphics_call_draw_installationPosition_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const wchar_t *prm_graphics_call_bor_wChr_ptrC_in_positionName_elem,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm) {
    /* Intersect the slot caption with the gap between the corner labels.
       Retain the slot centre whenever the measured text fits on both sides. */
    double loc_graphics_call_x_dbl_val_size_padding_mm =
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 5 >
                prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_graphics_verticalCenter_mm + 256 - 34
            ? 35
            : 0;
    double loc_graphics_call_x_dbl_val_res_leftEdge_mm = fmax(prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 32.5,
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_graphics_horizontalCenter_mm - 215 +
            loc_graphics_call_x_dbl_val_size_padding_mm);
    double loc_graphics_call_x_dbl_val_res_rightEdge_mm = fmin(prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + 32.5,
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_graphics_horizontalCenter_mm + 215 -
            loc_graphics_call_x_dbl_val_size_padding_mm);
    double loc_graphics_call_x_dbl_val_size_width_mm =
        loc_graphics_call_x_dbl_val_res_rightEdge_mm - loc_graphics_call_x_dbl_val_res_leftEdge_mm;
    double loc_graphics_call_x_dbl_val_size_halfWidth_mm;
    int loc_graphics_call_x_int_val_size_fontSize_px =
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, 5);
    for(;;){
        HFONT loc_graphics_call_own_hfont_val_hdl_font_x =
            int_graphics_call_create_font_x_give_hfont_x(loc_graphics_call_x_int_val_size_fontSize_px);
        HGDIOBJ loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x =
            SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
                loc_graphics_call_own_hfont_val_hdl_font_x);
        SIZE loc_graphics_call_x_size_val_res_textExtent_px={0};
        GetTextExtentPoint32W(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            prm_graphics_call_bor_wChr_ptrC_in_positionName_elem,
            (int)wcslen(prm_graphics_call_bor_wChr_ptrC_in_positionName_elem),
            &loc_graphics_call_x_size_val_res_textExtent_px);
        SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x);
        DeleteObject(loc_graphics_call_own_hfont_val_hdl_font_x);
        loc_graphics_call_x_dbl_val_size_halfWidth_mm =
            loc_graphics_call_x_size_val_res_textExtent_px.cx /
                (2 * prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm) +
            .5;
        if(2*loc_graphics_call_x_dbl_val_size_halfWidth_mm<=loc_graphics_call_x_dbl_val_size_width_mm)break;
        if(loc_graphics_call_x_int_val_size_fontSize_px == 1) {
            loc_graphics_call_x_dbl_val_size_halfWidth_mm = loc_graphics_call_x_dbl_val_size_width_mm / 2;
            break;
        }
        loc_graphics_call_x_int_val_size_fontSize_px = (int)fmax(1.,
            floor(loc_graphics_call_x_int_val_size_fontSize_px * (loc_graphics_call_x_dbl_val_size_width_mm - 1) *
                  prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm /
                  loc_graphics_call_x_size_val_res_textExtent_px.cx));
    }
    double loc_graphics_call_x_dbl_val_size_height_mm =
        loc_graphics_call_x_int_val_size_fontSize_px /
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm;
    double loc_graphics_call_x_dbl_val_res_center_mm =
        fmin(loc_graphics_call_x_dbl_val_res_rightEdge_mm - loc_graphics_call_x_dbl_val_size_halfWidth_mm,
            fmax(loc_graphics_call_x_dbl_val_res_leftEdge_mm + loc_graphics_call_x_dbl_val_size_halfWidth_mm,
                prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm));
    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        loc_graphics_call_x_dbl_val_res_center_mm,
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
        2 * loc_graphics_call_x_dbl_val_size_halfWidth_mm,
        loc_graphics_call_x_dbl_val_size_height_mm,
        prm_graphics_call_bor_wChr_ptrC_in_positionName_elem,
        mac_graphics_call_x_colorref_val_cnst_paperColor_x);
}

static void int_graphics_call_draw_matrixCode_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recMatrixCode_val_als_matrixCode_x *prm_graphics_call_bor_matrixCode_ptrC_in_code_x,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
    bool prm_graphics_call_x_bool_val_flag_isAnchor_x,
    bool prm_graphics_call_x_bool_val_flag_shouldDrawSymbol_x,
    bool prm_graphics_call_x_bool_val_flag_hasCabinetModel_x) {
    if(!prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_own_char_ptr_encoding_codeText_byte) return;
    file_job_call_x_recLabelSize_val_als_labelSize_x loc_graphics_call_x_labelSize_val_size_labelSize_x =
        prm_graphics_call_x_bool_val_flag_hasCabinetModel_x
            ? (file_job_call_x_recLabelSize_val_als_labelSize_x){20, 3}
            : stickerSize(prm_graphics_call_bor_matrixCode_ptrC_in_code_x, prm_graphics_call_x_bool_val_flag_isAnchor_x);
    double loc_graphics_call_x_dbl_val_size_symbolSide_mm =
               loc_graphics_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_symbolSide_mm,
           loc_graphics_call_x_dbl_val_size_cutSize_mm =
               int_job_call_calculate_cutSize_x_x_int_mm(loc_graphics_call_x_labelSize_val_size_labelSize_x);
    if(!prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x)
        int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - loc_graphics_call_x_dbl_val_size_cutSize_mm / 2,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - loc_graphics_call_x_dbl_val_size_cutSize_mm / 2,
            loc_graphics_call_x_dbl_val_size_cutSize_mm,
            loc_graphics_call_x_dbl_val_size_cutSize_mm,
            mac_graphics_call_x_colorref_val_cnst_paperColor_x);
    if(!prm_graphics_call_x_bool_val_flag_shouldDrawSymbol_x)return;
    int loc_graphics_call_x_int_val_cnt_moduleCount_elem =
        prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte[0];
    double loc_graphics_call_x_dbl_val_size_moduleSize_mm =
        loc_graphics_call_x_dbl_val_size_symbolSide_mm / loc_graphics_call_x_int_val_cnt_moduleCount_elem;
    for(int loc_graphics_call_x_int_val_idx_rowIndex_row = 0;
        loc_graphics_call_x_int_val_idx_rowIndex_row < loc_graphics_call_x_int_val_cnt_moduleCount_elem;
        loc_graphics_call_x_int_val_idx_rowIndex_row++) {
        int loc_graphics_call_x_int_val_idx_columnIndex_col=0;
        while(loc_graphics_call_x_int_val_idx_columnIndex_col<loc_graphics_call_x_int_val_cnt_moduleCount_elem){
            if(!int_job_call_get_module_x_x_int_bit(
                   prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte,
                   loc_graphics_call_x_int_val_idx_columnIndex_col,
                   loc_graphics_call_x_int_val_idx_rowIndex_row)) {
                loc_graphics_call_x_int_val_idx_columnIndex_col++;
                continue;
            }
            int loc_graphics_call_x_int_val_res_firstColumn_col=loc_graphics_call_x_int_val_idx_columnIndex_col;
            do {
                loc_graphics_call_x_int_val_idx_columnIndex_col++;
            } while(loc_graphics_call_x_int_val_idx_columnIndex_col < loc_graphics_call_x_int_val_cnt_moduleCount_elem &&
                    int_job_call_get_module_x_x_int_bit(
                        prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte,
                        loc_graphics_call_x_int_val_idx_columnIndex_col,
                        loc_graphics_call_x_int_val_idx_rowIndex_row));
            double loc_graphics_call_x_dbl_val_res_leftEdge_mm =
                       prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm -
                       loc_graphics_call_x_dbl_val_size_symbolSide_mm / 2 +
                       loc_graphics_call_x_int_val_res_firstColumn_col * loc_graphics_call_x_dbl_val_size_moduleSize_mm,
                   loc_graphics_call_x_dbl_val_res_topEdge_mm =
                       prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm -
                       loc_graphics_call_x_dbl_val_size_symbolSide_mm / 2 +
                       loc_graphics_call_x_int_val_idx_rowIndex_row * loc_graphics_call_x_dbl_val_size_moduleSize_mm;
            if(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x)
                fprintf(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x,
                    "%.5f %.5f %.5f %.5f re\n",
                    loc_graphics_call_x_dbl_val_res_leftEdge_mm,
                    loc_graphics_call_x_dbl_val_res_topEdge_mm,
                    (loc_graphics_call_x_int_val_idx_columnIndex_col - loc_graphics_call_x_int_val_res_firstColumn_col) *
                        loc_graphics_call_x_dbl_val_size_moduleSize_mm,
                    loc_graphics_call_x_dbl_val_size_moduleSize_mm);
            else
                int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                    loc_graphics_call_x_dbl_val_res_leftEdge_mm,
                    loc_graphics_call_x_dbl_val_res_topEdge_mm,
                    (loc_graphics_call_x_int_val_idx_columnIndex_col - loc_graphics_call_x_int_val_res_firstColumn_col) *
                        loc_graphics_call_x_dbl_val_size_moduleSize_mm,
                    loc_graphics_call_x_dbl_val_size_moduleSize_mm,
                    RGB(0, 0, 0));
        }
    }
    if(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x)
        fputs("f\n", prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x);
}

static void int_graphics_call_draw_roundedRectangle_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_size_width_mm,
    double prm_graphics_call_x_dbl_val_size_height_mm, double diameter,
    COLORREF prm_graphics_call_x_colorref_val_in_color_x) {
    SetDCBrushColor(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,prm_graphics_call_x_colorref_val_in_color_x);
    RoundRect(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - prm_graphics_call_x_dbl_val_size_width_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - prm_graphics_call_x_dbl_val_size_height_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + prm_graphics_call_x_dbl_val_size_width_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + prm_graphics_call_x_dbl_val_size_height_mm / 2),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, diameter),
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, diameter));
}

static void int_graphics_call_draw_cornerMarker_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    int prm_graphics_call_x_int_val_idx_cornerIndex_elem,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
    bool prm_graphics_call_x_bool_val_flag_shouldDrawOutline_x) {
    static const wchar_t *const loc_graphics_call_bor_wChr_arr4CPtrC_buffer_positionName_elem[]={L"左上 TL",L"右上 TR",L"右下 BR",L"左下 BL"};
    if(prm_graphics_call_x_bool_val_flag_shouldDrawOutline_x){
        int loc_graphics_call_x_int_val_res_leftEdge_px = int_graphics_call_convert_length_x_x_int_px(
                prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 13),
            loc_graphics_call_x_int_val_res_rightEdge_px = int_graphics_call_convert_length_x_x_int_px(
                prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + 13),
            loc_graphics_call_x_int_val_res_topEdge_px = int_graphics_call_convert_length_x_x_int_px(
                prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 13),
            loc_graphics_call_x_int_val_res_bottomEdge_px = int_graphics_call_convert_length_x_x_int_px(
                prm_graphics_call_bor_page_ptr_io_page_x, prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 13);
        POINT loc_graphics_call_own_point_arr5_buffer_outline_px[] = {
            {loc_graphics_call_x_int_val_res_leftEdge_px, loc_graphics_call_x_int_val_res_topEdge_px},
            {loc_graphics_call_x_int_val_res_rightEdge_px, loc_graphics_call_x_int_val_res_topEdge_px},
            {loc_graphics_call_x_int_val_res_rightEdge_px, loc_graphics_call_x_int_val_res_bottomEdge_px},
            {loc_graphics_call_x_int_val_res_leftEdge_px, loc_graphics_call_x_int_val_res_bottomEdge_px},
            {loc_graphics_call_x_int_val_res_leftEdge_px, loc_graphics_call_x_int_val_res_topEdge_px}};
        HGDIOBJ loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x = SelectObject(
            prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x, GetStockObject(DC_PEN));
        SetDCPenColor(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,RGB(154,154,154));
        if(!Polyline(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
               loc_graphics_call_own_point_arr5_buffer_outline_px,
               5))
            prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_bool_val_flag_hasFailed_x = true;
        SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            loc_graphics_call_bor_hgdiobj_val_hdl_previousObject_x);
    }
    wchar_t loc_graphics_call_own_wChr_arr3919_buffer_cabinetModel_elem[file_job_call_x_int_val_cnst_maximumCodeLength_byte+1];
    MultiByteToWideChar(CP_UTF8,
        0,
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte,
        -1,
        loc_graphics_call_own_wChr_arr3919_buffer_cabinetModel_elem,
        file_job_call_x_int_val_cnst_maximumCodeLength_byte + 1);
    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 11.58,
        23,
        1.90,
        loc_graphics_call_bor_wChr_arr4CPtrC_buffer_positionName_elem[prm_graphics_call_x_int_val_idx_cornerIndex_elem],
        mac_graphics_call_x_colorref_val_cnst_inkColor_x);
    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 11.58,
        23,
        int_job_call_calculate_captionHeight_x_x_dbl_mm(
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte),
        loc_graphics_call_own_wChr_arr3919_buffer_cabinetModel_elem,
        mac_graphics_call_x_colorref_val_cnst_inkColor_x);
}

static void int_graphics_call_format_faceSlot_x_x_void_x(wchar_t *prm_graphics_call_bor_wChr_ptr_out_slotName_elem, int prm_graphics_call_x_int_val_idx_sensorIndex_elem, bool prm_graphics_call_x_bool_val_flag_isBack_x) {
    if(prm_graphics_call_x_bool_val_flag_isBack_x) swprintf(prm_graphics_call_bor_wChr_ptr_out_slotName_elem, 4, L"F%02d", prm_graphics_call_x_int_val_idx_sensorIndex_elem + 1);
    else swprintf(prm_graphics_call_bor_wChr_ptr_out_slotName_elem, 4, L"%lc%d", L"ABCN"[prm_graphics_call_x_int_val_idx_sensorIndex_elem % 4], 1 + prm_graphics_call_x_int_val_idx_sensorIndex_elem / 4);
}

static void int_graphics_call_draw_tray_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    bool prm_graphics_call_x_bool_val_flag_shouldPremultiplyOpacity_x) {
    static const wchar_t *const loc_graphics_call_bor_wChr_arr9Arr4CPtrC_buffer_pointName_elem[][4]={
        {L"电缆头"}, {L"母排"}, {L"上触头",L"下触头"}, {L"上触头",L"下触头",L"电缆头"},
        {L"上动触头",L"上静触头",L"下动触头",L"下静触头"},
        {L"上触头",L"下触头",L"电缆头",L"母排"},
        {L"电缆头Ⅱ"}, {L"电缆头Ⅱ",L"电缆头Ⅲ"},
        {L"R1",L"R2",L"R3",L"R4"}
    };
    int loc_graphics_call_x_int_val_idx_templateIndex_elem =
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
            .fld_job_call_x_int_val_idx_templateIndex_elem;
    const int loc_graphics_call_x_int_val_size_trayWidth_mm = int_job_call_get_trayWidth_x_x_int_mm(loc_graphics_call_x_int_val_idx_templateIndex_elem);
    double loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm =
               prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_graphics_horizontalCenter_mm - loc_graphics_call_x_int_val_size_trayWidth_mm / 2,
           loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm =
               prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_dbl_val_graphics_verticalCenter_mm - 256;
    int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
        loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
        loc_graphics_call_x_int_val_size_trayWidth_mm,
        512,
        RGB(51, 57, 57));
    int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + loc_graphics_call_x_int_val_size_trayWidth_mm / 2,
        loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 493,
        74,
        23, 22, RGB(24,27,27));
    for(int loc_graphics_call_x_int_val_idx_cornerIndex_elem = 0; loc_graphics_call_x_int_val_idx_cornerIndex_elem < 4;
        loc_graphics_call_x_int_val_idx_cornerIndex_elem++) {
        double loc_graphics_call_x_dbl_val_res_horizontalCenter_mm =
                   loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm +
                   ((loc_graphics_call_x_int_val_idx_cornerIndex_elem == 1 || loc_graphics_call_x_int_val_idx_cornerIndex_elem == 2)
                           ? loc_graphics_call_x_int_val_size_trayWidth_mm - 21
                           : 21),
               loc_graphics_call_x_dbl_val_res_verticalCenter_mm = loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm +
                                                                   (loc_graphics_call_x_int_val_idx_cornerIndex_elem >= 2 ? 491 : 21);
        int_graphics_call_draw_matrixCode_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem +
                loc_graphics_call_x_int_val_idx_cornerIndex_elem,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
            loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
            true,
            true,
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte != NULL);
        if(prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte)
            int_graphics_call_draw_cornerMarker_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                prm_graphics_call_bor_job_ptrC_in_job_x,
                loc_graphics_call_x_int_val_idx_cornerIndex_elem,
                loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
                loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
                false);
    }
    if (int_job_call_is_dualFace_x_x_bool_x(loc_graphics_call_x_int_val_idx_templateIndex_elem)) {
        const bool loc_graphics_call_x_bool_val_flag_isBack_x = loc_graphics_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_backLayout_x;
        const int loc_graphics_call_x_int_val_cnt_columnCount_col = loc_graphics_call_x_bool_val_flag_isBack_x ? 8 : 4;
        for(int loc_graphics_call_x_int_val_idx_sensorIndex_elem=0; loc_graphics_call_x_int_val_idx_sensorIndex_elem<ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[loc_graphics_call_x_int_val_idx_templateIndex_elem]; ++loc_graphics_call_x_int_val_idx_sensorIndex_elem) {
            const int loc_graphics_call_x_int_val_idx_columnIndex_col = loc_graphics_call_x_int_val_idx_sensorIndex_elem % loc_graphics_call_x_int_val_cnt_columnCount_col;
            const double loc_graphics_call_x_dbl_val_res_horizontalCenter_mm = loc_graphics_call_x_bool_val_flag_isBack_x ? 30.5 + 57*loc_graphics_call_x_int_val_idx_columnIndex_col : 59 + 114*loc_graphics_call_x_int_val_idx_columnIndex_col;
            const double loc_graphics_call_x_dbl_val_res_verticalCenter_mm = loc_graphics_call_x_bool_val_flag_isBack_x ? 106 + 150*(loc_graphics_call_x_int_val_idx_sensorIndex_elem/loc_graphics_call_x_int_val_cnt_columnCount_col) : 85 + 114*(loc_graphics_call_x_int_val_idx_sensorIndex_elem/loc_graphics_call_x_int_val_cnt_columnCount_col);
            const bool loc_graphics_call_x_bool_val_flag_isNeutralColumn_x =
                !loc_graphics_call_x_bool_val_flag_isBack_x && loc_graphics_call_x_int_val_idx_columnIndex_col == 3;
            if (loc_graphics_call_x_bool_val_flag_isNeutralColumn_x) {
                if (loc_graphics_call_x_int_val_idx_sensorIndex_elem < loc_graphics_call_x_int_val_cnt_columnCount_col) {
                    int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                        loc_graphics_call_x_dbl_val_res_horizontalCenter_mm, 21, 44, 9, 2.8, RGB(255,255,255));
                    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                        loc_graphics_call_x_dbl_val_res_horizontalCenter_mm, 21, 42, 3.8, L"N / 环境", RGB(21,25,26));
                }
                int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                    loc_graphics_call_x_dbl_val_res_horizontalCenter_mm, loc_graphics_call_x_dbl_val_res_verticalCenter_mm + 55,
                    16, 5.8, 2, RGB(29,37,38));
                int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                    loc_graphics_call_x_dbl_val_res_horizontalCenter_mm - 5.2, loc_graphics_call_x_dbl_val_res_verticalCenter_mm + 55,
                    1.6, 3.4, .6, RGB(255,255,255));
            } else if(!loc_graphics_call_x_bool_val_flag_isBack_x &&
               loc_graphics_call_x_int_val_idx_sensorIndex_elem < loc_graphics_call_x_int_val_cnt_columnCount_col) {
                wchar_t loc_graphics_call_own_wChr_arr2_buffer_phaseName_elem[] = {L"ABCN"[loc_graphics_call_x_int_val_idx_columnIndex_col],0};
                int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x, loc_graphics_call_x_dbl_val_res_horizontalCenter_mm-22, 16.5, 44, 9,
                    int_graphics_call_x_colorref_arr3C_cnst_phaseColor_elem[loc_graphics_call_x_int_val_idx_columnIndex_col]);
                int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,21,20,6,loc_graphics_call_own_wChr_arr2_buffer_phaseName_elem,mac_graphics_call_x_colorref_val_cnst_inkColor_x);
            }
            int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,loc_graphics_call_x_dbl_val_res_verticalCenter_mm,loc_graphics_call_x_bool_val_flag_isBack_x?32:94,loc_graphics_call_x_bool_val_flag_isBack_x?124:94,10, RGB(24,27,27));
            wchar_t loc_graphics_call_own_wChr_arr4_buffer_slotName_elem[4];
            int_graphics_call_format_faceSlot_x_x_void_x(loc_graphics_call_own_wChr_arr4_buffer_slotName_elem,loc_graphics_call_x_int_val_idx_sensorIndex_elem,loc_graphics_call_x_bool_val_flag_isBack_x);
            int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,loc_graphics_call_x_dbl_val_res_horizontalCenter_mm + loc_graphics_call_x_bool_val_flag_isNeutralColumn_x,loc_graphics_call_x_dbl_val_res_verticalCenter_mm+(loc_graphics_call_x_bool_val_flag_isBack_x?67:55),16,loc_graphics_call_x_bool_val_flag_isNeutralColumn_x ? 3 : 4.5,loc_graphics_call_own_wChr_arr4_buffer_slotName_elem,mac_graphics_call_x_colorref_val_cnst_paperColor_x);
            int_graphics_call_draw_matrixCode_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem + file_job_call_x_int_val_cnst_firstSensorIndex_elem + loc_graphics_call_x_int_val_idx_sensorIndex_elem,
                loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,loc_graphics_call_x_dbl_val_res_verticalCenter_mm,false,true,false);
        }
    } else {
    for(int loc_graphics_call_x_int_val_idx_columnIndex_col = 0; loc_graphics_call_x_int_val_idx_columnIndex_col < 3;
        loc_graphics_call_x_int_val_idx_columnIndex_col++) {
        double loc_graphics_call_x_dbl_val_res_horizontalCenter_mm =
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + 73 + 142 * loc_graphics_call_x_int_val_idx_columnIndex_col;
        int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm - 27,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 16.5,
            54,
            9,
            int_graphics_call_x_colorref_arr3C_cnst_phaseColor_elem[loc_graphics_call_x_int_val_idx_columnIndex_col]);
        wchar_t loc_graphics_call_own_wChr_arr4_buffer_phaseName_elem[] = {
            L'A' + loc_graphics_call_x_int_val_idx_columnIndex_col, L' ', L'相', 0};
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 21,
            66,
            6,
            loc_graphics_call_own_wChr_arr4_buffer_phaseName_elem,
            mac_graphics_call_x_colorref_val_cnst_inkColor_x);
    }
    for(int loc_graphics_call_x_int_val_idx_sensorIndex_elem = 0; loc_graphics_call_x_int_val_idx_sensorIndex_elem < 12;
        loc_graphics_call_x_int_val_idx_sensorIndex_elem++) {
        int loc_graphics_call_x_int_val_idx_rowIndex_row = loc_graphics_call_x_int_val_idx_sensorIndex_elem / 3,
            loc_graphics_call_x_int_val_idx_columnIndex_col = loc_graphics_call_x_int_val_idx_sensorIndex_elem % 3;
        double loc_graphics_call_x_dbl_val_res_horizontalCenter_mm = loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm +
                                                                     73 + 142 * loc_graphics_call_x_int_val_idx_columnIndex_col,
               loc_graphics_call_x_dbl_val_res_verticalCenter_mm = loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 85 +
                                                                   114 * loc_graphics_call_x_int_val_idx_rowIndex_row;
        int_graphics_call_draw_roundedRectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
            loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
            122,
            94, 10, RGB(24,27,27));
        wchar_t loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem[] = {
            L'A' + loc_graphics_call_x_int_val_idx_columnIndex_col, L'1' + loc_graphics_call_x_int_val_idx_rowIndex_row, 0};
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm - 21,
            loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
            20,
            6,
            loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem,
            int_graphics_call_x_colorref_arr3C_cnst_phaseColor_elem[loc_graphics_call_x_int_val_idx_columnIndex_col]);
        bool loc_graphics_call_x_bool_val_flag_isEnabled_x =
            loc_graphics_call_x_int_val_idx_sensorIndex_elem <
            ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[loc_graphics_call_x_int_val_idx_templateIndex_elem];
        const wchar_t *loc_graphics_call_bor_wChr_ptrC_res_positionName_elem =
            prm_graphics_call_bor_job_ptrC_in_job_x
                ->fld_job_call_own_wChr_arr12Ptr_buffer_installationPosition_elem[loc_graphics_call_x_int_val_idx_sensorIndex_elem];
        if(loc_graphics_call_bor_wChr_ptrC_res_positionName_elem)
            int_graphics_call_draw_installationPosition_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                loc_graphics_call_bor_wChr_ptrC_res_positionName_elem,
                loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
                loc_graphics_call_x_dbl_val_res_verticalCenter_mm + 35);
        else
            int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
                loc_graphics_call_x_dbl_val_res_verticalCenter_mm + 35,
                65,
                5,
                loc_graphics_call_x_bool_val_flag_isEnabled_x
                    ? loc_graphics_call_bor_wChr_arr9Arr4CPtrC_buffer_pointName_elem[loc_graphics_call_x_int_val_idx_templateIndex_elem]
                                                                                    [loc_graphics_call_x_int_val_idx_rowIndex_row]
                    : L"—",
                mac_graphics_call_x_colorref_val_cnst_paperColor_x);
        if(!loc_graphics_call_x_bool_val_flag_isEnabled_x)
            int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                loc_graphics_call_x_dbl_val_res_horizontalCenter_mm - 4,
                loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
                8,
                0.6,
                RGB(98, 101, 101));
        int_graphics_call_draw_matrixCode_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem +
                file_job_call_x_int_val_cnst_firstSensorIndex_elem + loc_graphics_call_x_int_val_idx_sensorIndex_elem,
            loc_graphics_call_x_dbl_val_res_horizontalCenter_mm,
            loc_graphics_call_x_dbl_val_res_verticalCenter_mm,
            false,
            true,
            false);
    }
    }
    /* GDI leaves alpha undefined. Clip to R20 with one pixel of coverage.
       PNG needs straight RGBA, WinUI premultiplied BGRA. */
    GdiFlush();
    prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_bool_val_flag_hasTransparency_x=true;
    const int loc_graphics_call_x_int_cnst_size_radius_px =
        int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, 20);
    const int loc_graphics_call_x_int_cnst_off_leftOffset_px =
        (prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_width_px -
            int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, loc_graphics_call_x_int_val_size_trayWidth_mm)) /
        2;
    const int loc_graphics_call_x_int_cnst_off_topOffset_px =
        (prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_height_px -
            int_graphics_call_convert_length_x_x_int_px(prm_graphics_call_bor_page_ptr_io_page_x, 512)) /
        2;
    unsigned char *loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte =
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte;
    for(int loc_graphics_call_x_int_val_idx_pixelRowIndex_row = 0;
        loc_graphics_call_x_int_val_idx_pixelRowIndex_row <
        prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_height_px;
        loc_graphics_call_x_int_val_idx_pixelRowIndex_row++) {
        int loc_graphics_call_x_int_val_res_verticalDistance_px =
            loc_graphics_call_x_int_cnst_off_topOffset_px + loc_graphics_call_x_int_cnst_size_radius_px -
            min(loc_graphics_call_x_int_val_idx_pixelRowIndex_row,
                prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_height_px - 1 -
                    loc_graphics_call_x_int_val_idx_pixelRowIndex_row);
        if(loc_graphics_call_x_int_val_res_verticalDistance_px <= 0) {
            for(int loc_graphics_call_x_int_val_idx_columnIndex_col=0; loc_graphics_call_x_int_val_idx_columnIndex_col<prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_width_px; ++loc_graphics_call_x_int_val_idx_columnIndex_col)
                loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte[4*loc_graphics_call_x_int_val_idx_columnIndex_col+3] = 255;
            loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte += 4*prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_width_px;
            continue;
        }
        for(int loc_graphics_call_x_int_val_idx_columnIndex_col = 0;
            loc_graphics_call_x_int_val_idx_columnIndex_col <
            prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_width_px;
            loc_graphics_call_x_int_val_idx_columnIndex_col++, loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte += 4) {
            int loc_graphics_call_x_int_val_res_horizontalDistance_px =
                loc_graphics_call_x_int_cnst_off_leftOffset_px + loc_graphics_call_x_int_cnst_size_radius_px -
                min(loc_graphics_call_x_int_val_idx_columnIndex_col,
                    prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_x_int_val_size_width_px - 1 -
                        loc_graphics_call_x_int_val_idx_columnIndex_col);
            int loc_graphics_call_x_int_val_opacity_opacity_x=255;
            if(loc_graphics_call_x_int_val_res_horizontalDistance_px > loc_graphics_call_x_int_cnst_size_radius_px ||
                loc_graphics_call_x_int_val_res_verticalDistance_px > loc_graphics_call_x_int_cnst_size_radius_px)
                loc_graphics_call_x_int_val_opacity_opacity_x = 0;
            else if(loc_graphics_call_x_int_val_res_horizontalDistance_px>0 && loc_graphics_call_x_int_val_res_verticalDistance_px>0){
                double loc_graphics_call_x_dbl_val_ratio_coverageRatio_x =
                    loc_graphics_call_x_int_cnst_size_radius_px + .5 -
                    sqrt((loc_graphics_call_x_int_val_res_horizontalDistance_px - .5) *
                             (loc_graphics_call_x_int_val_res_horizontalDistance_px - .5) +
                         (loc_graphics_call_x_int_val_res_verticalDistance_px - .5) *
                             (loc_graphics_call_x_int_val_res_verticalDistance_px - .5));
                loc_graphics_call_x_int_val_opacity_opacity_x =
                    (int)lround(255 * fmin(1, fmax(0, loc_graphics_call_x_dbl_val_ratio_coverageRatio_x)));
            }
            loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte[3]=(unsigned char)loc_graphics_call_x_int_val_opacity_opacity_x;
            if(loc_graphics_call_x_int_val_opacity_opacity_x<255){
                if(prm_graphics_call_x_bool_val_flag_shouldPremultiplyOpacity_x){
                    for(int loc_graphics_call_x_int_val_idx_channelIndex_elem = 0;
                        loc_graphics_call_x_int_val_idx_channelIndex_elem < 3;
                        loc_graphics_call_x_int_val_idx_channelIndex_elem++)
                        loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte[loc_graphics_call_x_int_val_idx_channelIndex_elem] =
                            (unsigned char)((loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte
                                                        [loc_graphics_call_x_int_val_idx_channelIndex_elem] *
                                                    loc_graphics_call_x_int_val_opacity_opacity_x +
                                                127) /
                                            255);
                } else if(!loc_graphics_call_x_int_val_opacity_opacity_x)
                    memset(loc_graphics_call_bor_uChr_ptr_res_pixelCursor_byte, 255, 3);
            }
        }
    }
}

/* Physical dimensions and colours from the 12P_V1 tray artwork. */
static const COLORREF int_graphics_call_x_colorref_arr3C_cnst_stripColor_elem[]={RGB(242,193,58),RGB(5,131,84),RGB(205,55,50)};
#define mac_graphics_call_x_colorref_val_cnst_tagColor_x RGB(29,37,38)
static void int_graphics_call_format_slotCode_x_x_void_x(
    wchar_t *prm_graphics_call_bor_wChr_ptr_out_slotName_elem, int prm_graphics_call_x_int_val_idx_codeIndex_elem) {
    if(prm_graphics_call_x_int_val_idx_codeIndex_elem == file_job_call_x_int_val_cnst_collectorIndex_elem) {
        wcscpy(prm_graphics_call_bor_wChr_ptr_out_slotName_elem, L"GW");
        return;
    }
    int loc_graphics_call_x_int_val_idx_sensorIndex_elem =
        prm_graphics_call_x_int_val_idx_codeIndex_elem - file_job_call_x_int_val_cnst_firstSensorIndex_elem;
    prm_graphics_call_bor_wChr_ptr_out_slotName_elem[0] =
        L'A' + loc_graphics_call_x_int_val_idx_sensorIndex_elem % file_job_call_x_int_val_cnst_phaseCount_elem;
    prm_graphics_call_bor_wChr_ptr_out_slotName_elem[1] =
        L'1' + loc_graphics_call_x_int_val_idx_sensorIndex_elem / file_job_call_x_int_val_cnst_phaseCount_elem;
    prm_graphics_call_bor_wChr_ptr_out_slotName_elem[2]=0;
}
static void int_graphics_call_draw_slotTag_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    int prm_graphics_call_x_int_val_idx_codeIndex_elem,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm) {
    wchar_t loc_graphics_call_own_wChr_arr3_buffer_slotName_elem[3];
    int_graphics_call_format_slotCode_x_x_void_x(
        loc_graphics_call_own_wChr_arr3_buffer_slotName_elem, prm_graphics_call_x_int_val_idx_codeIndex_elem);
    int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 8,
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 2.9,
        16,
        5.8,
        mac_graphics_call_x_colorref_val_cnst_tagColor_x);
    if(prm_graphics_call_x_int_val_idx_codeIndex_elem != file_job_call_x_int_val_cnst_collectorIndex_elem)
        int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 6,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 1.7,
            1.6,
            3.4,
            int_graphics_call_x_colorref_arr3C_cnst_stripColor_elem[(prm_graphics_call_x_int_val_idx_codeIndex_elem -
                                                                        file_job_call_x_int_val_cnst_firstSensorIndex_elem) %
                                                                    file_job_call_x_int_val_cnst_phaseCount_elem]);
    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm +
            (prm_graphics_call_x_int_val_idx_codeIndex_elem != file_job_call_x_int_val_cnst_collectorIndex_elem),
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
        12,
        3.7,
        loc_graphics_call_own_wChr_arr3_buffer_slotName_elem,
        mac_graphics_call_x_colorref_val_cnst_paperColor_x);
}

static void int_graphics_call_draw_accessory_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    bool prm_graphics_call_x_bool_val_flag_isPlate_x) {
    for(int loc_graphics_call_x_int_val_idx_columnIndex_col = 0;
        loc_graphics_call_x_int_val_idx_columnIndex_col < file_job_call_x_int_val_cnst_phaseCount_elem;
        loc_graphics_call_x_int_val_idx_columnIndex_col++) {
        double loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm =
                   42 + 63 * loc_graphics_call_x_int_val_idx_columnIndex_col,
               loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm = prm_graphics_call_x_bool_val_flag_isPlate_x ? 201 : 72;
        wchar_t loc_graphics_call_own_wChr_arr4_buffer_phaseName_elem[] = {
            L'A' + loc_graphics_call_x_int_val_idx_columnIndex_col, L' ', L'相', 0};
        int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 27,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 4.5,
            54,
            9,
            int_graphics_call_x_colorref_arr3C_cnst_stripColor_elem[loc_graphics_call_x_int_val_idx_columnIndex_col]);
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
            50,
            5.2,
            loc_graphics_call_own_wChr_arr4_buffer_phaseName_elem,
            loc_graphics_call_x_int_val_idx_columnIndex_col ? mac_graphics_call_x_colorref_val_cnst_paperColor_x
                                                            : mac_graphics_call_x_colorref_val_cnst_tagColor_x);
    }
    for(int loc_graphics_call_x_int_val_idx_rowIndex_row = 0;
        loc_graphics_call_x_int_val_idx_rowIndex_row < file_job_call_x_int_val_cnst_trayRowCount_row;
        loc_graphics_call_x_int_val_idx_rowIndex_row++) {
        double loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm = 78 + 18 * loc_graphics_call_x_int_val_idx_rowIndex_row,
               loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm = prm_graphics_call_x_bool_val_flag_isPlate_x ? 235 : 194;
        wchar_t loc_graphics_call_own_wChr_arr2_buffer_rowNumber_elem[]={L'1'+loc_graphics_call_x_int_val_idx_rowIndex_row,0};
        int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm - 3.8,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 17,
            7.6,
            34,
            mac_graphics_call_x_colorref_val_cnst_tagColor_x);
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm - 9,
            7,
            4.3,
            L"第",
            mac_graphics_call_x_colorref_val_cnst_paperColor_x);
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
            7,
            5.4,
            loc_graphics_call_own_wChr_arr2_buffer_rowNumber_elem,
            int_graphics_call_x_colorref_arr3C_cnst_stripColor_elem[0]);
        int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 9,
            7,
            4.3,
            L"排",
            mac_graphics_call_x_colorref_val_cnst_paperColor_x);
    }
    if(!prm_graphics_call_x_bool_val_flag_isPlate_x){
        for(int loc_graphics_call_x_int_val_idx_codeIndex_elem = 0;
            loc_graphics_call_x_int_val_idx_codeIndex_elem <
            file_job_call_x_int_val_cnst_phaseCount_elem * file_job_call_x_int_val_cnst_trayRowCount_row;
            loc_graphics_call_x_int_val_idx_codeIndex_elem++)
            int_graphics_call_draw_slotTag_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                file_job_call_x_int_val_cnst_firstSensorIndex_elem + loc_graphics_call_x_int_val_idx_codeIndex_elem,
                42 + 63 * (loc_graphics_call_x_int_val_idx_codeIndex_elem % file_job_call_x_int_val_cnst_phaseCount_elem),
                95 + 20 * (loc_graphics_call_x_int_val_idx_codeIndex_elem / file_job_call_x_int_val_cnst_phaseCount_elem));
    }
}

static void int_graphics_call_draw_deviceIdentifier_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recMatrixCode_val_als_matrixCode_x *prm_graphics_call_bor_matrixCode_ptrC_in_code_x,
    int prm_graphics_call_x_int_val_idx_codeIndex_elem,
    bool prm_graphics_call_x_bool_val_flag_isPlate_x,
    int prm_graphics_call_x_int_val_idx_templateIndex_elem,
    bool printSlotTag,
    double prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
    double prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm) {
    const char *loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte =
        prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_own_char_ptr_encoding_codeText_byte;
    size_t loc_graphics_call_x_size_val_len_length_byte=strlen(loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte);
    if(!strncmp(loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte,"YT|",3)){
        const char *loc_graphics_call_bor_char_ptrC_res_typeSeparator_byte =
            strchr(loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte + 3, '|');
        if(loc_graphics_call_bor_char_ptrC_res_typeSeparator_byte) {
            loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte = loc_graphics_call_bor_char_ptrC_res_typeSeparator_byte + 1;
            loc_graphics_call_x_size_val_len_length_byte = strcspn(loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte, "|");
        }
    }
    wchar_t loc_graphics_call_own_wChr_arr3950_buffer_caption_elem[file_job_call_x_int_val_cnst_maximumCodeLength_byte+32];
    int loc_graphics_call_x_int_val_len_prefixLength_elem;
    if(prm_graphics_call_x_bool_val_flag_isPlate_x){
        wchar_t loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem[4];
        if(int_job_call_is_dualFace_x_x_bool_x(prm_graphics_call_x_int_val_idx_templateIndex_elem))
            int_graphics_call_format_faceSlot_x_x_void_x(loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem,prm_graphics_call_x_int_val_idx_codeIndex_elem - file_job_call_x_int_val_cnst_firstSensorIndex_elem,
                prm_graphics_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_backLayout_x);
        else int_graphics_call_format_slotCode_x_x_void_x(
            loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem, prm_graphics_call_x_int_val_idx_codeIndex_elem);
        loc_graphics_call_x_int_val_len_prefixLength_elem = swprintf(
            loc_graphics_call_own_wChr_arr3950_buffer_caption_elem, 32, L"%ls  ", loc_graphics_call_own_wChr_arr3_buffer_slotCode_elem);
        if(printSlotTag) int_graphics_call_draw_slotTag_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            prm_graphics_call_x_int_val_idx_codeIndex_elem,
            prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm + 26,
            prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm);
    } else
        loc_graphics_call_x_int_val_len_prefixLength_elem = swprintf(loc_graphics_call_own_wChr_arr3950_buffer_caption_elem,
            32,
            L"#%zu  ",
            prm_graphics_call_bor_matrixCode_ptrC_in_code_x->fld_job_call_x_size_val_encoding_manifestLine_row);
    int loc_graphics_call_x_int_val_len_identifierLength_elem = MultiByteToWideChar(CP_UTF8,
        0,
        loc_graphics_call_bor_char_ptrC_res_deviceIdentifier_byte,
        (int)loc_graphics_call_x_size_val_len_length_byte,
        loc_graphics_call_own_wChr_arr3950_buffer_caption_elem + loc_graphics_call_x_int_val_len_prefixLength_elem,
        file_job_call_x_int_val_cnst_maximumCodeLength_byte);
    loc_graphics_call_own_wChr_arr3950_buffer_caption_elem[loc_graphics_call_x_int_val_len_prefixLength_elem +
                                                           loc_graphics_call_x_int_val_len_identifierLength_elem] = 0;
    int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
        prm_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm + 13,
        prm_graphics_call_x_bool_val_flag_isPlate_x ? 30 : 36,
        2.7,
        loc_graphics_call_own_wChr_arr3950_buffer_caption_elem,
        mac_graphics_call_x_colorref_val_cnst_tagColor_x);
}

static void int_graphics_call_draw_labelSheet_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    bool prm_graphics_call_x_bool_val_flag_shouldDrawSymbol_x) {
    static const wchar_t *const loc_graphics_call_bor_wChr_arr4CPtrC_buffer_positionName_elem[] = {
        L"TL  左上", L"TR  右上", L"BR  右下", L"BL  左下"};
    bool loc_graphics_call_x_bool_val_flag_isPlate_x =
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
            .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x;
    bool loc_graphics_call_x_bool_val_flag_hasTrayAccessory_x = !firstPrintedCode(prm_graphics_call_bor_job_ptrC_in_job_x) &&
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
            .fld_job_call_x_int_val_setting_labelMode_x != file_job_call_x_int_val_cnst_deviceMode_x;
    for(size_t loc_graphics_call_x_size_val_idx_codeIndex_elem = firstPrintedCode(prm_graphics_call_bor_job_ptrC_in_job_x);
        loc_graphics_call_x_size_val_idx_codeIndex_elem < file_job_call_x_int_val_cnst_labelCountPerPage_elem &&
        prm_graphics_call_x_size_val_idx_pageIndex_page * file_job_call_x_int_val_cnst_labelCountPerPage_elem +
                loc_graphics_call_x_size_val_idx_codeIndex_elem <
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_size_val_cnt_codeCount_elem;
        loc_graphics_call_x_size_val_idx_codeIndex_elem++) {
        const file_job_call_x_recMatrixCode_val_als_matrixCode_x *loc_graphics_call_bor_matrixCode_ptrC_res_code_x =
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem +
            prm_graphics_call_x_size_val_idx_pageIndex_page * file_job_call_x_int_val_cnst_labelCountPerPage_elem +
            loc_graphics_call_x_size_val_idx_codeIndex_elem;
        if(!loc_graphics_call_bor_matrixCode_ptrC_res_code_x->fld_job_call_own_char_ptr_encoding_codeText_byte)continue;
        bool loc_graphics_call_x_bool_val_flag_isAnchor_x =
            loc_graphics_call_x_bool_val_flag_hasTrayAccessory_x &&
            loc_graphics_call_x_size_val_idx_codeIndex_elem < file_job_call_x_int_val_cnst_cornerCount_elem;
        file_job_call_x_recLabelCenter_val_als_labelCenter_x loc_graphics_call_x_labelCenter_val_res_labelCenter_x =
            loc_graphics_call_x_bool_val_flag_isAnchor_x
                ? int_job_call_calculate_cornerCenter_x_x_labelCenter_x(
                      (int)loc_graphics_call_x_size_val_idx_codeIndex_elem, loc_graphics_call_x_bool_val_flag_isPlate_x)
            : loc_graphics_call_x_bool_val_flag_isPlate_x
                ? int_job_call_calculate_plateCenter_x_x_labelCenter_x((int)loc_graphics_call_x_size_val_idx_codeIndex_elem,
                      prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                          .fld_job_call_x_bool_val_flag_hasCollector_x)
                : (file_job_call_x_recLabelCenter_val_als_labelCenter_x){
                      29 + 38 * (int)(loc_graphics_call_x_size_val_idx_codeIndex_elem %
                                      file_job_call_x_int_val_cnst_sheetColumnCount_col),
                      27 + 39 * (int)(loc_graphics_call_x_size_val_idx_codeIndex_elem /
                                      file_job_call_x_int_val_cnst_sheetColumnCount_col)};
        double loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm =
                   loc_graphics_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm,
               loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm =
                   loc_graphics_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm,
               loc_graphics_call_x_dbl_val_size_halfCutSize_mm =
                   int_job_call_calculate_cutSize_x_x_int_mm(
                       stickerSize(loc_graphics_call_bor_matrixCode_ptrC_res_code_x, loc_graphics_call_x_bool_val_flag_isAnchor_x)) /
                   2.;
        bool loc_graphics_call_x_bool_val_flag_hasCabinetModel_x =
            loc_graphics_call_x_bool_val_flag_isAnchor_x &&
            prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte;
        if(!prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x &&
            !loc_graphics_call_x_bool_val_flag_hasCabinetModel_x) {
            for(int loc_graphics_call_x_int_val_res_horizontalDirection_x = -1;
                loc_graphics_call_x_int_val_res_horizontalDirection_x <= 1;
                loc_graphics_call_x_int_val_res_horizontalDirection_x += 2)
                for(int loc_graphics_call_x_int_val_res_verticalDirection_x = -1;
                    loc_graphics_call_x_int_val_res_verticalDirection_x <= 1;
                    loc_graphics_call_x_int_val_res_verticalDirection_x += 2) {
                    double loc_graphics_call_x_dbl_val_coordinate_edgeHorizontalCoordinate_mm =
                               loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm +
                               loc_graphics_call_x_int_val_res_horizontalDirection_x * loc_graphics_call_x_dbl_val_size_halfCutSize_mm,
                           loc_graphics_call_x_dbl_val_coordinate_edgeVerticalCoordinate_mm =
                               loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm +
                               loc_graphics_call_x_int_val_res_verticalDirection_x * loc_graphics_call_x_dbl_val_size_halfCutSize_mm;
                    int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                        loc_graphics_call_x_dbl_val_coordinate_edgeHorizontalCoordinate_mm +
                            (loc_graphics_call_x_int_val_res_horizontalDirection_x < 0 ? -2.5 : 0.5),
                        loc_graphics_call_x_dbl_val_coordinate_edgeVerticalCoordinate_mm - .10,
                        2,
                        .20,
                        mac_graphics_call_x_colorref_val_cnst_inkColor_x);
                    int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                        loc_graphics_call_x_dbl_val_coordinate_edgeHorizontalCoordinate_mm - .10,
                        loc_graphics_call_x_dbl_val_coordinate_edgeVerticalCoordinate_mm +
                            (loc_graphics_call_x_int_val_res_verticalDirection_x < 0 ? -2.5 : 0.5),
                        .20,
                        2,
                        mac_graphics_call_x_colorref_val_cnst_inkColor_x);
                }
            if(loc_graphics_call_x_bool_val_flag_isAnchor_x)
                int_graphics_call_draw_text_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                    loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm +
                        (loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm < 105 ? 28 : -28),
                    loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
                    23,
                    4,
                    loc_graphics_call_bor_wChr_arr4CPtrC_buffer_positionName_elem[loc_graphics_call_x_size_val_idx_codeIndex_elem],
                    mac_graphics_call_x_colorref_val_cnst_tagColor_x);
            else
                int_graphics_call_draw_deviceIdentifier_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                    loc_graphics_call_bor_matrixCode_ptrC_res_code_x,
                    (int)loc_graphics_call_x_size_val_idx_codeIndex_elem,
                    loc_graphics_call_x_bool_val_flag_isPlate_x,
                    prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem,
                    loc_graphics_call_x_bool_val_flag_hasTrayAccessory_x,
                    loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
                    loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm);
        }
        int_graphics_call_draw_matrixCode_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
            loc_graphics_call_bor_matrixCode_ptrC_res_code_x,
            loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
            loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
            loc_graphics_call_x_bool_val_flag_isAnchor_x,
            prm_graphics_call_x_bool_val_flag_shouldDrawSymbol_x,
            loc_graphics_call_x_bool_val_flag_hasCabinetModel_x);
        if(loc_graphics_call_x_bool_val_flag_hasCabinetModel_x &&
            !prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x)
            int_graphics_call_draw_cornerMarker_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
                prm_graphics_call_bor_job_ptrC_in_job_x,
                (int)loc_graphics_call_x_size_val_idx_codeIndex_elem,
                loc_graphics_call_x_dbl_val_coordinate_horizontalCoordinate_mm,
                loc_graphics_call_x_dbl_val_coordinate_verticalCoordinate_mm,
                true);
    }
    if(!prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x){
        if(loc_graphics_call_x_bool_val_flag_hasTrayAccessory_x && !int_job_call_is_dualFace_x_x_bool_x(prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem))
            int_graphics_call_draw_accessory_x_x_void_x(
                prm_graphics_call_bor_page_ptr_io_page_x, loc_graphics_call_x_bool_val_flag_isPlate_x);
        int_graphics_call_draw_rectangle_x_x_void_x(
            prm_graphics_call_bor_page_ptr_io_page_x, 20, 280, 50, .25, mac_graphics_call_x_colorref_val_cnst_inkColor_x);
        int_graphics_call_draw_rectangle_x_x_void_x(
            prm_graphics_call_bor_page_ptr_io_page_x, 20, 279, .2, 2, mac_graphics_call_x_colorref_val_cnst_inkColor_x);
        int_graphics_call_draw_rectangle_x_x_void_x(
            prm_graphics_call_bor_page_ptr_io_page_x, 69.8, 279, .2, 2, mac_graphics_call_x_colorref_val_cnst_inkColor_x);
        int_graphics_call_draw_text_x_x_void_x(
            prm_graphics_call_bor_page_ptr_io_page_x, 45, 284, 50, 3, L"50 mm", mac_graphics_call_x_colorref_val_cnst_inkColor_x);
    }
}
size_t ext_graphics_call_calculate_pageCount_x_x_size_page(
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x) {
    return (prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_size_val_cnt_codeCount_elem +
               file_job_call_x_int_val_cnst_labelCountPerPage_elem - 1) /
           file_job_call_x_int_val_cnst_labelCountPerPage_elem;
}
void ext_graphics_call_draw_vectorOverlay_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    FILE *prm_graphics_call_bor_file_ptr_hdl_vectorStream_x) {
    prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_file_ptr_hdl_vectorStream_x =
        prm_graphics_call_bor_file_ptr_hdl_vectorStream_x;
    int_graphics_call_draw_labelSheet_x_x_void_x(prm_graphics_call_bor_page_ptr_io_page_x,
        prm_graphics_call_bor_job_ptrC_in_job_x,
        prm_graphics_call_x_size_val_idx_pageIndex_page,
        true);
}

/* The printer DC starts at the printable margin. Draw in units of 0.01 mm
   with the same physical paper origin and rectangles as the PDF. */
bool ext_graphics_call_draw_stickerSheet_x_x_bool_x(HDC prm_graphics_call_bor_hdc_val_hdl_deviceContext_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page) {
    int loc_graphics_call_x_int_val_idx_savedContextIndex_x=SaveDC(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x);
    if(!loc_graphics_call_x_int_val_idx_savedContextIndex_x)return false;
    file_graphics_call_x_recPage_val_als_page_x loc_graphics_call_x_page_val_res_page_x = {
        .fld_graphics_call_own_hdc_val_hdl_deviceContext_x = prm_graphics_call_bor_hdc_val_hdl_deviceContext_x,
        .fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm = 100};
    bool loc_graphics_call_x_bool_val_flag_isSuccessful_x =
        SetMapMode(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, MM_ANISOTROPIC) &&
        SetWindowExtEx(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, 2540, 2540, NULL) &&
        SetViewportExtEx(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x,
            GetDeviceCaps(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, LOGPIXELSX),
            GetDeviceCaps(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, LOGPIXELSY),
            NULL) &&
        SetViewportOrgEx(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x,
            -GetDeviceCaps(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, PHYSICALOFFSETX),
            -GetDeviceCaps(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, PHYSICALOFFSETY),
            NULL) &&
        SetBkMode(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, TRANSPARENT);
    if(loc_graphics_call_x_bool_val_flag_isSuccessful_x)
        int_graphics_call_draw_labelSheet_x_x_void_x(&loc_graphics_call_x_page_val_res_page_x,
            prm_graphics_call_bor_job_ptrC_in_job_x,
            prm_graphics_call_x_size_val_idx_pageIndex_page,
            true);
    return RestoreDC(prm_graphics_call_bor_hdc_val_hdl_deviceContext_x, loc_graphics_call_x_int_val_idx_savedContextIndex_x) &&
           loc_graphics_call_x_bool_val_flag_isSuccessful_x &&
           !loc_graphics_call_x_page_val_res_page_x.fld_graphics_call_x_bool_val_flag_hasFailed_x;
}

static bool int_graphics_call_create_canvas_x_x_bool_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_out_page_x,
    int prm_graphics_call_x_int_val_size_width_mm,
    int prm_graphics_call_x_int_val_size_height_mm,
    int prm_graphics_call_x_int_val_ratio_scale_pxPerMm) {
    *prm_graphics_call_bor_page_ptr_out_page_x = (file_graphics_call_x_recPage_val_als_page_x){
        .fld_graphics_call_x_int_val_size_width_px =
            prm_graphics_call_x_int_val_size_width_mm * prm_graphics_call_x_int_val_ratio_scale_pxPerMm,
        .fld_graphics_call_x_int_val_size_height_px =
            prm_graphics_call_x_int_val_size_height_mm * prm_graphics_call_x_int_val_ratio_scale_pxPerMm,
        .fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm = prm_graphics_call_x_int_val_ratio_scale_pxPerMm,
        .fld_graphics_call_x_dbl_val_graphics_horizontalCenter_mm = prm_graphics_call_x_int_val_size_width_mm / 2.,
        .fld_graphics_call_x_dbl_val_graphics_verticalCenter_mm = prm_graphics_call_x_int_val_size_height_mm / 2.};
    BITMAPINFO loc_graphics_call_x_bitmapinfo_val_res_bitmapInformation_x = {
        .bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER),
            .biWidth = prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_x_int_val_size_width_px,
            .biHeight = -prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_x_int_val_size_height_px,
            .biPlanes = 1,
            .biBitCount = 32,
            .biCompression = BI_RGB}};
    prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x=CreateCompatibleDC(NULL);
    if(!prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x)return false;
    prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hbitmap_val_hdl_bitmap_x =
        CreateDIBSection(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            &loc_graphics_call_x_bitmapinfo_val_res_bitmapInformation_x,
            DIB_RGB_COLORS,
            (void **)&prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte,
            NULL,
            0);
    if(!prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hbitmap_val_hdl_bitmap_x) {
        ext_graphics_call_release_page_x_x_void_x(prm_graphics_call_bor_page_ptr_out_page_x);
        return false;
    }
    prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_bor_hgdiobj_val_hdl_previousObject_x =
        SelectObject(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hbitmap_val_hdl_bitmap_x);
    SelectObject(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,GetStockObject(DC_BRUSH));
    SelectObject(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,GetStockObject(NULL_PEN));
    SetBkMode(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,TRANSPARENT);
    int_graphics_call_draw_rectangle_x_x_void_x(prm_graphics_call_bor_page_ptr_out_page_x,
        0,
        0,
        prm_graphics_call_x_int_val_size_width_mm,
        prm_graphics_call_x_int_val_size_height_mm,
        mac_graphics_call_x_colorref_val_cnst_paperColor_x);
    return true;
}

bool ext_graphics_call_draw_page_x_x_bool_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_out_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    int prm_graphics_call_x_int_val_ratio_scale_pxPerMm,
    bool prm_graphics_call_x_bool_val_flag_shouldPrint_x) {
    bool loc_graphics_call_x_bool_val_flag_isPlate_x =
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x &&
        !prm_graphics_call_x_bool_val_flag_shouldPrint_x;
    int loc_graphics_call_x_int_val_size_width_mm = loc_graphics_call_x_bool_val_flag_isPlate_x ? int_job_call_get_trayWidth_x_x_int_mm(prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem) : 210,
        loc_graphics_call_x_int_val_size_height_mm = loc_graphics_call_x_bool_val_flag_isPlate_x ? 512 : 297;
    if(!int_graphics_call_create_canvas_x_x_bool_x(prm_graphics_call_bor_page_ptr_out_page_x,
           loc_graphics_call_x_int_val_size_width_mm,
           loc_graphics_call_x_int_val_size_height_mm,
           prm_graphics_call_x_int_val_ratio_scale_pxPerMm))
        return false;
    if(loc_graphics_call_x_bool_val_flag_isPlate_x)
        int_graphics_call_draw_tray_x_x_void_x(
            prm_graphics_call_bor_page_ptr_out_page_x, prm_graphics_call_bor_job_ptrC_in_job_x, false);
    else
        int_graphics_call_draw_labelSheet_x_x_void_x(prm_graphics_call_bor_page_ptr_out_page_x,
            prm_graphics_call_bor_job_ptrC_in_job_x,
            prm_graphics_call_x_size_val_idx_pageIndex_page,
            !prm_graphics_call_x_bool_val_flag_shouldPrint_x);
    GdiFlush();
    return true;
}

/* Draw directly into the same cropped area that is visible in the preview. */
bool ext_graphics_call_draw_preview_x_x_bool_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_out_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    bool prm_graphics_call_x_bool_val_flag_shouldDrawSticker_x) {
    size_t loc_graphics_call_x_size_val_cnt_remainingCodeCount_elem =
        prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_size_val_cnt_codeCount_elem -
        prm_graphics_call_x_size_val_idx_pageIndex_page * file_job_call_x_int_val_cnst_labelCountPerPage_elem;
    int loc_graphics_call_x_int_val_res_labelMode_x =
        prm_graphics_call_x_bool_val_flag_shouldDrawSticker_x &&
                prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                        .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x
            ? file_job_call_x_int_val_cnst_markerMode_x
            : prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                  .fld_job_call_x_int_val_setting_labelMode_x;
    file_job_call_x_recPreviewArea_val_als_previewArea_x loc_graphics_call_x_previewArea_val_res_previewArea_x =
        int_job_call_calculate_previewArea_x_x_previewArea_x(loc_graphics_call_x_int_val_res_labelMode_x,
            (int)min(loc_graphics_call_x_size_val_cnt_remainingCodeCount_elem, file_job_call_x_int_val_cnst_labelCountPerPage_elem));
    if(loc_graphics_call_x_int_val_res_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x)
        loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm = int_job_call_get_trayWidth_x_x_int_mm(prm_graphics_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem);
    if(!int_graphics_call_create_canvas_x_x_bool_x(prm_graphics_call_bor_page_ptr_out_page_x,
           loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm,
           loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_height_mm,
           loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm))
        return false;
    if(loc_graphics_call_x_int_val_res_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x) {
        int_graphics_call_draw_tray_x_x_void_x(
            prm_graphics_call_bor_page_ptr_out_page_x, prm_graphics_call_bor_job_ptrC_in_job_x, true);
        return true;
    } else {
        if(loc_graphics_call_x_int_val_res_labelMode_x == file_job_call_x_int_val_cnst_deviceMode_x)
            SetViewportOrgEx(prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
                -9 * loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm,
                -7 * loc_graphics_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm,
                NULL);
        int_graphics_call_draw_labelSheet_x_x_void_x(prm_graphics_call_bor_page_ptr_out_page_x,
            prm_graphics_call_bor_job_ptrC_in_job_x,
            prm_graphics_call_x_size_val_idx_pageIndex_page,
            true);
    }
    GdiFlush();
    size_t loc_graphics_call_x_size_val_cnt_byteCount_byte =
        (size_t)prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_x_int_val_size_width_px *
        prm_graphics_call_bor_page_ptr_out_page_x->fld_graphics_call_x_int_val_size_height_px * 4;
    for(size_t loc_graphics_call_x_size_val_off_opacityOffset_byte = 3;
        loc_graphics_call_x_size_val_off_opacityOffset_byte < loc_graphics_call_x_size_val_cnt_byteCount_byte;
        loc_graphics_call_x_size_val_off_opacityOffset_byte += 4)
        prm_graphics_call_bor_page_ptr_out_page_x
            ->fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte[loc_graphics_call_x_size_val_off_opacityOffset_byte] = 255;
    return true;
}

void ext_graphics_call_release_page_x_x_void_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x){
    if(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_hgdiobj_val_hdl_previousObject_x)
        SelectObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x,
            prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_bor_hgdiobj_val_hdl_previousObject_x);
    if(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hbitmap_val_hdl_bitmap_x)
        DeleteObject(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hbitmap_val_hdl_bitmap_x);
    if(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x)
        DeleteDC(prm_graphics_call_bor_page_ptr_io_page_x->fld_graphics_call_own_hdc_val_hdl_deviceContext_x);
    *prm_graphics_call_bor_page_ptr_io_page_x=(file_graphics_call_x_recPage_val_als_page_x){0};
}
