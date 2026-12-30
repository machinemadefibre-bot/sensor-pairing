#include "binding.h"
#include "pixels.h"
#include "grid.h"
#include "quirc_internal.h"
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <limits.h>

/* One photo at a time. Reuse the input stripe, decoder and working area across ROIs. */
typedef struct { double fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x; } file_vision_any_x_recPoint_val_als_point_x;
static struct quirc *int_vision_wrk_own_recQuirc_ptr_stat_decoder_x;
static uint8_t *int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px, *int_vision_wrk_own_u8_ptr_stat_stripe_px, *int_vision_wrk_own_u8_ptr_stat_work_px;
static unsigned int_vision_wrk_x_uint_val_dim_width_px, int_vision_wrk_x_uint_val_dim_height_px, int_vision_wrk_x_uint_val_cnt_loadedRow_row;
static unsigned int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px, int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px;
static int int_vision_wrk_x_int_val_dim_decoderWidth_px, int_vision_wrk_x_int_val_dim_decoderHeight_px, int_vision_wrk_x_int_val_err_fatalError_x, int_vision_wrk_x_int_val_flag_isCalibrated_x, int_vision_wrk_x_int_val_stat_issue_x;
static unsigned int_vision_wrk_x_uint_val_mask_cornerPresence_bit;
/* TL TR BR BL in bits 0..3. Issue: -1 none, -2 foreign mold, -3 geometry, -4 mixed cabinets,
   0..3 repeated or inconsistent corner. Only valid after locate(). */
unsigned corner_mask(void) {return int_vision_wrk_x_uint_val_mask_cornerPresence_bit;}
int corner_issue(void) {return int_vision_wrk_x_int_val_stat_issue_x;}
static unsigned int_vision_wrk_x_uint_val_cap_workBuffer_px;
static file_vision_any_x_recPoint_val_als_point_x int_vision_wrk_own_point_arr4_stat_corner_px[4], int_vision_wrk_own_point_arr4_stat_metricCorner_mm[4];
static double int_tray_wrk_own_dbl_arr4_len_displacement_px[4];
static char int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[4][QUIRC_MAX_PAYLOAD+1];
extern char *input(void);
typedef double file_vision_any_x_dbl_arr3Arr3_als_matrix_x[3][3];
static file_vision_any_x_dbl_arr3Arr3_als_matrix_x int_vision_wrk_x_matrix_val_stat_projectionMatrix_x;
static char int_vision_wrk_own_char_arr8897_stat_code_byte[QUIRC_MAX_PAYLOAD+1];
static int int_vision_wrk_x_int_val_flag_isAmbiguous_x;
static double int_vision_wrk_x_dbl_val_stat_labelRadius_px;
static file_vision_any_x_recPoint_val_als_point_x int_tray_wrk_own_point_arr4_geometry_vertexList_px[4];
static int int_tray_wrk_x_int_val_flag_isCloseUp_x;
static int int_tray_wrk_x_int_val_version_protocol_x;
static char int_tray_wrk_own_char_arr8897_identity_door_byte[QUIRC_MAX_PAYLOAD+1];
/* Positions in the full, unrotated source frame. The matching radius
   is a quarter diagonal of the decoded symbol, excluding quiet zones. */
typedef struct {double fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,fld_vision_wrk_x_dbl_val_dim_radius_x;} file_vision_any_x_recDetection_val_als_detection_x;
static file_vision_any_x_recDetection_val_als_detection_x int_vision_wrk_x_detection_val_stat_observed_x, int_vision_wrk_own_detection_arr4_stat_observedMarkerList_x[4];
static double int_motion_wrk_own_dbl_arr90_stat_projection_x[90];

/* Only the codes explicitly registered for this frame participate. A
   second physical copy of the same payload makes it unusable as an
   identity match, without affecting independent slot reads. */
static char int_tray_wrk_own_char_arr24Arr8897_stat_identity_byte[24][QUIRC_MAX_PAYLOAD+1];
static file_vision_any_x_recDetection_val_als_detection_x int_tray_wrk_own_detection_arr24_res_center_px[24];
static int int_tray_wrk_x_int_val_cnt_reference_elem;

int slot_hint(int prm_tray_wrk_x_int_val_idx_slot_elem) {
    if ((unsigned)prm_tray_wrk_x_int_val_idx_slot_elem>=24 ||
        prm_tray_wrk_x_int_val_idx_slot_elem!=int_tray_wrk_x_int_val_cnt_reference_elem || !*input()) return 0;
    strcpy(int_tray_wrk_own_char_arr24Arr8897_stat_identity_byte[prm_tray_wrk_x_int_val_idx_slot_elem],input());
    int_tray_wrk_own_detection_arr24_res_center_px[prm_tray_wrk_x_int_val_idx_slot_elem]=(file_vision_any_x_recDetection_val_als_detection_x){0};
    int_tray_wrk_x_int_val_cnt_reference_elem=prm_tray_wrk_x_int_val_idx_slot_elem+1;
    return 1;
}

const file_vision_any_x_recDetection_val_als_detection_x *slot_match(int prm_tray_wrk_x_int_val_idx_slot_elem) {
    if ((unsigned)prm_tray_wrk_x_int_val_idx_slot_elem>=(unsigned)int_tray_wrk_x_int_val_cnt_reference_elem) return NULL;
    const file_vision_any_x_recDetection_val_als_detection_x *loc_tray_wrk_bor_detection_ptrC_res_center_px =
        &int_tray_wrk_own_detection_arr24_res_center_px[prm_tray_wrk_x_int_val_idx_slot_elem];
    return loc_tray_wrk_bor_detection_ptrC_res_center_px->fld_vision_wrk_x_dbl_val_dim_radius_x>0 ?
        loc_tray_wrk_bor_detection_ptrC_res_center_px : NULL;
}

static void int_tray_wrk_match_device_x_x_void_x(file_vision_any_x_recDetection_val_als_detection_x prm_tray_wrk_x_detection_val_in_observation_px) {
    for (int loc_tray_wrk_x_int_val_idx_slot_elem=0;
         loc_tray_wrk_x_int_val_idx_slot_elem<int_tray_wrk_x_int_val_cnt_reference_elem;
         loc_tray_wrk_x_int_val_idx_slot_elem++) {
        if (strcmp(int_vision_wrk_own_char_arr8897_stat_code_byte,int_tray_wrk_own_char_arr24Arr8897_stat_identity_byte[loc_tray_wrk_x_int_val_idx_slot_elem])) continue;
        file_vision_any_x_recDetection_val_als_detection_x *loc_tray_wrk_bor_detection_ptr_io_center_px =
            &int_tray_wrk_own_detection_arr24_res_center_px[loc_tray_wrk_x_int_val_idx_slot_elem];
        if (!loc_tray_wrk_bor_detection_ptr_io_center_px->fld_vision_wrk_x_dbl_val_dim_radius_x)
            *loc_tray_wrk_bor_detection_ptr_io_center_px=prm_tray_wrk_x_detection_val_in_observation_px;
        else if (hypot(loc_tray_wrk_bor_detection_ptr_io_center_px->fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-prm_tray_wrk_x_detection_val_in_observation_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                       loc_tray_wrk_bor_detection_ptr_io_center_px->fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-prm_tray_wrk_x_detection_val_in_observation_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)>
                 fmin(loc_tray_wrk_bor_detection_ptr_io_center_px->fld_vision_wrk_x_dbl_val_dim_radius_x,prm_tray_wrk_x_detection_val_in_observation_px.fld_vision_wrk_x_dbl_val_dim_radius_x))
            loc_tray_wrk_bor_detection_ptr_io_center_px->fld_vision_wrk_x_dbl_val_dim_radius_x=-1;
    }
}

static void int_candidate_wrk_detect_code_x_x_void_x(int);
static void int_assist_wrk_clear_state_x_x_void_x(void);
static void int_candidate_wrk_clear_state_x_x_void_x(void);
void release_photo(void) {
    memset(int_motion_wrk_own_dbl_arr90_stat_projection_x,0,sizeof int_motion_wrk_own_dbl_arr90_stat_projection_x);
    int_candidate_wrk_clear_state_x_x_void_x();
    int_assist_wrk_clear_state_x_x_void_x();
    int_tray_wrk_x_int_val_cnt_reference_elem=0;
    free(int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px); free(int_vision_wrk_own_u8_ptr_stat_stripe_px); free(int_vision_wrk_own_u8_ptr_stat_work_px);
    if (int_vision_wrk_own_recQuirc_ptr_stat_decoder_x) quirc_destroy(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);
    int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px = int_vision_wrk_own_u8_ptr_stat_stripe_px = int_vision_wrk_own_u8_ptr_stat_work_px = NULL;
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x = NULL;
    int_vision_wrk_x_uint_val_dim_width_px = int_vision_wrk_x_uint_val_dim_height_px = int_vision_wrk_x_uint_val_cnt_loadedRow_row = int_vision_wrk_x_uint_val_cap_workBuffer_px = int_vision_wrk_x_int_val_dim_decoderWidth_px = int_vision_wrk_x_int_val_dim_decoderHeight_px = int_vision_wrk_x_int_val_flag_isCalibrated_x = 0;
    int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px = int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px = 0;
    int_tray_wrk_x_int_val_version_protocol_x=0;
    *int_tray_wrk_own_char_arr8897_identity_door_byte=0;
}
uint8_t *frame(unsigned prm_vision_wrk_x_uint_val_dim_width_px, unsigned prm_vision_wrk_x_uint_val_dim_height_px) {
    release_photo();
    if (!ext_binding_call_is_validPhoto_x_x_int_x(prm_vision_wrk_x_uint_val_dim_width_px,prm_vision_wrk_x_uint_val_dim_height_px)) return NULL;
    int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px = malloc(prm_vision_wrk_x_uint_val_dim_width_px*prm_vision_wrk_x_uint_val_dim_height_px);
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x = quirc_new();
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || !int_vision_wrk_own_recQuirc_ptr_stat_decoder_x) {
        release_photo();
        return NULL;
    }
    int_vision_wrk_x_uint_val_dim_width_px = prm_vision_wrk_x_uint_val_dim_width_px; int_vision_wrk_x_uint_val_dim_height_px = int_vision_wrk_x_uint_val_cnt_loadedRow_row = prm_vision_wrk_x_uint_val_dim_height_px;
    return int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px;
}
uint8_t *photo(unsigned prm_vision_wrk_x_uint_val_dim_width_px, unsigned prm_vision_wrk_x_uint_val_dim_height_px) {
    if (!frame(prm_vision_wrk_x_uint_val_dim_width_px,prm_vision_wrk_x_uint_val_dim_height_px)) return NULL;
    int_vision_wrk_x_uint_val_cnt_loadedRow_row = 0;
    int_vision_wrk_own_u8_ptr_stat_stripe_px = malloc(prm_vision_wrk_x_uint_val_dim_width_px*4*file_binding_any_x_int_val_cnst_lineBatch_row);
    if (!int_vision_wrk_own_u8_ptr_stat_stripe_px) release_photo();
    return int_vision_wrk_own_u8_ptr_stat_stripe_px;
}
int push_rows(unsigned prm_vision_wrk_x_uint_val_dim_stripeHeight_px) {
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || !ext_binding_call_is_validStripe_x_x_int_x(int_vision_wrk_x_uint_val_dim_height_px,int_vision_wrk_x_uint_val_cnt_loadedRow_row,prm_vision_wrk_x_uint_val_dim_stripeHeight_px)) return 0;
    int_pixel_wrk_convert_colorToGrayscale_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+int_vision_wrk_x_uint_val_dim_width_px*int_vision_wrk_x_uint_val_cnt_loadedRow_row,int_vision_wrk_own_u8_ptr_stat_stripe_px,prm_vision_wrk_x_uint_val_dim_stripeHeight_px*int_vision_wrk_x_uint_val_dim_width_px);
    int_vision_wrk_x_uint_val_cnt_loadedRow_row += prm_vision_wrk_x_uint_val_dim_stripeHeight_px;
    return 1;
}

static uint8_t *int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(int prm_vision_wrk_x_int_val_dim_width_px, int prm_vision_wrk_x_int_val_dim_height_px, int prm_vision_wrk_x_int_val_flag_shouldKeepSource_x) {
    if (!int_vision_wrk_own_recQuirc_ptr_stat_decoder_x || !ext_binding_call_is_validRegion_x_x_int_x(prm_vision_wrk_x_int_val_dim_width_px,prm_vision_wrk_x_int_val_dim_height_px)) return NULL;
    unsigned loc_vision_wrk_x_uint_val_cap_requiredBuffer_px = (unsigned)prm_vision_wrk_x_int_val_dim_width_px * prm_vision_wrk_x_int_val_dim_height_px;
    if (prm_vision_wrk_x_int_val_flag_shouldKeepSource_x && loc_vision_wrk_x_uint_val_cap_requiredBuffer_px>int_vision_wrk_x_uint_val_cap_workBuffer_px) {
        uint8_t *loc_vision_wrk_own_u8_ptr_out_nextBuffer_px = realloc(int_vision_wrk_own_u8_ptr_stat_work_px,loc_vision_wrk_x_uint_val_cap_requiredBuffer_px);
        if (!loc_vision_wrk_own_u8_ptr_out_nextBuffer_px) return NULL;
        int_vision_wrk_own_u8_ptr_stat_work_px=loc_vision_wrk_own_u8_ptr_out_nextBuffer_px; int_vision_wrk_x_uint_val_cap_workBuffer_px=loc_vision_wrk_x_uint_val_cap_requiredBuffer_px;
    }
    if (prm_vision_wrk_x_int_val_dim_width_px!=int_vision_wrk_x_int_val_dim_decoderWidth_px || prm_vision_wrk_x_int_val_dim_height_px!=int_vision_wrk_x_int_val_dim_decoderHeight_px) {
        if (quirc_resize(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,prm_vision_wrk_x_int_val_dim_width_px,prm_vision_wrk_x_int_val_dim_height_px)) return NULL;
        int_vision_wrk_x_int_val_dim_decoderWidth_px=prm_vision_wrk_x_int_val_dim_width_px; int_vision_wrk_x_int_val_dim_decoderHeight_px=prm_vision_wrk_x_int_val_dim_height_px;
    }
    return quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
}
static inline uint8_t int_vision_wrk_sample_pixel_x_x_u8_x(double prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_px, double prm_vision_wrk_x_dbl_val_in_verticalCoordinate_px) {
    return int_pixel_wrk_sample_grayscalePixel_x_x_u8_x(int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_px,prm_vision_wrk_x_dbl_val_in_verticalCoordinate_px);
}

static void int_vision_wrk_denoise_image_x_x_void_x(const uint8_t *prm_vision_wrk_bor_u8_ptrC_in_image_px) {
    int_pixel_wrk_smooth_neighborhood3_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,prm_vision_wrk_bor_u8_ptrC_in_image_px,int_vision_wrk_x_int_val_dim_decoderWidth_px,int_vision_wrk_x_int_val_dim_decoderHeight_px);
}

#include "hybrid.h"
static void int_vision_wrk_filter_localNeighborhood_x_x_void_x(uint8_t *prm_vision_wrk_bor_u8_ptr_out_output_x, int prm_vision_wrk_x_int_val_dim_radius_px, enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_vision_wrk_x_enumFilter_val_in_kind_x) {
    if (prm_vision_wrk_x_enumFilter_val_in_kind_x==file_hybrid_any_x_int_val_cnst_hybrid_x && int_vision_wrk_x_int_val_dim_decoderWidth_px>=40 && int_vision_wrk_x_int_val_dim_decoderHeight_px>=40)
        int_hybrid_wrk_binarize_image_x_x_void_x(prm_vision_wrk_bor_u8_ptr_out_output_x);
    else int_pixel_wrk_filter_window_x_x_void_x(prm_vision_wrk_bor_u8_ptr_out_output_x,int_vision_wrk_own_u8_ptr_stat_work_px,int_vision_wrk_x_int_val_dim_decoderWidth_px,int_vision_wrk_x_int_val_dim_decoderHeight_px,prm_vision_wrk_x_int_val_dim_radius_px,prm_vision_wrk_x_enumFilter_val_in_kind_x);
}
static int int_vision_wrk_decode_moduleGrid_x_x_int_x(struct quirc_code *prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,struct quirc_data *prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x) {
    if (!quirc_decode(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x)) return 1;
    quirc_flip(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x);
    return !quirc_decode(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x);
}
#include "recover.h"
/* On soft edges a distorted outer finder corner can spoil the projective
   fit. Re-sample the *same* symbol using the three finder centroids. The
   QR standard separates adjacent finder centers by size - 7 modules.
   The complete payload still has to pass the normal QR decoder. */
static int int_vision_wrk_resample_grid_x_x_int_x(int prm_vision_wrk_x_int_val_idx_position_elem,struct quirc_code *prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,struct quirc_data *prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x,const uint8_t *prm_vision_wrk_bor_u8_ptrC_in_source_px) {
    struct quirc_grid *loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x=&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids[prm_vision_wrk_x_int_val_idx_position_elem];
    file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_own_point_arr3_stat_point_px[3];
    for (int loc_vision_wrk_x_int_val_idx_secondIndex_elem=0;loc_vision_wrk_x_int_val_idx_secondIndex_elem<3;loc_vision_wrk_x_int_val_idx_secondIndex_elem++) loc_vision_wrk_own_point_arr3_stat_point_px[loc_vision_wrk_x_int_val_idx_secondIndex_elem]=int_recovery_wrk_get_finderCenter_x_x_point_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->capstones[loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->caps[loc_vision_wrk_x_int_val_idx_secondIndex_elem]]);
    const double loc_vision_wrk_x_dbl_cnst_stat_span_x=prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->size-7;
    const file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_cnst_stat_origin_x=loc_vision_wrk_own_point_arr3_stat_point_px[1];
    quirc_float_t loc_vision_wrk_own_quircFloatT_arr8_stat_saved_x[QUIRC_PERSPECTIVE_PARAMS];
    memcpy(loc_vision_wrk_own_quircFloatT_arr8_stat_saved_x,loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c,sizeof loc_vision_wrk_own_quircFloatT_arr8_stat_saved_x);
    loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[0]=(loc_vision_wrk_own_point_arr3_stat_point_px[2].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x)/loc_vision_wrk_x_dbl_cnst_stat_span_x; loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[1]=(loc_vision_wrk_own_point_arr3_stat_point_px[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x)/loc_vision_wrk_x_dbl_cnst_stat_span_x;
    loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[3]=(loc_vision_wrk_own_point_arr3_stat_point_px[2].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)/loc_vision_wrk_x_dbl_cnst_stat_span_x; loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[4]=(loc_vision_wrk_own_point_arr3_stat_point_px[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)/loc_vision_wrk_x_dbl_cnst_stat_span_x;
    loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[2]=loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-3.5*(loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[0]+loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[1]);
    loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[5]=loc_vision_wrk_x_point_cnst_stat_origin_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-3.5*(loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[3]+loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[4]);
    loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[6]=loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c[7]=0;
    quirc_extract(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,prm_vision_wrk_x_int_val_idx_position_elem,prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x);
    int loc_vision_wrk_x_int_val_flag_isValid_x=int_vision_wrk_decode_moduleGrid_x_x_int_x(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x);
    if (!loc_vision_wrk_x_int_val_flag_isValid_x) int_grid_wrk_sample_grayscaleGrid_x_x_void_x(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c,prm_vision_wrk_bor_u8_ptrC_in_source_px,int_vision_wrk_x_int_val_dim_decoderWidth_px,int_vision_wrk_x_int_val_dim_decoderHeight_px);
    memcpy(loc_vision_wrk_bor_recQuircGrid_ptr_stat_grid_x->c,loc_vision_wrk_own_quircFloatT_arr8_stat_saved_x,sizeof loc_vision_wrk_own_quircFloatT_arr8_stat_saved_x);
    return loc_vision_wrk_x_int_val_flag_isValid_x || int_vision_wrk_decode_moduleGrid_x_x_int_x(prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x) || int_recovery_wrk_recover_code_x_x_int_x(loc_vision_wrk_own_point_arr3_stat_point_px,prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->size,prm_vision_wrk_bor_u8_ptrC_in_source_px,prm_vision_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,prm_vision_wrk_bor_recQuircData_ptr_out_decodedData_x);
}
static int int_vision_wrk_calculate_squareTransform_x_x_int_x(const file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_bor_point_ptrC_in_vertexList_x[4], file_vision_any_x_dbl_arr3Arr3_als_matrix_x prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x);
/* The image of the centre is the intersection of the diagonals,
   independent of the pose of the tray or the other labels. */
static file_vision_any_x_recPoint_val_als_point_x int_grid_wrk_get_symbolCenter_x_x_point_px(file_vision_any_x_recPoint_val_als_point_x prm_grid_wrk_x_point_val_in_center_px) {
    file_vision_any_x_dbl_arr3Arr3_als_matrix_x loc_grid_wrk_x_matrix_val_res_projection_x;
    if (!int_vision_wrk_calculate_squareTransform_x_x_int_x(int_tray_wrk_own_point_arr4_geometry_vertexList_px,loc_grid_wrk_x_matrix_val_res_projection_x))
        return prm_grid_wrk_x_point_val_in_center_px;
    double loc_grid_wrk_x_dbl_val_stat_denominator_x=loc_grid_wrk_x_matrix_val_res_projection_x[2][0]+loc_grid_wrk_x_matrix_val_res_projection_x[2][1]+2;
    return (file_vision_any_x_recPoint_val_als_point_x){(loc_grid_wrk_x_matrix_val_res_projection_x[0][0]+loc_grid_wrk_x_matrix_val_res_projection_x[0][1]+2*loc_grid_wrk_x_matrix_val_res_projection_x[0][2])/loc_grid_wrk_x_dbl_val_stat_denominator_x,
                   (loc_grid_wrk_x_matrix_val_res_projection_x[1][0]+loc_grid_wrk_x_matrix_val_res_projection_x[1][1]+2*loc_grid_wrk_x_matrix_val_res_projection_x[1][2])/loc_grid_wrk_x_dbl_val_stat_denominator_x};
}
static int int_vision_wrk_read_code_x_x_int_x(const struct quirc_code *prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x,const struct quirc_data *prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x,file_vision_any_x_recPoint_val_als_point_x *prm_vision_wrk_bor_point_ptr_out_center_px) {
    if (!prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload_len) return 0;
    if (memchr(prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload,0,prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload_len)) {
        if (prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload_len<3 || prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload[0]!='V' || prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload[2]!=':') return 0;
        /* Propagate a malformed reserved envelope as a conflict, never
           truncate its tray identity at the embedded NUL. */
        strcpy(int_vision_wrk_own_char_arr8897_stat_code_byte,"V3:");
        *prm_vision_wrk_bor_point_ptr_out_center_px=(file_vision_any_x_recPoint_val_als_point_x){0};
        return 1;
    }
    int_vision_wrk_x_dbl_val_stat_labelRadius_px=0.25*hypot((double)prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[0].x-prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[2].x,
                            (double)prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[0].y-prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[2].y);
    prm_vision_wrk_bor_point_ptr_out_center_px->fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x=prm_vision_wrk_bor_point_ptr_out_center_px->fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x=0;
    for (int loc_vision_wrk_x_int_val_idx_secondIndex_elem=0;loc_vision_wrk_x_int_val_idx_secondIndex_elem<4;loc_vision_wrk_x_int_val_idx_secondIndex_elem++) {
        int_tray_wrk_own_point_arr4_geometry_vertexList_px[loc_vision_wrk_x_int_val_idx_secondIndex_elem]=(file_vision_any_x_recPoint_val_als_point_x){prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[loc_vision_wrk_x_int_val_idx_secondIndex_elem].x,prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[loc_vision_wrk_x_int_val_idx_secondIndex_elem].y};
        prm_vision_wrk_bor_point_ptr_out_center_px->fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x += prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[loc_vision_wrk_x_int_val_idx_secondIndex_elem].x * 0.25;
        prm_vision_wrk_bor_point_ptr_out_center_px->fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x += prm_vision_wrk_bor_recQuircCode_ptrC_in_encodedSymbol_x->corners[loc_vision_wrk_x_int_val_idx_secondIndex_elem].y * 0.25;
    }
    memcpy(int_vision_wrk_own_char_arr8897_stat_code_byte,prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload,prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload_len);
    int_vision_wrk_own_char_arr8897_stat_code_byte[prm_vision_wrk_bor_recQuircData_ptrC_in_decodedData_x->payload_len]=0;
    return 1;
}
static int int_vision_wrk_decode_symbol_x_x_int_x(int prm_vision_wrk_x_int_val_idx_position_elem, file_vision_any_x_recPoint_val_als_point_x *prm_vision_wrk_bor_point_ptr_out_center_px,const uint8_t *prm_vision_wrk_bor_u8_ptrC_in_source_px) {
    struct quirc_code loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x;
    struct quirc_data loc_vision_wrk_x_recQuircData_val_stat_decodedData_x;
    quirc_extract(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,prm_vision_wrk_x_int_val_idx_position_elem,&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x);
    if (loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x.size > QUIRC_MAX_GRID_SIZE || loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x.size < 21) return 0;
    if (!int_vision_wrk_decode_moduleGrid_x_x_int_x(&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x,&loc_vision_wrk_x_recQuircData_val_stat_decodedData_x) && !int_vision_wrk_resample_grid_x_x_int_x(prm_vision_wrk_x_int_val_idx_position_elem,&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x,&loc_vision_wrk_x_recQuircData_val_stat_decodedData_x,prm_vision_wrk_bor_u8_ptrC_in_source_px)) return 0;
    return int_vision_wrk_read_code_x_x_int_x(&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x,&loc_vision_wrk_x_recQuircData_val_stat_decodedData_x,prm_vision_wrk_bor_point_ptr_out_center_px);
}
/* Zero denotes a legacy board. The two receiver faces use 18 mm
   printed symbols, with the quiet zone outside the geometric fit. */
static int int_tray_wrk_x_int_val_cnt_faceSlot_elem;
double ext_tray_wrk_get_markerWidth_x_x_dbl_mm(void) {
    return int_tray_wrk_x_int_val_cnt_faceSlot_elem ? 18. : 20.;
}

/* Exactly eight reserved payloads. Return clockwise corner 0..3
   plus four for the back. Longer identifiers remain device codes. */
static int int_tray_wrk_parse_faceMarker_x_x_int_elem(const char *prm_tray_wrk_bor_char_ptrC_in_marker_byte) {
    if (prm_tray_wrk_bor_char_ptrC_in_marker_byte[0]!='M' ||
        (prm_tray_wrk_bor_char_ptrC_in_marker_byte[1]!='F' && prm_tray_wrk_bor_char_ptrC_in_marker_byte[1]!='B') ||
        (prm_tray_wrk_bor_char_ptrC_in_marker_byte[2]!='T' && prm_tray_wrk_bor_char_ptrC_in_marker_byte[2]!='B') ||
        (prm_tray_wrk_bor_char_ptrC_in_marker_byte[3]!='L' && prm_tray_wrk_bor_char_ptrC_in_marker_byte[3]!='R') ||
        prm_tray_wrk_bor_char_ptrC_in_marker_byte[4]) return -1;
    return 4*(prm_tray_wrk_bor_char_ptrC_in_marker_byte[1]=='B') +
        (prm_tray_wrk_bor_char_ptrC_in_marker_byte[2]=='T' ? prm_tray_wrk_bor_char_ptrC_in_marker_byte[3]=='R' : 2+(prm_tray_wrk_bor_char_ptrC_in_marker_byte[3]=='L'));
}

int set_marker(int prm_vision_wrk_x_int_val_idx_markerIndex_elem,double prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm) {
    if ((unsigned)prm_vision_wrk_x_int_val_idx_markerIndex_elem>=4 || !*input() || !isfinite(prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm) || !isfinite(prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm)) return 0;
    int loc_tray_wrk_x_int_val_idx_faceMarker_elem=int_tray_wrk_parse_faceMarker_x_x_int_elem(input());
    int loc_tray_wrk_x_int_val_cnt_faceSlot_elem=loc_tray_wrk_x_int_val_idx_faceMarker_elem<0 ? 0 : loc_tray_wrk_x_int_val_idx_faceMarker_elem<4 ? 16 : 24;
    if ((loc_tray_wrk_x_int_val_cnt_faceSlot_elem && (loc_tray_wrk_x_int_val_idx_faceMarker_elem&3)!=prm_vision_wrk_x_int_val_idx_markerIndex_elem) ||
        (prm_vision_wrk_x_int_val_idx_markerIndex_elem && loc_tray_wrk_x_int_val_cnt_faceSlot_elem!=int_tray_wrk_x_int_val_cnt_faceSlot_elem)) return 0;
    int_tray_wrk_x_int_val_cnt_faceSlot_elem=loc_tray_wrk_x_int_val_cnt_faceSlot_elem;
    int_vision_wrk_own_point_arr4_stat_metricCorner_mm[prm_vision_wrk_x_int_val_idx_markerIndex_elem]=(file_vision_any_x_recPoint_val_als_point_x){prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm};
    strcpy(int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[prm_vision_wrk_x_int_val_idx_markerIndex_elem],input());
    int_vision_wrk_x_int_val_flag_isCalibrated_x=0;
    return 1;
}
/* Four outer QR vertices and three independent finder centres per symbol.
   Point order is TL TR BR BL, then TL TR BL. Distances exclude quiet zone. */
static file_vision_any_x_recPoint_val_als_point_x int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px[4][7];
static int int_tray_wrk_own_int_arr4_size_moduleCount_module[4];
static const char *
int_tray_wrk_get_doorSuffix_x_bor_charPtrC_byte(const char *prm_tray_wrk_bor_char_ptrC_in_text_x) {
    return !strncmp(prm_tray_wrk_bor_char_ptrC_in_text_x, "V3:", 3) &&
                   strlen(prm_tray_wrk_bor_char_ptrC_in_text_x) > 6 &&
                   prm_tray_wrk_bor_char_ptrC_in_text_x[5] == ':'
               ? prm_tray_wrk_bor_char_ptrC_in_text_x + 6
               : NULL;
}
int cabinet_version(void) { return int_vision_wrk_x_int_val_flag_isCalibrated_x ? int_tray_wrk_x_int_val_version_protocol_x : 0; }
const char *cabinet_id(void) { return int_vision_wrk_x_int_val_flag_isCalibrated_x ? int_tray_wrk_own_char_arr8897_identity_door_byte : ""; }

static int int_tray_wrk_get_doorIndex_x_x_int_elem(const char *prm_tray_wrk_bor_char_ptrC_in_text_x) {
    if (!int_tray_wrk_get_doorSuffix_x_bor_charPtrC_byte(prm_tray_wrk_bor_char_ptrC_in_text_x))
        return -2;
    for (int loc_tray_wrk_x_int_val_idx_mark_elem = 0; loc_tray_wrk_x_int_val_idx_mark_elem < 4;
         loc_tray_wrk_x_int_val_idx_mark_elem++)
        if (!strncmp(int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[loc_tray_wrk_x_int_val_idx_mark_elem], "MOLD|12P_V1|", 12) &&
            !memcmp(prm_tray_wrk_bor_char_ptrC_in_text_x + 3, int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[loc_tray_wrk_x_int_val_idx_mark_elem] + 12,
                    2))
            return loc_tray_wrk_x_int_val_idx_mark_elem;
    return -2;
}

static void int_tray_wrk_find_landmark_x_x_void_x(int prm_tray_wrk_x_int_val_idx_labelIdentifier_elem,
                                                           const struct quirc_grid *prm_tray_wrk_bor_recQuircGrid_ptrC_grid_grid_x,
                                                           unsigned prm_tray_wrk_x_uint_val_origin_left_px,
                                                           unsigned prm_tray_wrk_x_uint_val_origin_top_px,
                                                           double prm_tray_wrk_x_dbl_val_scale_scale_x) {
    int_tray_wrk_own_int_arr4_size_moduleCount_module[prm_tray_wrk_x_int_val_idx_labelIdentifier_elem] =
        prm_tray_wrk_bor_recQuircGrid_ptrC_grid_grid_x->grid_size;
    for (int loc_tray_wrk_x_int_val_idx_rowIndex_elem = 0; loc_tray_wrk_x_int_val_idx_rowIndex_elem < 7;
         loc_tray_wrk_x_int_val_idx_rowIndex_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_item_px;
        if (loc_tray_wrk_x_int_val_idx_rowIndex_elem < 4)
            loc_tray_wrk_x_point_val_position_item_px =
                int_tray_wrk_own_point_arr4_geometry_vertexList_px[loc_tray_wrk_x_int_val_idx_rowIndex_elem];
        else
            loc_tray_wrk_x_point_val_position_item_px =
                int_recovery_wrk_get_finderCenter_x_x_point_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->capstones[prm_tray_wrk_bor_recQuircGrid_ptrC_grid_grid_x
                                                 ->caps[(loc_tray_wrk_x_int_val_idx_rowIndex_elem - 3) % 3]]);
        int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px
            [prm_tray_wrk_x_int_val_idx_labelIdentifier_elem][loc_tray_wrk_x_int_val_idx_rowIndex_elem] =
                (file_vision_any_x_recPoint_val_als_point_x){prm_tray_wrk_x_uint_val_origin_left_px +
                            prm_tray_wrk_x_dbl_val_scale_scale_x * loc_tray_wrk_x_point_val_position_item_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                        prm_tray_wrk_x_uint_val_origin_top_px +
                            prm_tray_wrk_x_dbl_val_scale_scale_x * loc_tray_wrk_x_point_val_position_item_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x};
    }
}

static int int_vision_wrk_find_anchor_x_x_int_x(const char *prm_vision_wrk_bor_char_ptrC_in_string_byte) {
    int loc_tray_wrk_x_int_val_idx_faceMarker_elem=int_tray_wrk_parse_faceMarker_x_x_int_elem(prm_vision_wrk_bor_char_ptrC_in_string_byte);
    if (loc_tray_wrk_x_int_val_idx_faceMarker_elem>=0)
        return int_tray_wrk_x_int_val_cnt_faceSlot_elem==(loc_tray_wrk_x_int_val_idx_faceMarker_elem<4 ? 16 : 24) ? loc_tray_wrk_x_int_val_idx_faceMarker_elem&3 : -2;
    if (prm_vision_wrk_bor_char_ptrC_in_string_byte[0]=='V' && prm_vision_wrk_bor_char_ptrC_in_string_byte[1]>='0' && prm_vision_wrk_bor_char_ptrC_in_string_byte[1]<='9' && prm_vision_wrk_bor_char_ptrC_in_string_byte[1+strspn(prm_vision_wrk_bor_char_ptrC_in_string_byte+1,"0123456789")]==':') return int_tray_wrk_get_doorIndex_x_x_int_elem(prm_vision_wrk_bor_char_ptrC_in_string_byte);
    if (int_tray_wrk_x_int_val_cnt_faceSlot_elem && prm_vision_wrk_bor_char_ptrC_in_string_byte[0]!='M') return -1;
    for (int loc_vision_wrk_x_int_val_idx_markerIndex_elem=0;loc_vision_wrk_x_int_val_idx_markerIndex_elem<4;loc_vision_wrk_x_int_val_idx_markerIndex_elem++) {
        const char *loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x=int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[loc_vision_wrk_x_int_val_idx_markerIndex_elem], *loc_vision_wrk_bor_char_ptrC_stat_observedMarker_x=prm_vision_wrk_bor_char_ptrC_in_string_byte;
        while (*loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x && (*loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x==*loc_vision_wrk_bor_char_ptrC_stat_observedMarker_x || (!int_tray_wrk_x_int_val_cnt_faceSlot_elem && *loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x=='|' && *loc_vision_wrk_bor_char_ptrC_stat_observedMarker_x==':'))) {loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x++;loc_vision_wrk_bor_char_ptrC_stat_observedMarker_x++;}
        if (!*loc_vision_wrk_bor_char_ptrC_stat_expectedMarker_x && !*loc_vision_wrk_bor_char_ptrC_stat_observedMarker_x) return loc_vision_wrk_x_int_val_idx_markerIndex_elem;
    }
    return !strncmp(prm_vision_wrk_bor_char_ptrC_in_string_byte,"MOLD|",5) || !strncmp(prm_vision_wrk_bor_char_ptrC_in_string_byte,"MOLD:",5) ? -2 : -1;
}
/* Exact integer tiles need no interpolation and no second gray buffer. */
static void int_vision_wrk_extract_region_x_x_void_x(uint8_t *prm_vision_wrk_bor_u8_ptr_out_destination_px, unsigned prm_vision_wrk_x_uint_val_off_horizontalOrigin_px, unsigned prm_vision_wrk_x_uint_val_off_verticalOrigin_px, double prm_vision_wrk_x_dbl_val_in_step_x) {
    if (prm_vision_wrk_x_dbl_val_in_step_x==1) {
        for (int loc_vision_wrk_x_int_val_stat_verticalCoordinate_px=0;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px<int_vision_wrk_x_int_val_dim_decoderHeight_px;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px++) memcpy(prm_vision_wrk_bor_u8_ptr_out_destination_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*int_vision_wrk_x_int_val_dim_decoderWidth_px,int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+(prm_vision_wrk_x_uint_val_off_verticalOrigin_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px)*int_vision_wrk_x_uint_val_dim_width_px+prm_vision_wrk_x_uint_val_off_horizontalOrigin_px,int_vision_wrk_x_int_val_dim_decoderWidth_px);
        return;
    }
    /* Axis-aligned scaling has the same source columns on every row.
       Keep the exact binary64 fractions and horizontal-first rounding. */
    unsigned loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[file_binding_any_x_int_val_cnst_maximumSamplingSide_px];
    double loc_vision_wrk_own_dbl_arr4096_stat_fraction_x[file_binding_any_x_int_val_cnst_maximumSamplingSide_px];
    int loc_vision_wrk_x_int_val_stat_end_x=0;
    for (;loc_vision_wrk_x_int_val_stat_end_x<int_vision_wrk_x_int_val_dim_decoderWidth_px;loc_vision_wrk_x_int_val_stat_end_x++) {
        double loc_vision_wrk_x_dbl_val_stat_sourceHorizontalCoordinate_px=prm_vision_wrk_x_uint_val_off_horizontalOrigin_px+loc_vision_wrk_x_int_val_stat_end_x*prm_vision_wrk_x_dbl_val_in_step_x;
        if (!(loc_vision_wrk_x_dbl_val_stat_sourceHorizontalCoordinate_px<int_vision_wrk_x_uint_val_dim_width_px-1)) break;
        loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[loc_vision_wrk_x_int_val_stat_end_x]=(unsigned)loc_vision_wrk_x_dbl_val_stat_sourceHorizontalCoordinate_px;
        loc_vision_wrk_own_dbl_arr4096_stat_fraction_x[loc_vision_wrk_x_int_val_stat_end_x]=loc_vision_wrk_x_dbl_val_stat_sourceHorizontalCoordinate_px-loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[loc_vision_wrk_x_int_val_stat_end_x];
    }
    for (int loc_vision_wrk_x_int_val_stat_verticalCoordinate_px=0;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px<int_vision_wrk_x_int_val_dim_decoderHeight_px;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px++) {
        uint8_t *loc_vision_wrk_bor_u8_ptr_idx_row_elem=prm_vision_wrk_bor_u8_ptr_out_destination_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*int_vision_wrk_x_int_val_dim_decoderWidth_px;
        double loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px=prm_vision_wrk_x_uint_val_off_verticalOrigin_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*prm_vision_wrk_x_dbl_val_in_step_x;
        if (!(loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px<int_vision_wrk_x_uint_val_dim_height_px-1)) {
            memset(loc_vision_wrk_bor_u8_ptr_idx_row_elem,255,(int_vision_wrk_x_int_val_dim_decoderHeight_px-loc_vision_wrk_x_int_val_stat_verticalCoordinate_px)*int_vision_wrk_x_int_val_dim_decoderWidth_px);
            return;
        }
        unsigned loc_vision_wrk_x_uint_val_idx_sourceRowIndex_elem=(unsigned)loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px;
        const uint8_t *loc_vision_wrk_bor_u8_ptrC_stat_source_px=int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+loc_vision_wrk_x_uint_val_idx_sourceRowIndex_elem*int_vision_wrk_x_uint_val_dim_width_px;
        loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px-=loc_vision_wrk_x_uint_val_idx_sourceRowIndex_elem;
        int loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px=0;
#ifdef __wasm_simd128__
        for (;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+2<=loc_vision_wrk_x_int_val_stat_end_x;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+=2) {
            v128_t loc_vision_wrk_x_v128T_val_stat_result_x=int_pixel_wrk_blend_pixel2_x_x_v128T_x(loc_vision_wrk_bor_u8_ptrC_stat_source_px+loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px],loc_vision_wrk_bor_u8_ptrC_stat_source_px+loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+1],int_vision_wrk_x_uint_val_dim_width_px,
                                 wasm_v128_load(loc_vision_wrk_own_dbl_arr4096_stat_fraction_x+loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px),wasm_f64x2_splat(loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px));
            loc_vision_wrk_bor_u8_ptr_idx_row_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]=wasm_u8x16_extract_lane(loc_vision_wrk_x_v128T_val_stat_result_x,0);
            loc_vision_wrk_bor_u8_ptr_idx_row_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+1]=wasm_u8x16_extract_lane(loc_vision_wrk_x_v128T_val_stat_result_x,8);
        }
#endif
        for (;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px<loc_vision_wrk_x_int_val_stat_end_x;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px++) {
            const uint8_t *loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px=loc_vision_wrk_bor_u8_ptrC_stat_source_px+loc_vision_wrk_own_uint_arr4096_idx_sourceColumn_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px];
            double loc_vision_wrk_x_dbl_val_stat_upperIntensity_x=loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[0]+loc_vision_wrk_own_dbl_arr4096_stat_fraction_x[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]*(loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[1]-loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[0]);
            double loc_vision_wrk_x_dbl_val_stat_lowerIntensity_x=loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[int_vision_wrk_x_uint_val_dim_width_px]+loc_vision_wrk_own_dbl_arr4096_stat_fraction_x[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]*(loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[int_vision_wrk_x_uint_val_dim_width_px+1]-loc_vision_wrk_bor_u8_ptrC_stat_samplePixel_px[int_vision_wrk_x_uint_val_dim_width_px]);
            loc_vision_wrk_bor_u8_ptr_idx_row_elem[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]=(uint8_t)(loc_vision_wrk_x_dbl_val_stat_upperIntensity_x+loc_vision_wrk_x_dbl_val_stat_sourceVerticalCoordinate_px*(loc_vision_wrk_x_dbl_val_stat_lowerIntensity_x-loc_vision_wrk_x_dbl_val_stat_upperIntensity_x)+0.5);
        }
        if (loc_vision_wrk_x_int_val_stat_end_x<int_vision_wrk_x_int_val_dim_decoderWidth_px) memset(loc_vision_wrk_bor_u8_ptr_idx_row_elem+loc_vision_wrk_x_int_val_stat_end_x,255,int_vision_wrk_x_int_val_dim_decoderWidth_px-loc_vision_wrk_x_int_val_stat_end_x);
    }
}
static void int_tray_wrk_record_marker_x_x_void_x(
    const struct quirc_grid *prm_tray_wrk_bor_recQuircGrid_ptrC_in_grid_x,
    file_vision_any_x_recPoint_val_als_point_x prm_tray_wrk_x_point_val_center_markerCenter_px, unsigned *prm_tray_wrk_bor_uint_ptr_io_seenCornerMask_bit,
    unsigned prm_tray_wrk_x_uint_val_off_horizontalOrigin_px, unsigned prm_tray_wrk_x_uint_val_off_verticalOrigin_px,
    double prm_tray_wrk_x_dbl_val_scale_samplingScale_x) {
    int loc_tray_wrk_x_int_val_idx_markerIndex_elem = int_vision_wrk_find_anchor_x_x_int_x(int_vision_wrk_own_char_arr8897_stat_code_byte);
    if (loc_tray_wrk_x_int_val_idx_markerIndex_elem == -1) {
        prm_tray_wrk_x_point_val_center_markerCenter_px=int_grid_wrk_get_symbolCenter_x_x_point_px(prm_tray_wrk_x_point_val_center_markerCenter_px);
        int_tray_wrk_match_device_x_x_void_x((file_vision_any_x_recDetection_val_als_detection_x){
            prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x*prm_tray_wrk_x_dbl_val_scale_samplingScale_x+prm_tray_wrk_x_uint_val_off_horizontalOrigin_px,
            prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x*prm_tray_wrk_x_dbl_val_scale_samplingScale_x+prm_tray_wrk_x_uint_val_off_verticalOrigin_px,
            int_vision_wrk_x_dbl_val_stat_labelRadius_px*prm_tray_wrk_x_dbl_val_scale_samplingScale_x});
        return;
    }
    unsigned loc_tray_wrk_x_uint_val_mask_corner_bit = ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_markerIndex_elem);
    const char *loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x =
        int_tray_wrk_get_doorSuffix_x_bor_charPtrC_byte(int_vision_wrk_own_char_arr8897_stat_code_byte);
    if (!loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x)
        loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x = "";
    int loc_tray_wrk_x_int_val_version_protocol_x = *loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x ? int_vision_wrk_own_char_arr8897_stat_code_byte[1] - '0' : 0;
    if (loc_tray_wrk_x_uint_val_mask_corner_bit && int_vision_wrk_x_uint_val_mask_cornerPresence_bit &&
        (int_tray_wrk_x_int_val_version_protocol_x != loc_tray_wrk_x_int_val_version_protocol_x ||
         strcmp(int_tray_wrk_own_char_arr8897_identity_door_byte, loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x))) {
        int_vision_wrk_x_int_val_err_fatalError_x = -2;
        int_vision_wrk_x_int_val_stat_issue_x = -4;
        return;
    }
    if (!int_vision_wrk_x_uint_val_mask_cornerPresence_bit) {
        int_tray_wrk_x_int_val_version_protocol_x = loc_tray_wrk_x_int_val_version_protocol_x;
        strcpy(int_tray_wrk_own_char_arr8897_identity_door_byte, loc_tray_wrk_bor_char_ptrC_identifier_tailIdentifier_x);
    }
    if (!loc_tray_wrk_x_uint_val_mask_corner_bit ||
        (*prm_tray_wrk_bor_uint_ptr_io_seenCornerMask_bit & loc_tray_wrk_x_uint_val_mask_corner_bit)) {
        int_vision_wrk_x_int_val_err_fatalError_x = -2;
        int_vision_wrk_x_int_val_stat_issue_x = loc_tray_wrk_x_int_val_idx_markerIndex_elem;
        return;
    }
    *prm_tray_wrk_bor_uint_ptr_io_seenCornerMask_bit |= loc_tray_wrk_x_uint_val_mask_corner_bit;
    prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x =
        prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x * prm_tray_wrk_x_dbl_val_scale_samplingScale_x +
        prm_tray_wrk_x_uint_val_off_horizontalOrigin_px;
    prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x =
        prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x * prm_tray_wrk_x_dbl_val_scale_samplingScale_x +
        prm_tray_wrk_x_uint_val_off_verticalOrigin_px;
    if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit & loc_tray_wrk_x_uint_val_mask_corner_bit) {
        double loc_tray_wrk_x_dbl_val_len_displacement_px=hypot(prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x - int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_markerIndex_elem].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                  prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x - int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_markerIndex_elem].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
        int_tray_wrk_own_dbl_arr4_len_displacement_px[loc_tray_wrk_x_int_val_idx_markerIndex_elem]=fmax(int_tray_wrk_own_dbl_arr4_len_displacement_px[loc_tray_wrk_x_int_val_idx_markerIndex_elem],loc_tray_wrk_x_dbl_val_len_displacement_px);
        if (loc_tray_wrk_x_dbl_val_len_displacement_px > fmax(int_vision_wrk_x_uint_val_dim_width_px, int_vision_wrk_x_uint_val_dim_height_px) * 0.01) {
            int_vision_wrk_x_int_val_err_fatalError_x = -2;
            int_vision_wrk_x_int_val_stat_issue_x = loc_tray_wrk_x_int_val_idx_markerIndex_elem;
        }
    } else {
        int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_markerIndex_elem] = prm_tray_wrk_x_point_val_center_markerCenter_px;
        if (*int_tray_wrk_own_char_arr8897_identity_door_byte || int_tray_wrk_x_int_val_cnt_faceSlot_elem || !strncmp(int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[0],"MOLD|12P_V1|",12))
            int_tray_wrk_find_landmark_x_x_void_x(
                loc_tray_wrk_x_int_val_idx_markerIndex_elem, prm_tray_wrk_bor_recQuircGrid_ptrC_in_grid_x,
                prm_tray_wrk_x_uint_val_off_horizontalOrigin_px, prm_tray_wrk_x_uint_val_off_verticalOrigin_px,
                prm_tray_wrk_x_dbl_val_scale_samplingScale_x);
        int_vision_wrk_own_detection_arr4_stat_observedMarkerList_x[loc_tray_wrk_x_int_val_idx_markerIndex_elem] =
            (file_vision_any_x_recDetection_val_als_detection_x){prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, prm_tray_wrk_x_point_val_center_markerCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,
                        int_vision_wrk_x_dbl_val_stat_labelRadius_px * prm_tray_wrk_x_dbl_val_scale_samplingScale_x};
        int_vision_wrk_x_uint_val_mask_cornerPresence_bit |= loc_tray_wrk_x_uint_val_mask_corner_bit;
    }
}
static void int_vision_wrk_scan_marker_x_x_void_x(uint8_t *prm_vision_wrk_bor_u8_ptr_io_buffer_px, enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_vision_wrk_x_enumFilter_val_in_attempt_x, unsigned prm_vision_wrk_x_uint_val_off_horizontalOrigin_px, unsigned prm_vision_wrk_x_uint_val_off_verticalOrigin_px, double prm_vision_wrk_x_dbl_val_in_samplingScale_x) {
    if (prm_vision_wrk_x_enumFilter_val_in_attempt_x == file_pixel_any_x_int_val_cnst_original_x)
        quirc_end(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);
    else {
        int_vision_wrk_filter_localNeighborhood_x_x_void_x(prm_vision_wrk_bor_u8_ptr_io_buffer_px, prm_vision_wrk_x_enumFilter_val_in_attempt_x == file_pixel_any_x_int_val_cnst_unbiased_x ? 20 : prm_vision_wrk_x_enumFilter_val_in_attempt_x == file_pixel_any_x_int_val_cnst_local_x ? 12 : 8, prm_vision_wrk_x_enumFilter_val_in_attempt_x);
        quirc_end_binary(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);
    }
    unsigned loc_vision_wrk_x_uint_val_mask_seenCorner_bit = 0;
    uint8_t loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x[QUIRC_MAX_CAPSTONES] = {0};
    for (int loc_vision_wrk_x_int_val_idx_symbolIndex_elem = 0; loc_vision_wrk_x_int_val_idx_symbolIndex_elem < quirc_count(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x); loc_vision_wrk_x_int_val_idx_symbolIndex_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_markerCenter_px;
        if (!int_vision_wrk_decode_symbol_x_x_int_x(loc_vision_wrk_x_int_val_idx_symbolIndex_elem, &loc_vision_wrk_x_point_val_stat_markerCenter_px, prm_vision_wrk_x_enumFilter_val_in_attempt_x == file_pixel_any_x_int_val_cnst_original_x ? prm_vision_wrk_bor_u8_ptr_io_buffer_px : int_vision_wrk_own_u8_ptr_stat_work_px))
            continue;
        for (int loc_tray_wrk_x_int_val_idx_finder_elem = 0; loc_tray_wrk_x_int_val_idx_finder_elem < 3;
             loc_tray_wrk_x_int_val_idx_finder_elem++)
            loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x[int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids[loc_vision_wrk_x_int_val_idx_symbolIndex_elem].caps[loc_tray_wrk_x_int_val_idx_finder_elem]] = 1;
        int_tray_wrk_record_marker_x_x_void_x(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids[loc_vision_wrk_x_int_val_idx_symbolIndex_elem], loc_vision_wrk_x_point_val_stat_markerCenter_px, &loc_vision_wrk_x_uint_val_mask_seenCorner_bit, prm_vision_wrk_x_uint_val_off_horizontalOrigin_px, prm_vision_wrk_x_uint_val_off_verticalOrigin_px, prm_vision_wrk_x_dbl_val_in_samplingScale_x);
        if (int_vision_wrk_x_int_val_err_fatalError_x)
            return;
    }
    /* Retry unused, actually detected finders only in a local crop.
       A fitted QR must decode and pass the same identity checks. */
    if (int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span || prm_vision_wrk_x_enumFilter_val_in_attempt_x != file_pixel_any_x_int_val_cnst_local_x)
        return;
    file_recovery_any_x_recFinder_val_als_finder_x loc_tray_wrk_own_finder_arr96_geometry_rimList_x[QUIRC_MAX_CAPSTONES];
    for (int loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem = 0; loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem < int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;
         loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem++)
        if (!loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem])
            loc_tray_wrk_own_finder_arr96_geometry_rimList_x[loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem] =
                int_recovery_wrk_measure_finder_x_x_finder_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->capstones[loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem]);
    for (int loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem = 0; loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem < int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;
         loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem++) {
        for (int loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem = 0;
             loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem < int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones &&
             !loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem];
             loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem++) {
            if (loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem == loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem ||
                loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem])
                continue;
            struct quirc_code loc_tray_wrk_x_recQuircCode_val_quickResponseCode_symbol_x;
            struct quirc_data loc_tray_wrk_x_recQuircData_val_quickResponseCode_detailList_x;
            struct quirc_grid loc_tray_wrk_x_recQuircGrid_val_grid_candidate_x;
            file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_center_location_px;
            if (int_recovery_wrk_match_finderPattern_x_x_int_x(loc_tray_wrk_own_finder_arr96_geometry_rimList_x, loc_tray_wrk_own_u8_arr96_flag_isFinderUsed_x, NULL,
                              loc_tray_wrk_x_int_val_idx_firstFinderIndex_elem, loc_tray_wrk_x_int_val_idx_secondFinderIndex_elem,
                              &loc_tray_wrk_x_recQuircCode_val_quickResponseCode_symbol_x, &loc_tray_wrk_x_recQuircData_val_quickResponseCode_detailList_x,
                              &loc_tray_wrk_x_recQuircGrid_val_grid_candidate_x) &&
                int_vision_wrk_read_code_x_x_int_x(&loc_tray_wrk_x_recQuircCode_val_quickResponseCode_symbol_x, &loc_tray_wrk_x_recQuircData_val_quickResponseCode_detailList_x,
                          &loc_tray_wrk_x_point_val_center_location_px)) {
                int_tray_wrk_record_marker_x_x_void_x(&loc_tray_wrk_x_recQuircGrid_val_grid_candidate_x,
                                                               loc_tray_wrk_x_point_val_center_location_px, &loc_vision_wrk_x_uint_val_mask_seenCorner_bit, prm_vision_wrk_x_uint_val_off_horizontalOrigin_px, prm_vision_wrk_x_uint_val_off_verticalOrigin_px,
                                                               prm_vision_wrk_x_dbl_val_in_samplingScale_x);
                if (int_vision_wrk_x_int_val_err_fatalError_x)
                    return;
            }
        }
    }
}
static void int_vision_wrk_find_marker_x_x_void_x(enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_vision_wrk_x_enumFilter_val_in_attempt_x, int prm_vision_wrk_x_int_val_dim_maximumSide_px, int prm_vision_wrk_x_int_val_in_split_x) {
    unsigned loc_vision_wrk_x_uint_val_dim_width_px=int_vision_wrk_x_uint_val_dim_width_px,loc_vision_wrk_x_uint_val_dim_height_px=int_vision_wrk_x_uint_val_dim_height_px,loc_vision_wrk_x_uint_val_stat_horizontalOrigin_px=0,loc_vision_wrk_x_uint_val_stat_verticalOrigin_px=0;
    if (prm_vision_wrk_x_int_val_in_split_x>=0) {
        loc_vision_wrk_x_uint_val_dim_width_px=int_vision_wrk_x_uint_val_dim_width_px-int_vision_wrk_x_uint_val_dim_width_px*0.40; loc_vision_wrk_x_uint_val_dim_height_px=int_vision_wrk_x_uint_val_dim_height_px-int_vision_wrk_x_uint_val_dim_height_px*0.40;
        if (prm_vision_wrk_x_int_val_in_split_x&1) loc_vision_wrk_x_uint_val_stat_horizontalOrigin_px=int_vision_wrk_x_uint_val_dim_width_px-loc_vision_wrk_x_uint_val_dim_width_px;
        if (prm_vision_wrk_x_int_val_in_split_x&2) loc_vision_wrk_x_uint_val_stat_verticalOrigin_px=int_vision_wrk_x_uint_val_dim_height_px-loc_vision_wrk_x_uint_val_dim_height_px;
    }
    double loc_vision_wrk_x_dbl_val_stat_scale_x=fmax(1,fmax(loc_vision_wrk_x_uint_val_dim_width_px,loc_vision_wrk_x_uint_val_dim_height_px)/prm_vision_wrk_x_int_val_dim_maximumSide_px);
    int loc_vision_wrk_x_int_val_dim_destinationWidth_px=loc_vision_wrk_x_uint_val_dim_width_px/loc_vision_wrk_x_dbl_val_stat_scale_x, loc_vision_wrk_x_int_val_dim_destinationHeight_px=loc_vision_wrk_x_uint_val_dim_height_px/loc_vision_wrk_x_dbl_val_stat_scale_x;
    uint8_t *loc_vision_wrk_bor_u8_ptr_stat_buffer_px=int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(loc_vision_wrk_x_int_val_dim_destinationWidth_px,loc_vision_wrk_x_int_val_dim_destinationHeight_px,prm_vision_wrk_x_enumFilter_val_in_attempt_x);
    if (!loc_vision_wrk_bor_u8_ptr_stat_buffer_px) {int_vision_wrk_x_int_val_err_fatalError_x=-3;return;}
    /* The second threshold reuses the immediately preceding source.
       prepare() begins a fresh detection at the same dimensions. */
    if (prm_vision_wrk_x_enumFilter_val_in_attempt_x!=file_pixel_any_x_int_val_cnst_unbiased_x && prm_vision_wrk_x_enumFilter_val_in_attempt_x!=file_pixel_any_x_int_val_cnst_lowContrast_x) {
        int_vision_wrk_extract_region_x_x_void_x(prm_vision_wrk_x_enumFilter_val_in_attempt_x==file_pixel_any_x_int_val_cnst_local_x?int_vision_wrk_own_u8_ptr_stat_work_px:loc_vision_wrk_bor_u8_ptr_stat_buffer_px,loc_vision_wrk_x_uint_val_stat_horizontalOrigin_px,loc_vision_wrk_x_uint_val_stat_verticalOrigin_px,loc_vision_wrk_x_dbl_val_stat_scale_x);
        if (prm_vision_wrk_x_enumFilter_val_in_attempt_x==file_pixel_any_x_int_val_cnst_filtered_x) int_vision_wrk_denoise_image_x_x_void_x(loc_vision_wrk_bor_u8_ptr_stat_buffer_px);
    }
    int_vision_wrk_scan_marker_x_x_void_x(loc_vision_wrk_bor_u8_ptr_stat_buffer_px,prm_vision_wrk_x_enumFilter_val_in_attempt_x,loc_vision_wrk_x_uint_val_stat_horizontalOrigin_px,loc_vision_wrk_x_uint_val_stat_verticalOrigin_px,loc_vision_wrk_x_dbl_val_stat_scale_x);
}
static inline file_vision_any_x_recPoint_val_als_point_x int_vision_wrk_subtract_point_x_x_point_x(file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_x_point_val_in_minuend_x, file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_x_point_val_in_subtrahend_x) { return (file_vision_any_x_recPoint_val_als_point_x){prm_vision_wrk_x_point_val_in_minuend_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-prm_vision_wrk_x_point_val_in_subtrahend_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,prm_vision_wrk_x_point_val_in_minuend_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-prm_vision_wrk_x_point_val_in_subtrahend_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x}; }
static inline double int_vision_wrk_calculate_crossProduct_x_x_dbl_x(file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_x_point_val_in_firstVector_x, file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_x_point_val_in_secondVector_x) { return prm_vision_wrk_x_point_val_in_firstVector_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x*prm_vision_wrk_x_point_val_in_secondVector_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-prm_vision_wrk_x_point_val_in_firstVector_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x*prm_vision_wrk_x_point_val_in_secondVector_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x; }

/* Project the unit square onto the ordered fiducial quadrilateral. */
static int int_vision_wrk_calculate_squareTransform_x_x_int_x(const file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_bor_point_ptrC_in_vertexList_x[4], file_vision_any_x_dbl_arr3Arr3_als_matrix_x prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x) {
    for (int loc_vision_wrk_x_int_val_idx_vertexIndex_elem=0;loc_vision_wrk_x_int_val_idx_vertexIndex_elem<4;loc_vision_wrk_x_int_val_idx_vertexIndex_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_nextVertex_x=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[(loc_vision_wrk_x_int_val_idx_vertexIndex_elem+1)%4];
        if (!(int_vision_wrk_calculate_crossProduct_x_x_dbl_x(int_vision_wrk_subtract_point_x_x_point_x(loc_vision_wrk_x_point_val_stat_nextVertex_x,prm_vision_wrk_bor_point_ptrC_in_vertexList_x[loc_vision_wrk_x_int_val_idx_vertexIndex_elem]),int_vision_wrk_subtract_point_x_x_point_x(prm_vision_wrk_bor_point_ptrC_in_vertexList_x[(loc_vision_wrk_x_int_val_idx_vertexIndex_elem+2)%4],loc_vision_wrk_x_point_val_stat_nextVertex_x))>0)) return 0;
    }
    file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_firstEdge_x=int_vision_wrk_subtract_point_x_x_point_x(prm_vision_wrk_bor_point_ptrC_in_vertexList_x[1],prm_vision_wrk_bor_point_ptrC_in_vertexList_x[2]), loc_vision_wrk_x_point_val_stat_secondEdge_x=int_vision_wrk_subtract_point_x_x_point_x(prm_vision_wrk_bor_point_ptrC_in_vertexList_x[3],prm_vision_wrk_bor_point_ptrC_in_vertexList_x[2]);
    file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_edgeDifference_x=int_vision_wrk_subtract_point_x_x_point_x(int_vision_wrk_subtract_point_x_x_point_x(prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0],prm_vision_wrk_bor_point_ptrC_in_vertexList_x[1]),loc_vision_wrk_x_point_val_stat_secondEdge_x);
    double loc_vision_wrk_x_dbl_val_stat_determinant_x=int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_vision_wrk_x_point_val_stat_firstEdge_x,loc_vision_wrk_x_point_val_stat_secondEdge_x);
    double loc_vision_wrk_x_dbl_val_stat_horizontalPerspective_x=int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_vision_wrk_x_point_val_stat_edgeDifference_x,loc_vision_wrk_x_point_val_stat_secondEdge_x)/loc_vision_wrk_x_dbl_val_stat_determinant_x, loc_vision_wrk_x_dbl_val_stat_verticalPerspective_x=int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_vision_wrk_x_point_val_stat_firstEdge_x,loc_vision_wrk_x_point_val_stat_edgeDifference_x)/loc_vision_wrk_x_dbl_val_stat_determinant_x;
    prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[0][0]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[1].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x*(1+loc_vision_wrk_x_dbl_val_stat_horizontalPerspective_x)-prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[0][1]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[3].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x*(1+loc_vision_wrk_x_dbl_val_stat_verticalPerspective_x)-prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[0][2]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x;
    prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[1][0]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[1].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x*(1+loc_vision_wrk_x_dbl_val_stat_horizontalPerspective_x)-prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[1][1]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[3].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x*(1+loc_vision_wrk_x_dbl_val_stat_verticalPerspective_x)-prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[1][2]=prm_vision_wrk_bor_point_ptrC_in_vertexList_x[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
    prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[2][0]=loc_vision_wrk_x_dbl_val_stat_horizontalPerspective_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[2][1]=loc_vision_wrk_x_dbl_val_stat_verticalPerspective_x; prm_vision_wrk_bor_matrix_ptr_out_transformationMatrix_x[2][2]=1;
    return 1;
}
static int int_vision_wrk_calibrate_projection_x_x_int_x(void) {
    file_vision_any_x_dbl_arr3Arr3_als_matrix_x loc_vision_wrk_x_matrix_val_stat_metricTransform_x, loc_vision_wrk_x_matrix_val_stat_imageTransform_x;
    /* With three identities the affine completion seeds the local axes only.
       It is never added to count, detections or landmark correspondences. */
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_own_point_arr4_position_seed_px[4];
    memcpy(loc_tray_wrk_own_point_arr4_position_seed_px, int_vision_wrk_own_point_arr4_stat_corner_px, sizeof loc_tray_wrk_own_point_arr4_position_seed_px);
    if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit != 15) {
        int loc_tray_wrk_x_int_val_idx_missing_elem = __builtin_ctz(15u ^ int_vision_wrk_x_uint_val_mask_cornerPresence_bit);
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_rowDelta_px = int_vision_wrk_subtract_point_x_x_point_x(
            int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_missing_elem ^ 1], int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_missing_elem ^ 2]);
        loc_tray_wrk_own_point_arr4_position_seed_px[loc_tray_wrk_x_int_val_idx_missing_elem] = (file_vision_any_x_recPoint_val_als_point_x){
            int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_missing_elem ^ 3].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x + loc_tray_wrk_x_point_val_position_rowDelta_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_missing_elem ^ 3].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x + loc_tray_wrk_x_point_val_position_rowDelta_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x};
    }
    if (!int_vision_wrk_calculate_squareTransform_x_x_int_x(int_vision_wrk_own_point_arr4_stat_metricCorner_mm, loc_vision_wrk_x_matrix_val_stat_metricTransform_x) || !int_vision_wrk_calculate_squareTransform_x_x_int_x(loc_tray_wrk_own_point_arr4_position_seed_px, loc_vision_wrk_x_matrix_val_stat_imageTransform_x))
        return 0;
    /* B * adj(A). The common scale cancels at homogeneous division. */
    for (int loc_vision_wrk_x_int_val_idx_rowIndex_elem=0;loc_vision_wrk_x_int_val_idx_rowIndex_elem<3;loc_vision_wrk_x_int_val_idx_rowIndex_elem++) for (int loc_vision_wrk_x_int_val_idx_columnIndex_elem=0;loc_vision_wrk_x_int_val_idx_columnIndex_elem<3;loc_vision_wrk_x_int_val_idx_columnIndex_elem++) {
        int loc_vision_wrk_x_int_val_stat_firstMinorRow_x=(loc_vision_wrk_x_int_val_idx_columnIndex_elem+1)%3,loc_vision_wrk_x_int_val_stat_secondMinorRow_x=(loc_vision_wrk_x_int_val_idx_columnIndex_elem+2)%3;
        double loc_vision_wrk_x_dbl_val_stat_coefficient_x=0;
        for (int loc_vision_wrk_x_int_val_idx_productIndex_elem=0;loc_vision_wrk_x_int_val_idx_productIndex_elem<3;loc_vision_wrk_x_int_val_idx_productIndex_elem++){
            int loc_vision_wrk_x_int_val_stat_firstMinorColumn_x=(loc_vision_wrk_x_int_val_idx_productIndex_elem+1)%3,loc_vision_wrk_x_int_val_stat_secondMinorColumn_x=(loc_vision_wrk_x_int_val_idx_productIndex_elem+2)%3;
            loc_vision_wrk_x_dbl_val_stat_coefficient_x+=loc_vision_wrk_x_matrix_val_stat_imageTransform_x[loc_vision_wrk_x_int_val_idx_rowIndex_elem][loc_vision_wrk_x_int_val_idx_productIndex_elem]*(loc_vision_wrk_x_matrix_val_stat_metricTransform_x[loc_vision_wrk_x_int_val_stat_firstMinorRow_x][loc_vision_wrk_x_int_val_stat_firstMinorColumn_x]*loc_vision_wrk_x_matrix_val_stat_metricTransform_x[loc_vision_wrk_x_int_val_stat_secondMinorRow_x][loc_vision_wrk_x_int_val_stat_secondMinorColumn_x]-loc_vision_wrk_x_matrix_val_stat_metricTransform_x[loc_vision_wrk_x_int_val_stat_firstMinorRow_x][loc_vision_wrk_x_int_val_stat_secondMinorColumn_x]*loc_vision_wrk_x_matrix_val_stat_metricTransform_x[loc_vision_wrk_x_int_val_stat_secondMinorRow_x][loc_vision_wrk_x_int_val_stat_firstMinorColumn_x]);
        }
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[loc_vision_wrk_x_int_val_idx_rowIndex_elem][loc_vision_wrk_x_int_val_idx_columnIndex_elem]=loc_vision_wrk_x_dbl_val_stat_coefficient_x;
    }
    return 1;
}
static inline double int_vision_wrk_apply_affineTransform_x_x_dbl_x(const double *prm_vision_wrk_bor_dbl_ptrC_in_coefficient_x,double prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm){
    return prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm*prm_vision_wrk_bor_dbl_ptrC_in_coefficient_x[0]+prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm*prm_vision_wrk_bor_dbl_ptrC_in_coefficient_x[1]+prm_vision_wrk_bor_dbl_ptrC_in_coefficient_x[2];
}
static inline file_vision_any_x_recPoint_val_als_point_x int_vision_wrk_map_point_x_x_point_px(double prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm, double prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm) {
    double loc_vision_wrk_x_dbl_val_stat_depth_x=int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2],prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm);
    if(loc_vision_wrk_x_dbl_val_stat_depth_x==0) return (file_vision_any_x_recPoint_val_als_point_x){-1,-1};
    return (file_vision_any_x_recPoint_val_als_point_x){int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0],prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm)/loc_vision_wrk_x_dbl_val_stat_depth_x,int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1],prm_vision_wrk_x_dbl_val_in_horizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_verticalCoordinate_mm)/loc_vision_wrk_x_dbl_val_stat_depth_x};
}
#include "tray.h"
/* Preserve weak finder rims before bilinear magnification. Apply the
   symmetric four-neighbour Laplacian in sensor pixels, never in mm.
   The numerator ranges from -1018 to 2042 before clipping. */
static inline int int_regionOfInterest_wrk_measure_edge_x_x_int_x(const uint8_t *prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px) {
    int loc_regionOfInterest_wrk_x_int_val_luminance_response_x =
        (8*prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px[0]
         - prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px[-1] - prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px[1]
         - prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px[-(int)int_vision_wrk_x_uint_val_dim_width_px] - prm_regionOfInterest_wrk_bor_u8_ptrC_source_pixel_px[int_vision_wrk_x_uint_val_dim_width_px]+2)/4;
    return loc_regionOfInterest_wrk_x_int_val_luminance_response_x<0 ? 0 :
           loc_regionOfInterest_wrk_x_int_val_luminance_response_x>255 ? 255 : loc_regionOfInterest_wrk_x_int_val_luminance_response_x;
}

static inline uint8_t int_regionOfInterest_wrk_calculate_detailScore_x_x_u8_x(file_vision_any_x_recPoint_val_als_point_x prm_regionOfInterest_wrk_x_point_val_position_position_px) {
    double loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px=prm_regionOfInterest_wrk_x_point_val_position_position_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px;
    double loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px=prm_regionOfInterest_wrk_x_point_val_position_position_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px;
    if (!(loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px>=1 && loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px<int_vision_wrk_x_uint_val_dim_width_px-2. &&
          loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px>=1 && loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px<int_vision_wrk_x_uint_val_dim_height_px-2.))
        return int_vision_wrk_sample_pixel_x_x_u8_x(loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px,loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px);
    const uint8_t *loc_regionOfInterest_wrk_bor_u8_ptrC_source_position_px=int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+(unsigned)loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px
        +int_vision_wrk_x_uint_val_dim_width_px*(unsigned)loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px;
    loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px-=(unsigned)loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px;
    loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px-=(unsigned)loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px;
    double loc_regionOfInterest_wrk_own_dbl_arr2_luminance_row_x[2];
    for (unsigned loc_regionOfInterest_wrk_x_uint_val_idx_position_elem=0;loc_regionOfInterest_wrk_x_uint_val_idx_position_elem<2;loc_regionOfInterest_wrk_x_uint_val_idx_position_elem++) {
        const uint8_t *loc_regionOfInterest_wrk_bor_u8_ptrC_source_row_px=
            loc_regionOfInterest_wrk_bor_u8_ptrC_source_position_px+int_vision_wrk_x_uint_val_dim_width_px*loc_regionOfInterest_wrk_x_uint_val_idx_position_elem;
        int loc_regionOfInterest_wrk_x_int_val_luminance_response_x=int_regionOfInterest_wrk_measure_edge_x_x_int_x(loc_regionOfInterest_wrk_bor_u8_ptrC_source_row_px);
        int loc_regionOfInterest_wrk_x_int_val_luminance_second_x=int_regionOfInterest_wrk_measure_edge_x_x_int_x(loc_regionOfInterest_wrk_bor_u8_ptrC_source_row_px+1);
        loc_regionOfInterest_wrk_own_dbl_arr2_luminance_row_x[loc_regionOfInterest_wrk_x_uint_val_idx_position_elem]=loc_regionOfInterest_wrk_x_int_val_luminance_response_x+
            loc_regionOfInterest_wrk_x_dbl_val_position_horizontalCoordinate_px*(loc_regionOfInterest_wrk_x_int_val_luminance_second_x-loc_regionOfInterest_wrk_x_int_val_luminance_response_x);
    }
    return (uint8_t)(loc_regionOfInterest_wrk_own_dbl_arr2_luminance_row_x[0]+loc_regionOfInterest_wrk_x_dbl_val_position_verticalCoordinate_px*
        (loc_regionOfInterest_wrk_own_dbl_arr2_luminance_row_x[1]-loc_regionOfInterest_wrk_own_dbl_arr2_luminance_row_x[0])+.5);
}

/* Project each scanline directly into an 8-bit gray ROI. */
/* Bound numerator and denominator independently over the scanline.
   Their rounded affine evaluations are monotone. Positive denominators
   let us enclose every quotient without an epsilon or a linear fit.
   Include the full Laplacian halo as well as the bilinear neighbours. */
static inline int int_regionOfInterest_wrk_is_uniformSpan_x_x_int_x(double prm_regionOfInterest_wrk_x_dbl_val_in_left_mm,double prm_regionOfInterest_wrk_x_dbl_val_in_right_mm,double prm_regionOfInterest_wrk_x_dbl_val_in_vertical_mm,uint8_t *prm_regionOfInterest_wrk_bor_u8_ptr_out_luminance_x) {
    double loc_regionOfInterest_wrk_x_dbl_val_stat_first_x=int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2],prm_regionOfInterest_wrk_x_dbl_val_in_left_mm,prm_regionOfInterest_wrk_x_dbl_val_in_vertical_mm), loc_regionOfInterest_wrk_x_dbl_val_stat_last_x=int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2],prm_regionOfInterest_wrk_x_dbl_val_in_right_mm,prm_regionOfInterest_wrk_x_dbl_val_in_vertical_mm);
    if (!(loc_regionOfInterest_wrk_x_dbl_val_stat_first_x>0 && loc_regionOfInterest_wrk_x_dbl_val_stat_last_x>0)) return 0;
    double loc_regionOfInterest_wrk_x_dbl_val_stat_nearDepth_x=fmin(loc_regionOfInterest_wrk_x_dbl_val_stat_first_x,loc_regionOfInterest_wrk_x_dbl_val_stat_last_x), loc_regionOfInterest_wrk_x_dbl_val_stat_farDepth_x=fmax(loc_regionOfInterest_wrk_x_dbl_val_stat_first_x,loc_regionOfInterest_wrk_x_dbl_val_stat_last_x);
    int loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[2], loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[2];
    for (int loc_regionOfInterest_wrk_x_int_val_idx_axis_elem=0;loc_regionOfInterest_wrk_x_int_val_idx_axis_elem<2;loc_regionOfInterest_wrk_x_int_val_idx_axis_elem++) {
        double loc_regionOfInterest_wrk_x_dbl_val_stat_start_x=int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[loc_regionOfInterest_wrk_x_int_val_idx_axis_elem],prm_regionOfInterest_wrk_x_dbl_val_in_left_mm,prm_regionOfInterest_wrk_x_dbl_val_in_vertical_mm), loc_regionOfInterest_wrk_x_dbl_val_stat_finish_x=int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[loc_regionOfInterest_wrk_x_int_val_idx_axis_elem],prm_regionOfInterest_wrk_x_dbl_val_in_right_mm,prm_regionOfInterest_wrk_x_dbl_val_in_vertical_mm);
        if (!(loc_regionOfInterest_wrk_x_dbl_val_stat_start_x>=0 && loc_regionOfInterest_wrk_x_dbl_val_stat_finish_x>=0)) return 0;
        double loc_regionOfInterest_wrk_x_dbl_val_stat_origin_px=loc_regionOfInterest_wrk_x_int_val_idx_axis_elem?int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px:int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px;
        double loc_regionOfInterest_wrk_x_dbl_val_stat_minimum_px=fmin(loc_regionOfInterest_wrk_x_dbl_val_stat_start_x,loc_regionOfInterest_wrk_x_dbl_val_stat_finish_x)/loc_regionOfInterest_wrk_x_dbl_val_stat_farDepth_x-loc_regionOfInterest_wrk_x_dbl_val_stat_origin_px, loc_regionOfInterest_wrk_x_dbl_val_stat_maximum_px=fmax(loc_regionOfInterest_wrk_x_dbl_val_stat_start_x,loc_regionOfInterest_wrk_x_dbl_val_stat_finish_x)/loc_regionOfInterest_wrk_x_dbl_val_stat_nearDepth_x-loc_regionOfInterest_wrk_x_dbl_val_stat_origin_px;
        if (!(loc_regionOfInterest_wrk_x_dbl_val_stat_minimum_px>=1 && loc_regionOfInterest_wrk_x_dbl_val_stat_maximum_px<(loc_regionOfInterest_wrk_x_int_val_idx_axis_elem?int_vision_wrk_x_uint_val_dim_height_px:int_vision_wrk_x_uint_val_dim_width_px)-2.)) return 0;
        loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[loc_regionOfInterest_wrk_x_int_val_idx_axis_elem]=(int)loc_regionOfInterest_wrk_x_dbl_val_stat_minimum_px-1;
        loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[loc_regionOfInterest_wrk_x_int_val_idx_axis_elem]=(int)loc_regionOfInterest_wrk_x_dbl_val_stat_maximum_px+2;
    }
    /* Fall back to direct sampling if the projected footprint costs
       more to inspect than the 32 bilinear neighbourhoods. */
    if ((loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[0]-loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[0]+1)*(loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[1]-loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[1]+1)>32*4) return 0;
    uint8_t loc_regionOfInterest_wrk_x_u8_val_stat_value_x=int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[1]*int_vision_wrk_x_uint_val_dim_width_px+loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[0]];
    uint64_t loc_regionOfInterest_wrk_x_u64_val_stat_pattern_x=loc_regionOfInterest_wrk_x_u8_val_stat_value_x*UINT64_C(0x0101010101010101);
    for (int loc_regionOfInterest_wrk_x_int_val_idx_row_elem=loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[1];loc_regionOfInterest_wrk_x_int_val_idx_row_elem<=loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[1];loc_regionOfInterest_wrk_x_int_val_idx_row_elem++) {
        int loc_regionOfInterest_wrk_x_int_val_idx_column_elem=loc_regionOfInterest_wrk_own_int_arr2_stat_lower_px[0];
        for (;loc_regionOfInterest_wrk_x_int_val_idx_column_elem+7<=loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[0];loc_regionOfInterest_wrk_x_int_val_idx_column_elem+=8) {
            uint64_t loc_regionOfInterest_wrk_x_u64_val_stat_word_x;
            memcpy(&loc_regionOfInterest_wrk_x_u64_val_stat_word_x,int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+loc_regionOfInterest_wrk_x_int_val_idx_row_elem*int_vision_wrk_x_uint_val_dim_width_px+loc_regionOfInterest_wrk_x_int_val_idx_column_elem,8);
            if (loc_regionOfInterest_wrk_x_u64_val_stat_word_x!=loc_regionOfInterest_wrk_x_u64_val_stat_pattern_x) return 0;
        }
        for (;loc_regionOfInterest_wrk_x_int_val_idx_column_elem<=loc_regionOfInterest_wrk_own_int_arr2_stat_upper_px[0];loc_regionOfInterest_wrk_x_int_val_idx_column_elem++) if (int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_regionOfInterest_wrk_x_int_val_idx_row_elem*int_vision_wrk_x_uint_val_dim_width_px+loc_regionOfInterest_wrk_x_int_val_idx_column_elem]!=loc_regionOfInterest_wrk_x_u8_val_stat_value_x) return 0;
    }
    *prm_regionOfInterest_wrk_bor_u8_ptr_out_luminance_x=loc_regionOfInterest_wrk_x_u8_val_stat_value_x;
    return 1;
}
static inline void int_regionOfInterest_wrk_rectify_image_x_x_void_x(uint8_t *prm_vision_wrk_bor_u8_ptr_out_destination_px,double prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,double prm_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,int prm_regionOfInterest_wrk_x_int_val_mode_detail_x) {
    double loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm[file_binding_any_x_int_val_cnst_maximumSamplingSide_px];
    for (int loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px=0;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px<int_vision_wrk_x_int_val_dim_decoderWidth_px;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px++) loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]=prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm+(loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px-int_vision_wrk_x_int_val_dim_decoderWidth_px*0.5)/prm_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm;
    for (int loc_vision_wrk_x_int_val_stat_verticalCoordinate_px=0;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px<int_vision_wrk_x_int_val_dim_decoderHeight_px;loc_vision_wrk_x_int_val_stat_verticalCoordinate_px++) {
        double loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm=prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm+(loc_vision_wrk_x_int_val_stat_verticalCoordinate_px-int_vision_wrk_x_int_val_dim_decoderHeight_px*0.5)/prm_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm;
        int loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px=0;
        int loc_regionOfInterest_wrk_x_int_val_len_stride_px=32;
        while (loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px<int_vision_wrk_x_int_val_dim_decoderWidth_px) {
            int loc_regionOfInterest_wrk_x_int_val_idx_end_px=loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+32<int_vision_wrk_x_int_val_dim_decoderWidth_px?loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+32:int_vision_wrk_x_int_val_dim_decoderWidth_px;
            uint8_t loc_regionOfInterest_wrk_x_u8_val_stat_value_x;
            if (int_regionOfInterest_wrk_is_uniformSpan_x_x_int_x(loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px],loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm[loc_regionOfInterest_wrk_x_int_val_idx_end_px-1],loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm,&loc_regionOfInterest_wrk_x_u8_val_stat_value_x)) {
                memset(prm_vision_wrk_bor_u8_ptr_out_destination_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*int_vision_wrk_x_int_val_dim_decoderWidth_px+loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px,loc_regionOfInterest_wrk_x_u8_val_stat_value_x,loc_regionOfInterest_wrk_x_int_val_idx_end_px-loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px);
                loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px=loc_regionOfInterest_wrk_x_int_val_idx_end_px;
                loc_regionOfInterest_wrk_x_int_val_len_stride_px=32;
                continue;
            }
            /* On textured rows, probe progressively less often. */
            loc_regionOfInterest_wrk_x_int_val_idx_end_px=loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+loc_regionOfInterest_wrk_x_int_val_len_stride_px<int_vision_wrk_x_int_val_dim_decoderWidth_px?loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+loc_regionOfInterest_wrk_x_int_val_len_stride_px:int_vision_wrk_x_int_val_dim_decoderWidth_px;
            loc_regionOfInterest_wrk_x_int_val_len_stride_px*=2;
#ifdef __wasm_simd128__
            if (!prm_regionOfInterest_wrk_x_int_val_mode_detail_x) for (;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+2<=loc_regionOfInterest_wrk_x_int_val_idx_end_px;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px+=2) {
                v128_t loc_vision_wrk_x_v128T_val_idx_column_elem=wasm_v128_load(loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm+loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px);
                v128_t loc_vision_wrk_x_v128T_val_stat_depth_x=int_pixel_wrk_apply_affineTransform2_x_x_v128T_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2],loc_vision_wrk_x_v128T_val_idx_column_elem,loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm);
                /* Map either signed zero to NaN. Ordered comparisons in
                   sample2 reject the singular lane before either gather. */
                loc_vision_wrk_x_v128T_val_stat_depth_x=wasm_v128_or(loc_vision_wrk_x_v128T_val_stat_depth_x,wasm_f64x2_eq(loc_vision_wrk_x_v128T_val_stat_depth_x,wasm_f64x2_splat(0)));
                v128_t loc_vision_wrk_x_v128T_val_stat_sourceHorizontalCoordinate_px=wasm_f64x2_div(int_pixel_wrk_apply_affineTransform2_x_x_v128T_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0],loc_vision_wrk_x_v128T_val_idx_column_elem,loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm),loc_vision_wrk_x_v128T_val_stat_depth_x);
                v128_t loc_vision_wrk_x_v128T_val_stat_sourceVerticalCoordinate_px=wasm_f64x2_div(int_pixel_wrk_apply_affineTransform2_x_x_v128T_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1],loc_vision_wrk_x_v128T_val_idx_column_elem,loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm),loc_vision_wrk_x_v128T_val_stat_depth_x);
                /* Translate after division. Subtracting an integer within a
                   valid sample coordinate preserves its binary64 fraction. */
                int_pixel_wrk_sample_pixel2_x_x_void_x(prm_vision_wrk_bor_u8_ptr_out_destination_px+loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*int_vision_wrk_x_int_val_dim_decoderWidth_px+loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px,int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,
                        wasm_f64x2_sub(loc_vision_wrk_x_v128T_val_stat_sourceHorizontalCoordinate_px,wasm_f64x2_splat(int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px)),
                        wasm_f64x2_sub(loc_vision_wrk_x_v128T_val_stat_sourceVerticalCoordinate_px,wasm_f64x2_splat(int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px)));
            }
#endif
            for (;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px<loc_regionOfInterest_wrk_x_int_val_idx_end_px;loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px++) {
                file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_imagePoint_px=int_vision_wrk_map_point_x_x_point_px(loc_vision_wrk_own_dbl_arr4096_stat_horizontalCoordinateList_mm[loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px],loc_vision_wrk_x_dbl_val_stat_verticalPosition_mm);
                prm_vision_wrk_bor_u8_ptr_out_destination_px[loc_vision_wrk_x_int_val_stat_verticalCoordinate_px*int_vision_wrk_x_int_val_dim_decoderWidth_px+loc_vision_wrk_x_int_val_stat_horizontalCoordinate_px]=prm_regionOfInterest_wrk_x_int_val_mode_detail_x ? int_regionOfInterest_wrk_calculate_detailScore_x_x_u8_x(loc_vision_wrk_x_point_val_stat_imagePoint_px) : int_vision_wrk_sample_pixel_x_x_u8_x(loc_vision_wrk_x_point_val_stat_imagePoint_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px,loc_vision_wrk_x_point_val_stat_imagePoint_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px);
            }
        }
    }
}
static void int_vision_wrk_rectify_image_x_x_void_x(uint8_t *prm_vision_wrk_bor_u8_ptr_out_destination_px,double prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,double prm_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm) {
    int_regionOfInterest_wrk_rectify_image_x_x_void_x(prm_vision_wrk_bor_u8_ptr_out_destination_px,prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,prm_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,0);
}
int focus(void) {
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || int_vision_wrk_x_uint_val_cnt_loadedRow_row!=int_vision_wrk_x_uint_val_dim_height_px) return 0;
    double loc_vision_wrk_x_dbl_val_stat_sum_x=0, loc_vision_wrk_x_dbl_val_stat_squareSum_x=0, loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem=0;
    for (unsigned loc_vision_wrk_x_uint_val_stat_verticalCoordinate_px=1;loc_vision_wrk_x_uint_val_stat_verticalCoordinate_px+1<int_vision_wrk_x_uint_val_dim_height_px;loc_vision_wrk_x_uint_val_stat_verticalCoordinate_px+=3) {
        unsigned loc_vision_wrk_x_uint_val_off_offset_elem=loc_vision_wrk_x_uint_val_stat_verticalCoordinate_px*int_vision_wrk_x_uint_val_dim_width_px;
        for (unsigned loc_vision_wrk_x_uint_val_stat_horizontalCoordinate_px=1;loc_vision_wrk_x_uint_val_stat_horizontalCoordinate_px+1<int_vision_wrk_x_uint_val_dim_width_px;loc_vision_wrk_x_uint_val_stat_horizontalCoordinate_px+=3) {
            unsigned loc_vision_wrk_x_uint_val_idx_pixelIndex_elem=loc_vision_wrk_x_uint_val_off_offset_elem+loc_vision_wrk_x_uint_val_stat_horizontalCoordinate_px;
            int loc_vision_wrk_x_int_val_stat_response_x=4*int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_vision_wrk_x_uint_val_idx_pixelIndex_elem]-int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_vision_wrk_x_uint_val_idx_pixelIndex_elem-1]-int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_vision_wrk_x_uint_val_idx_pixelIndex_elem+1]-int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_vision_wrk_x_uint_val_idx_pixelIndex_elem-int_vision_wrk_x_uint_val_dim_width_px]-int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px[loc_vision_wrk_x_uint_val_idx_pixelIndex_elem+int_vision_wrk_x_uint_val_dim_width_px];
            loc_vision_wrk_x_dbl_val_stat_squareSum_x+=(double)loc_vision_wrk_x_int_val_stat_response_x*loc_vision_wrk_x_int_val_stat_response_x; loc_vision_wrk_x_dbl_val_stat_sum_x+=loc_vision_wrk_x_int_val_stat_response_x; loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem++;
        }
    }
    return loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem?(int)(loc_vision_wrk_x_dbl_val_stat_squareSum_x/loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem-(loc_vision_wrk_x_dbl_val_stat_sum_x/loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem)*(loc_vision_wrk_x_dbl_val_stat_sum_x/loc_vision_wrk_x_dbl_val_cnt_sampleCount_elem)):0;
}
/* The inverted view is independent. A second physical marker with the
   same name must still pass the usual duplicate and identity checks. */
static void int_candidate_wrk_scan_polarity_x_x_void_x(void) {
    double loc_candidate_wrk_x_dbl_val_stat_step_px=fmax(1.,fmax(int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px)/(int_vision_wrk_x_uint_val_mask_cornerPresence_bit==15?2160:file_binding_any_x_int_val_cnst_maximumSamplingSide_px));
    uint8_t *loc_candidate_wrk_bor_u8_ptr_io_image_px=int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px((int)(int_vision_wrk_x_uint_val_dim_width_px/loc_candidate_wrk_x_dbl_val_stat_step_px),(int)(int_vision_wrk_x_uint_val_dim_height_px/loc_candidate_wrk_x_dbl_val_stat_step_px),1);
    if (!loc_candidate_wrk_bor_u8_ptr_io_image_px) {int_vision_wrk_x_int_val_err_fatalError_x=-3;return;}
    int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,0,0,loc_candidate_wrk_x_dbl_val_stat_step_px);
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=40;
    if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit!=15) int_vision_wrk_scan_marker_x_x_void_x(loc_candidate_wrk_bor_u8_ptr_io_image_px,file_hybrid_any_x_int_val_cnst_hybrid_x,0,0,loc_candidate_wrk_x_dbl_val_stat_step_px);
    if (!int_vision_wrk_x_int_val_err_fatalError_x) {
        int_hybrid_wrk_invert_image_x_x_void_x();
        memcpy(quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),int_vision_wrk_own_u8_ptr_stat_work_px,int_vision_wrk_x_int_val_dim_decoderWidth_px*int_vision_wrk_x_int_val_dim_decoderHeight_px);
        int_vision_wrk_scan_marker_x_x_void_x(loc_candidate_wrk_bor_u8_ptr_io_image_px,file_pixel_any_x_int_val_cnst_original_x,0,0,loc_candidate_wrk_x_dbl_val_stat_step_px);
        if (!int_vision_wrk_x_int_val_err_fatalError_x && int_vision_wrk_x_uint_val_mask_cornerPresence_bit!=15) int_vision_wrk_scan_marker_x_x_void_x(quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,0,0,loc_candidate_wrk_x_dbl_val_stat_step_px);
    }
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=0;
}

#include "motion.h"
/* Four observed marks need no missing-corner search. Only estimate
   the projection here. The caller must still finish every locate pass. */
int external_tray_workerThread_x_int_function_result_previewProjection_x(void) {
    return int_vision_wrk_x_uint_val_mask_cornerPresence_bit==15 && !int_vision_wrk_x_int_val_err_fatalError_x && int_tray_wrk_calibrate_tray_x_x_int_x()==1;
}
/* Pass numbers start at zero. A zero result requests the next pass.
   Keep all overlapping tiles and rechecks even after finding four tags. */
int locate_step(unsigned prm_vision_wrk_x_uint_val_in_pass_x) {
    static const struct { int fld_vision_wrk_x_int_val_stat_side_x; enum tag_pixel_any_x_enumFilter_val_type_filter_x fld_vision_wrk_x_enumFilter_val_stat_kind_x; int fld_vision_wrk_x_int_val_stat_tile_x; } loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[]={
        {file_binding_any_x_int_val_cnst_maximumSamplingSide_px,file_pixel_any_x_int_val_cnst_original_x,0},{file_binding_any_x_int_val_cnst_maximumSamplingSide_px,file_pixel_any_x_int_val_cnst_original_x,1},
        {file_binding_any_x_int_val_cnst_maximumSamplingSide_px,file_pixel_any_x_int_val_cnst_original_x,2},{file_binding_any_x_int_val_cnst_maximumSamplingSide_px,file_pixel_any_x_int_val_cnst_original_x,3},
        {1750,file_pixel_any_x_int_val_cnst_original_x,-1},{2160,file_pixel_any_x_int_val_cnst_local_x,-1},{2160,file_pixel_any_x_int_val_cnst_unbiased_x,-1},
        {1920,file_pixel_any_x_int_val_cnst_original_x,-1},{960,file_pixel_any_x_int_val_cnst_original_x,-1},{1280,file_pixel_any_x_int_val_cnst_original_x,-1},
        {1536,file_pixel_any_x_int_val_cnst_local_x,-1},{1536,file_pixel_any_x_int_val_cnst_unbiased_x,-1},{2560,file_pixel_any_x_int_val_cnst_filtered_x,-1},{2560,file_pixel_any_x_int_val_cnst_lowContrast_x,-1},
        {1800,file_pixel_any_x_int_val_cnst_filtered_x,0},{1800,file_pixel_any_x_int_val_cnst_filtered_x,1},{1800,file_pixel_any_x_int_val_cnst_filtered_x,2},{1800,file_pixel_any_x_int_val_cnst_filtered_x,3}
    };
    if (!prm_vision_wrk_x_uint_val_in_pass_x) {
        int_candidate_wrk_clear_state_x_x_void_x();
        int_assist_wrk_clear_state_x_x_void_x();
        int_vision_wrk_x_uint_val_mask_cornerPresence_bit=int_vision_wrk_x_int_val_err_fatalError_x=int_vision_wrk_x_int_val_flag_isCalibrated_x=0;
        int_vision_wrk_x_int_val_stat_issue_x=-1;
        int_tray_wrk_x_int_val_version_protocol_x=0;
        *int_tray_wrk_own_char_arr8897_identity_door_byte=0;
    }
    unsigned loc_vision_wrk_x_uint_val_stat_first_x=int_vision_wrk_x_uint_val_dim_width_px>1750 || int_vision_wrk_x_uint_val_dim_height_px>1750 ? 0 : 4;
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || int_vision_wrk_x_uint_val_cnt_loadedRow_row!=int_vision_wrk_x_uint_val_dim_height_px || prm_vision_wrk_x_uint_val_in_pass_x>=sizeof loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem/sizeof *loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem-loc_vision_wrk_x_uint_val_stat_first_x) return -3;
    unsigned loc_vision_wrk_x_uint_val_idx_checkIndex_elem=loc_vision_wrk_x_uint_val_stat_first_x+prm_vision_wrk_x_uint_val_in_pass_x;
    /* Full-frame passes at native resolution with the same filter
       read identical pixels. Skip only exact repeats. */
    if (loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_int_val_stat_tile_x<0 && int_vision_wrk_x_uint_val_dim_width_px<=loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_int_val_stat_side_x && int_vision_wrk_x_uint_val_dim_height_px<=loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_int_val_stat_side_x)
        for (unsigned loc_vision_wrk_x_uint_val_idx_previousIndex_elem=loc_vision_wrk_x_uint_val_stat_first_x;loc_vision_wrk_x_uint_val_idx_previousIndex_elem<loc_vision_wrk_x_uint_val_idx_checkIndex_elem;loc_vision_wrk_x_uint_val_idx_previousIndex_elem++)
            if (loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_previousIndex_elem].fld_vision_wrk_x_int_val_stat_tile_x<0 && loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_enumFilter_val_stat_kind_x==loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_previousIndex_elem].fld_vision_wrk_x_enumFilter_val_stat_kind_x &&
                int_vision_wrk_x_uint_val_dim_width_px<=loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_previousIndex_elem].fld_vision_wrk_x_int_val_stat_side_x && int_vision_wrk_x_uint_val_dim_height_px<=loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_previousIndex_elem].fld_vision_wrk_x_int_val_stat_side_x) return 0;
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=40;
    int_vision_wrk_find_marker_x_x_void_x(loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_enumFilter_val_stat_kind_x,loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_int_val_stat_side_x,loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem[loc_vision_wrk_x_uint_val_idx_checkIndex_elem].fld_vision_wrk_x_int_val_stat_tile_x);
    if (!int_vision_wrk_x_int_val_err_fatalError_x && loc_vision_wrk_x_uint_val_idx_checkIndex_elem+1<sizeof loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem/sizeof *loc_vision_wrk_own_recSamplingPass_arr18C_cnt_checkList_elem) return 0;
    int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=0;
    if (int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    int_candidate_wrk_scan_polarity_x_x_void_x();
    if (int_motion_wrk_own_dbl_arr90_stat_projection_x[8]) int_motion_wrk_search_region_x_x_void_x();
    if (int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    if ((*int_tray_wrk_own_char_arr8897_identity_door_byte || int_tray_wrk_x_int_val_cnt_faceSlot_elem) && __builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)<3) {
        int_tray_wrk_search_neighbor_x_x_void_x();
        if(int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    }
    /* Subpixel finder edges on small frames can merge in a binary scan.
       Retry at twice the sampling density, mapping observations back
       to the original frame before the usual calibration checks. */
    if (__builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)<3 && int_vision_wrk_x_uint_val_dim_width_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px/2 && int_vision_wrk_x_uint_val_dim_height_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px/2) {
        uint8_t *loc_tray_wrk_bor_u8_ptr_io_enlarged_px=int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(int_vision_wrk_x_uint_val_dim_width_px*2,int_vision_wrk_x_uint_val_dim_height_px*2,1);
        if (!loc_tray_wrk_bor_u8_ptr_io_enlarged_px) return -3;
        int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,0,0,.5);
        int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=40;
        int_vision_wrk_scan_marker_x_x_void_x(loc_tray_wrk_bor_u8_ptr_io_enlarged_px,file_pixel_any_x_int_val_cnst_local_x,0,0,.5);
        int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span=0;
        if (int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    }
    if (__builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)<3) {
        int_candidate_wrk_detect_code_x_x_void_x(1);
        if (int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    }
    int loc_tray_wrk_x_int_val_stat_resultFit_x=int_tray_wrk_calibrate_tray_x_x_int_x();
    if(int_vision_wrk_x_int_val_err_fatalError_x) return int_vision_wrk_x_int_val_err_fatalError_x;
    if(loc_tray_wrk_x_int_val_stat_resultFit_x<0) return -1;
    int_vision_wrk_x_int_val_flag_isCalibrated_x=loc_tray_wrk_x_int_val_stat_resultFit_x;
    if(!int_vision_wrk_x_int_val_flag_isCalibrated_x)int_vision_wrk_x_int_val_stat_issue_x=-3;
    return int_vision_wrk_x_int_val_flag_isCalibrated_x?1:-2;
}
/* Raw identity is needed before allowing cross-frame continuation.
   Keep the existing cabinet accessors restricted to calibrated frames. */
const char *observed_cabinet(void) { return int_tray_wrk_own_char_arr8897_identity_door_byte; }
int observed_version(void) { return int_tray_wrk_x_int_val_version_protocol_x; }
int slot_resume(void) {
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || int_vision_wrk_x_int_val_err_fatalError_x || int_vision_wrk_x_int_val_stat_issue_x!=-1 || __builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)>=3) return 0;
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_own_point_arr4_res_corner_px[4];
    file_vision_any_x_dbl_arr3Arr3_als_matrix_x loc_tray_wrk_x_matrix_val_res_orientation_x;
    for(int loc_tray_wrk_x_int_val_idx_corner_elem=0;loc_tray_wrk_x_int_val_idx_corner_elem<4;loc_tray_wrk_x_int_val_idx_corner_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_in_position_mm=int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_corner_elem];
        loc_tray_wrk_own_point_arr4_res_corner_px[loc_tray_wrk_x_int_val_idx_corner_elem]=int_vision_wrk_map_point_x_x_point_px(
            loc_tray_wrk_x_point_val_in_position_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_tray_wrk_x_point_val_in_position_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    }
    int_vision_wrk_x_int_val_flag_isCalibrated_x=int_vision_wrk_calculate_squareTransform_x_x_int_x(loc_tray_wrk_own_point_arr4_res_corner_px,loc_tray_wrk_x_matrix_val_res_orientation_x);
    return int_vision_wrk_x_int_val_flag_isCalibrated_x;
}
int locate(void) {
    unsigned loc_vision_wrk_x_uint_val_stat_pass_x=0;
    int loc_vision_wrk_x_int_val_stat_returnCode_x;
    do { loc_vision_wrk_x_int_val_stat_returnCode_x=locate_step(loc_vision_wrk_x_uint_val_stat_pass_x++); } while (!loc_vision_wrk_x_int_val_stat_returnCode_x);
    return loc_vision_wrk_x_int_val_stat_returnCode_x;
}
static char int_vision_wrk_own_char_arr8897_stat_payload_byte[QUIRC_MAX_PAYLOAD+1];
static file_vision_any_x_recPoint_val_als_point_x int_vision_wrk_x_point_val_stat_priorCenter_x;
static double int_vision_wrk_x_dbl_val_stat_priorRadius_x;
static int int_vision_wrk_x_int_val_flag_isUnresolved_x;
static int int_regionOfInterest_wrk_x_int_val_flag_hasExtraFinder_x;

/* All successful observations must refer to a single label. Keep centres in
   common coordinates (mm for slots, source pixels for a close-up). */
#include "volume.h"
#include "candidate.h"
static void int_vision_wrk_record_observation_x_x_void_x(file_vision_any_x_recPoint_val_als_point_x prm_vision_wrk_x_point_val_in_position_px,int *prm_vision_wrk_bor_int_ptr_io_hasObservation_x,double prm_vision_wrk_x_dbl_val_in_scale_x,double prm_vision_wrk_x_dbl_val_in_halfWidth_x,double prm_vision_wrk_x_dbl_val_in_halfHeight_x,
                    double prm_regionOfInterest_wrk_x_dbl_val_off_phase_px, const file_vision_any_x_recPoint_val_als_point_x *prm_candidate_wrk_bor_point_ptrC_in_origin_x) {
    int loc_tray_wrk_x_int_val_idx_anchor_elem = int_vision_wrk_find_anchor_x_x_int_x(int_vision_wrk_own_char_arr8897_stat_code_byte);
    if (loc_tray_wrk_x_int_val_idx_anchor_elem != -1 &&
        !(int_tray_wrk_x_int_val_flag_isCloseUp_x && loc_tray_wrk_x_int_val_idx_anchor_elem >= 0 &&
          int_tray_wrk_get_doorSuffix_x_bor_charPtrC_byte(int_vision_wrk_own_char_arr8897_stat_code_byte)))
        return;
    prm_vision_wrk_x_point_val_in_position_px=int_grid_wrk_get_symbolCenter_x_x_point_px(prm_vision_wrk_x_point_val_in_position_px);
    file_vision_any_x_recDetection_val_als_detection_x loc_vision_wrk_x_detection_val_stat_observation_x={prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x*prm_vision_wrk_x_dbl_val_in_scale_x,prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x*prm_vision_wrk_x_dbl_val_in_scale_x,int_vision_wrk_x_dbl_val_stat_labelRadius_px*prm_vision_wrk_x_dbl_val_in_scale_x};
    if (prm_candidate_wrk_bor_point_ptrC_in_origin_x) {
        loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+=prm_candidate_wrk_bor_point_ptrC_in_origin_x->fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x;
        loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x+=prm_candidate_wrk_bor_point_ptrC_in_origin_x->fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
        if (int_tray_wrk_x_int_val_flag_isCloseUp_x) {
            prm_vision_wrk_x_point_val_in_position_px=(file_vision_any_x_recPoint_val_als_point_x){loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_uint_val_dim_width_px*.5,loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_uint_val_dim_height_px*.5};
        } else {
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_res_center_mm=int_candidate_wrk_unproject_point_x_x_point_mm((file_vision_any_x_recPoint_val_als_point_x){loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x});
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_res_edge_mm=int_candidate_wrk_unproject_point_x_x_point_mm((file_vision_any_x_recPoint_val_als_point_x){loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x,loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x});
            prm_vision_wrk_x_point_val_in_position_px=int_vision_wrk_subtract_point_x_x_point_x(loc_candidate_wrk_x_point_val_res_center_mm,int_volume_wrk_x_point_val_stat_origin_mm);
            loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x=hypot(loc_candidate_wrk_x_point_val_res_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_candidate_wrk_x_point_val_res_edge_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_candidate_wrk_x_point_val_res_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_candidate_wrk_x_point_val_res_edge_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
            if (!(loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x>0 && isfinite(loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x))) return;
        }
    } else {
        prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x=(prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+prm_regionOfInterest_wrk_x_dbl_val_off_phase_px-int_vision_wrk_x_int_val_dim_decoderWidth_px*0.5)*prm_vision_wrk_x_dbl_val_in_scale_x;
        prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x=(prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x+prm_regionOfInterest_wrk_x_dbl_val_off_phase_px-int_vision_wrk_x_int_val_dim_decoderHeight_px*0.5)*prm_vision_wrk_x_dbl_val_in_scale_x;
    }
    /* The additional border is decoding context, never assignable area. */
    if (!int_volume_wrk_is_uniquePoint_x_x_int_x(prm_vision_wrk_x_point_val_in_position_px,prm_vision_wrk_x_dbl_val_in_halfWidth_x,prm_vision_wrk_x_dbl_val_in_halfHeight_x)) return;
    double loc_vision_wrk_x_dbl_val_stat_distance_x=hypot(prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_point_val_stat_priorCenter_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,prm_vision_wrk_x_point_val_in_position_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_point_val_stat_priorCenter_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    if (ext_binding_call_is_distinctObservation_x_x_int_x(*int_vision_wrk_own_char_arr8897_stat_payload_byte,*prm_vision_wrk_bor_int_ptr_io_hasObservation_x,!strcmp(int_vision_wrk_own_char_arr8897_stat_payload_byte,int_vision_wrk_own_char_arr8897_stat_code_byte),
                             loc_vision_wrk_x_dbl_val_stat_distance_x<=fmin(int_vision_wrk_x_dbl_val_stat_priorRadius_x,loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x))) {
        int_vision_wrk_x_int_val_flag_isAmbiguous_x=1;
        int_vision_wrk_own_char_arr8897_stat_payload_byte[0]=0;
        return;
    }
    int_vision_wrk_x_point_val_stat_priorCenter_x=prm_vision_wrk_x_point_val_in_position_px;
    int_vision_wrk_x_dbl_val_stat_priorRadius_x=loc_vision_wrk_x_detection_val_stat_observation_x.fld_vision_wrk_x_dbl_val_dim_radius_x;
    int_vision_wrk_x_detection_val_stat_observed_x=loc_vision_wrk_x_detection_val_stat_observation_x;
    *prm_vision_wrk_bor_int_ptr_io_hasObservation_x=1;
    strcpy(int_vision_wrk_own_char_arr8897_stat_payload_byte,int_vision_wrk_own_char_arr8897_stat_code_byte);
}
static void int_vision_wrk_read_area_x_x_void_x(file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x *prm_vision_wrk_bor_rejectedGridList_ptr_io_failureList_x, uint8_t *prm_vision_wrk_bor_u8_ptr_io_buffer_px, enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_vision_wrk_x_enumFilter_val_in_kind_x, double prm_vision_wrk_x_dbl_val_in_scale_x, double prm_vision_wrk_x_dbl_val_in_halfWidth_x, double prm_vision_wrk_x_dbl_val_in_halfHeight_x,
                     double prm_regionOfInterest_wrk_x_dbl_val_off_phase_px, const file_vision_any_x_recPoint_val_als_point_x *prm_candidate_wrk_bor_point_ptrC_in_origin_x) {
    if (prm_vision_wrk_x_enumFilter_val_in_kind_x!=file_pixel_any_x_int_val_cnst_original_x) {
        int_vision_wrk_filter_localNeighborhood_x_x_void_x(prm_vision_wrk_bor_u8_ptr_io_buffer_px,20,prm_vision_wrk_x_enumFilter_val_in_kind_x);
        quirc_end_binary(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);
    } else {
        if (prm_vision_wrk_bor_u8_ptr_io_buffer_px!=int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image) memcpy(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,prm_vision_wrk_bor_u8_ptr_io_buffer_px,int_vision_wrk_x_int_val_dim_decoderWidth_px*int_vision_wrk_x_int_val_dim_decoderHeight_px);
        quirc_end(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);
    }
    uint8_t loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x[QUIRC_MAX_CAPSTONES]={0};
    int loc_vision_wrk_x_int_val_flag_hasObservation_x=0;
    for (int loc_vision_wrk_x_int_val_idx_position_elem=0;loc_vision_wrk_x_int_val_idx_position_elem<quirc_count(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x);loc_vision_wrk_x_int_val_idx_position_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_center_px;
        if (!int_vision_wrk_decode_symbol_x_x_int_x(loc_vision_wrk_x_int_val_idx_position_elem,&loc_vision_wrk_x_point_val_stat_center_px,prm_vision_wrk_x_enumFilter_val_in_kind_x==file_pixel_any_x_int_val_cnst_original_x?prm_vision_wrk_bor_u8_ptr_io_buffer_px:int_vision_wrk_own_u8_ptr_stat_work_px)) {int_vision_wrk_x_int_val_flag_isUnresolved_x=1;continue;}
        for (int loc_vision_wrk_x_int_val_idx_secondIndex_elem=0;loc_vision_wrk_x_int_val_idx_secondIndex_elem<3;loc_vision_wrk_x_int_val_idx_secondIndex_elem++) loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x[int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids[loc_vision_wrk_x_int_val_idx_position_elem].caps[loc_vision_wrk_x_int_val_idx_secondIndex_elem]]=1;
        int_vision_wrk_record_observation_x_x_void_x(loc_vision_wrk_x_point_val_stat_center_px,&loc_vision_wrk_x_int_val_flag_hasObservation_x,prm_vision_wrk_x_dbl_val_in_scale_x,prm_vision_wrk_x_dbl_val_in_halfWidth_x,prm_vision_wrk_x_dbl_val_in_halfHeight_x,prm_regionOfInterest_wrk_x_dbl_val_off_phase_px,prm_candidate_wrk_bor_point_ptrC_in_origin_x);
        if (int_vision_wrk_x_int_val_flag_isAmbiguous_x) return;
    }
    /* A single QR has three finder patterns. Extra candidates warrant
       an independent detail check even if a first code was readable. */
    if (int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones>3) int_regionOfInterest_wrk_x_int_val_flag_hasExtraFinder_x=1;
    /* A recovered symbol participates in the same per-pass conflict
       checks. Never reuse the finders of a decoded symbol. */
    file_recovery_any_x_recFinder_val_als_finder_x loc_vision_wrk_own_finder_arr96_stat_finderList_x[QUIRC_MAX_CAPSTONES];
    for (int loc_vision_wrk_x_int_val_idx_position_elem=0;loc_vision_wrk_x_int_val_idx_position_elem<int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;loc_vision_wrk_x_int_val_idx_position_elem++)
        if (!loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_vision_wrk_x_int_val_idx_position_elem]) loc_vision_wrk_own_finder_arr96_stat_finderList_x[loc_vision_wrk_x_int_val_idx_position_elem]=int_recovery_wrk_measure_finder_x_x_finder_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->capstones[loc_vision_wrk_x_int_val_idx_position_elem]);
    if (!prm_candidate_wrk_bor_point_ptrC_in_origin_x && !*int_vision_wrk_own_char_arr8897_stat_payload_byte && int_candidate_wrk_x_int_val_cnt_support_elem<3)
        int_candidate_wrk_collect_candidate_x_x_void_x(loc_vision_wrk_own_finder_arr96_stat_finderList_x,loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x,prm_vision_wrk_x_dbl_val_in_scale_x,prm_regionOfInterest_wrk_x_dbl_val_off_phase_px,prm_vision_wrk_x_dbl_val_in_halfWidth_x,prm_vision_wrk_x_dbl_val_in_halfHeight_x);
    for (int loc_vision_wrk_x_int_val_idx_position_elem=0;loc_vision_wrk_x_int_val_idx_position_elem<int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;loc_vision_wrk_x_int_val_idx_position_elem++) {
        for (int loc_vision_wrk_x_int_val_idx_secondIndex_elem=0;loc_vision_wrk_x_int_val_idx_secondIndex_elem<int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones && !loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_vision_wrk_x_int_val_idx_position_elem];loc_vision_wrk_x_int_val_idx_secondIndex_elem++) {
            if (loc_vision_wrk_x_int_val_idx_position_elem==loc_vision_wrk_x_int_val_idx_secondIndex_elem || loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x[loc_vision_wrk_x_int_val_idx_secondIndex_elem]) continue;
            struct quirc_code loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x;
            struct quirc_data loc_vision_wrk_x_recQuircData_val_stat_decodedData_x;
            file_vision_any_x_recPoint_val_als_point_x loc_vision_wrk_x_point_val_stat_center_px;
            if (int_recovery_wrk_match_finderPattern_x_x_int_x(loc_vision_wrk_own_finder_arr96_stat_finderList_x,loc_vision_wrk_own_u8_arr96_flag_isFinderUsed_x,prm_vision_wrk_bor_rejectedGridList_ptr_io_failureList_x,loc_vision_wrk_x_int_val_idx_position_elem,loc_vision_wrk_x_int_val_idx_secondIndex_elem,&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x,&loc_vision_wrk_x_recQuircData_val_stat_decodedData_x,NULL) && int_vision_wrk_read_code_x_x_int_x(&loc_vision_wrk_x_recQuircCode_val_stat_encodedSymbol_x,&loc_vision_wrk_x_recQuircData_val_stat_decodedData_x,&loc_vision_wrk_x_point_val_stat_center_px)) {
                int_vision_wrk_record_observation_x_x_void_x(loc_vision_wrk_x_point_val_stat_center_px,&loc_vision_wrk_x_int_val_flag_hasObservation_x,prm_vision_wrk_x_dbl_val_in_scale_x,prm_vision_wrk_x_dbl_val_in_halfWidth_x,prm_vision_wrk_x_dbl_val_in_halfHeight_x,prm_regionOfInterest_wrk_x_dbl_val_off_phase_px,prm_candidate_wrk_bor_point_ptrC_in_origin_x);
                if (int_vision_wrk_x_int_val_flag_isAmbiguous_x) return;
            }
        }
    }
}
const unsigned *slot_band(double,double,double,double);
#include "enhance.h"
/* Measurements from all slot passes use the same reference plane. */
static void int_candidate_wrk_store_code_x_x_void_x(double prm_candidate_wrk_x_dbl_val_in_horizontal_mm,double prm_candidate_wrk_x_dbl_val_in_vertical_mm) {
    double loc_candidate_wrk_x_dbl_val_stat_horizontal_mm=prm_candidate_wrk_x_dbl_val_in_horizontal_mm+int_vision_wrk_x_point_val_stat_priorCenter_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_candidate_wrk_x_dbl_val_stat_vertical_mm=prm_candidate_wrk_x_dbl_val_in_vertical_mm+int_vision_wrk_x_point_val_stat_priorCenter_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
    file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_res_center_px=int_vision_wrk_map_point_x_x_point_px(loc_candidate_wrk_x_dbl_val_stat_horizontal_mm,loc_candidate_wrk_x_dbl_val_stat_vertical_mm), loc_candidate_wrk_x_point_val_stat_edge_px=int_vision_wrk_map_point_x_x_point_px(loc_candidate_wrk_x_dbl_val_stat_horizontal_mm+int_vision_wrk_x_dbl_val_stat_priorRadius_x,loc_candidate_wrk_x_dbl_val_stat_vertical_mm);
    int_vision_wrk_x_detection_val_stat_observed_x=(file_vision_any_x_recDetection_val_als_detection_x){loc_candidate_wrk_x_point_val_res_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_candidate_wrk_x_point_val_res_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,hypot(loc_candidate_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_candidate_wrk_x_point_val_res_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_candidate_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_candidate_wrk_x_point_val_res_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)};
}

#include "assist.h"
static void int_vision_wrk_start_area_x_x_void_x(void) {
    int_vision_wrk_own_char_arr8897_stat_payload_byte[0]=int_vision_wrk_x_int_val_flag_isAmbiguous_x=int_vision_wrk_x_int_val_flag_isUnresolved_x=0;
    int_regionOfInterest_wrk_x_int_val_flag_hasExtraFinder_x=0;
}
static const double int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[]={8.,16.,12.};
const char *read_slot(int prm_vision_wrk_x_int_val_idx_slot_elem,double prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,double prm_vision_wrk_x_dbl_val_in_regionWidth_mm,double prm_vision_wrk_x_dbl_val_in_regionHeight_mm) {
    int_assist_wrk_clear_state_x_x_void_x();
    int_candidate_wrk_clear_state_x_x_void_x();
    if (!int_vision_wrk_x_int_val_flag_isCalibrated_x ||
        (int_tray_wrk_x_int_val_cnt_faceSlot_elem ? prm_vision_wrk_x_int_val_idx_slot_elem<1 ||
             prm_vision_wrk_x_int_val_idx_slot_elem>int_tray_wrk_x_int_val_cnt_faceSlot_elem :
         (unsigned)prm_vision_wrk_x_int_val_idx_slot_elem>12)) return NULL;
    if (!(prm_vision_wrk_x_dbl_val_in_regionWidth_mm>0 && prm_vision_wrk_x_dbl_val_in_regionHeight_mm>0 && isfinite(prm_vision_wrk_x_dbl_val_in_regionWidth_mm) && isfinite(prm_vision_wrk_x_dbl_val_in_regionHeight_mm))) return NULL;
    double loc_vision_wrk_x_dbl_val_stat_halfWidth_mm=prm_vision_wrk_x_dbl_val_in_regionWidth_mm*0.5,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm=prm_vision_wrk_x_dbl_val_in_regionHeight_mm*0.5;
    int_volume_wrk_get_extent_x_x_void_x(prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,&prm_vision_wrk_x_dbl_val_in_regionWidth_mm,&prm_vision_wrk_x_dbl_val_in_regionHeight_mm);
    int_tray_wrk_x_int_val_flag_isCloseUp_x=0;
    int_vision_wrk_start_area_x_x_void_x();
    /* The enclosing image changes histogram thresholds and finder
       grouping. Recover missed labels on the original sampling window,
       retaining the same ray and conflict tests in both passes. */
    for (int loc_volume_wrk_x_int_val_idx_pass_elem=0;
         loc_volume_wrk_x_int_val_idx_pass_elem<2 && !int_vision_wrk_x_int_val_flag_isAmbiguous_x && !*int_vision_wrk_own_char_arr8897_stat_payload_byte;
         loc_volume_wrk_x_int_val_idx_pass_elem++) {
        if (loc_volume_wrk_x_int_val_idx_pass_elem) {
            if (prm_vision_wrk_x_dbl_val_in_regionWidth_mm==2.3*loc_vision_wrk_x_dbl_val_stat_halfWidth_mm && prm_vision_wrk_x_dbl_val_in_regionHeight_mm==2.3*loc_vision_wrk_x_dbl_val_stat_halfHeight_mm) break;
            prm_vision_wrk_x_dbl_val_in_regionWidth_mm=2.3*loc_vision_wrk_x_dbl_val_stat_halfWidth_mm;
            prm_vision_wrk_x_dbl_val_in_regionHeight_mm=2.3*loc_vision_wrk_x_dbl_val_stat_halfHeight_mm;
        }
        /* A dim second label can be visible only in the detail passes. Every
           active slot needs all scales until a conflict is established. */
        for (size_t loc_vision_wrk_x_size_val_idx_pitchIndex_elem=0;loc_vision_wrk_x_size_val_idx_pitchIndex_elem<sizeof int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm/sizeof *int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm && !int_vision_wrk_x_int_val_flag_isAmbiguous_x;loc_vision_wrk_x_size_val_idx_pitchIndex_elem++) {
            double loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm=fmin(int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[loc_vision_wrk_x_size_val_idx_pitchIndex_elem],file_binding_any_x_int_val_cnst_maximumSamplingSide_px/fmax(prm_vision_wrk_x_dbl_val_in_regionWidth_mm,prm_vision_wrk_x_dbl_val_in_regionHeight_mm));
            if (!(loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm>0)) return NULL;
            int loc_vision_wrk_x_int_val_dim_width_px=lround(prm_vision_wrk_x_dbl_val_in_regionWidth_mm*loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm), loc_vision_wrk_x_int_val_dim_height_px=lround(prm_vision_wrk_x_dbl_val_in_regionHeight_mm*loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm);
            uint8_t *loc_vision_wrk_bor_u8_ptr_stat_buffer_px=int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(loc_vision_wrk_x_int_val_dim_width_px,loc_vision_wrk_x_int_val_dim_height_px,1);
            if (!loc_vision_wrk_bor_u8_ptr_stat_buffer_px) return NULL;
            uint8_t *loc_vision_wrk_bor_u8_ptr_out_destination_px=int_vision_wrk_own_u8_ptr_stat_work_px;
            /* Always keep the raw observations. Recover weak edges in source
               pixels and retry unread grids midway between samples. The shift
               stays inside the original sampling band and is undone in observe. */
            for (int loc_regionOfInterest_wrk_x_int_val_mode_detail_x=0;
                 loc_regionOfInterest_wrk_x_int_val_mode_detail_x<3 && !int_vision_wrk_x_int_val_flag_isAmbiguous_x;
                 loc_regionOfInterest_wrk_x_int_val_mode_detail_x++) {
                if (loc_regionOfInterest_wrk_x_int_val_mode_detail_x && *int_vision_wrk_own_char_arr8897_stat_payload_byte &&
                    (loc_vision_wrk_x_size_val_idx_pitchIndex_elem!=2 || loc_regionOfInterest_wrk_x_int_val_mode_detail_x!=1 || !int_regionOfInterest_wrk_x_int_val_flag_hasExtraFinder_x))
                    break;
                double loc_regionOfInterest_wrk_x_dbl_val_off_phase_px=loc_regionOfInterest_wrk_x_int_val_mode_detail_x==2 ? .5 : 0;
                if (loc_regionOfInterest_wrk_x_int_val_mode_detail_x==1)
                    int_regionOfInterest_wrk_rectify_image_x_x_void_x(loc_vision_wrk_bor_u8_ptr_out_destination_px,prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,1);
                else
                    int_vision_wrk_rectify_image_x_x_void_x(loc_vision_wrk_bor_u8_ptr_out_destination_px,prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm+loc_regionOfInterest_wrk_x_dbl_val_off_phase_px/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,
                            prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm+loc_regionOfInterest_wrk_x_dbl_val_off_phase_px/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm);
                if (!loc_regionOfInterest_wrk_x_int_val_mode_detail_x || !*int_vision_wrk_own_char_arr8897_stat_payload_byte) {
                    if (loc_regionOfInterest_wrk_x_int_val_mode_detail_x) quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
                    int_vision_wrk_read_area_x_x_void_x(NULL, loc_vision_wrk_bor_u8_ptr_out_destination_px,file_pixel_any_x_int_val_cnst_original_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,loc_regionOfInterest_wrk_x_dbl_val_off_phase_px,NULL);
                    /* At the coarsest density a full 41-pixel window spans several
                       modules. A second, faint symbol can survive only without bias. */
                    if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x)
                        int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),loc_vision_wrk_x_size_val_idx_pitchIndex_elem?file_pixel_any_x_int_val_cnst_local_x:file_pixel_any_x_int_val_cnst_unbiased_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,loc_regionOfInterest_wrk_x_dbl_val_off_phase_px,NULL);
                    if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x && !loc_vision_wrk_x_size_val_idx_pitchIndex_elem)
                        int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_pixel_any_x_int_val_cnst_local_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,loc_regionOfInterest_wrk_x_dbl_val_off_phase_px,NULL);
                }
                if (!loc_vision_wrk_x_size_val_idx_pitchIndex_elem && !loc_regionOfInterest_wrk_x_int_val_mode_detail_x && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) {
                    int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,0,NULL);
                    if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) {
                        int_hybrid_wrk_invert_image_x_x_void_x();
                        quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
                        int_vision_wrk_read_area_x_x_void_x(NULL, int_vision_wrk_own_u8_ptr_stat_work_px,file_pixel_any_x_int_val_cnst_original_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,0,NULL);
                        if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,0,NULL);
                    }
                }
                /* At the intermediate density check both detail scales, even if the first
                   produced a payload. Keep all observations in physical units. */
                if (loc_vision_wrk_x_size_val_idx_pitchIndex_elem==2) for(int loc_vision_wrk_x_int_val_idx_secondIndex_elem=2;loc_vision_wrk_x_int_val_idx_secondIndex_elem<=3 && !int_vision_wrk_x_int_val_flag_isAmbiguous_x;loc_vision_wrk_x_int_val_idx_secondIndex_elem++) {
                    uint8_t *loc_vision_wrk_bor_u8_ptr_stat_detail_x=quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
                    int_vision_wrk_filter_localNeighborhood_x_x_void_x(loc_vision_wrk_bor_u8_ptr_stat_detail_x,(int)lround(loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm*loc_vision_wrk_x_int_val_idx_secondIndex_elem/5),file_pixel_any_x_int_val_cnst_sharpen_x);
                    int_vision_wrk_read_area_x_x_void_x(NULL, loc_vision_wrk_bor_u8_ptr_stat_detail_x,file_pixel_any_x_int_val_cnst_original_x,1/loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm,loc_regionOfInterest_wrk_x_dbl_val_off_phase_px,NULL);
                }
            }
        }
    }
    int_candidate_wrk_restore_region_x_x_void_x(loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm);
    if (!prm_vision_wrk_x_int_val_idx_slot_elem && !*int_vision_wrk_own_char_arr8897_stat_payload_byte && int_vision_wrk_x_int_val_flag_isUnresolved_x && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_x_int_val_flag_isAmbiguous_x=2;
    if (*int_vision_wrk_own_char_arr8897_stat_payload_byte) int_candidate_wrk_store_code_x_x_void_x(prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm);
    else if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_assist_wrk_begin_pass_x_x_void_x(prm_vision_wrk_x_int_val_idx_slot_elem,prm_vision_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_vision_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm);
    return int_vision_wrk_own_char_arr8897_stat_payload_byte;
}
int single_step(unsigned prm_vision_wrk_x_uint_val_idx_passIndex_elem) {
    if (!prm_vision_wrk_x_uint_val_idx_passIndex_elem) {int_assist_wrk_clear_state_x_x_void_x(); int_candidate_wrk_clear_state_x_x_void_x();}
    const int loc_vision_wrk_own_int_arr3C_stat_sideList_x[]={1280,2100,file_binding_any_x_int_val_cnst_maximumSamplingSide_px};
    if (!int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px || int_vision_wrk_x_uint_val_cnt_loadedRow_row!=int_vision_wrk_x_uint_val_dim_height_px || prm_vision_wrk_x_uint_val_idx_passIndex_elem>=sizeof loc_vision_wrk_own_int_arr3C_stat_sideList_x/sizeof *loc_vision_wrk_own_int_arr3C_stat_sideList_x) return -3;
    if (!prm_vision_wrk_x_uint_val_idx_passIndex_elem) {int_tray_wrk_x_int_val_flag_isCloseUp_x=1;int_vision_wrk_start_area_x_x_void_x();}
    double loc_vision_wrk_x_dbl_val_stat_scale_x=fmax(1,fmax(int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px)/loc_vision_wrk_own_int_arr3C_stat_sideList_x[prm_vision_wrk_x_uint_val_idx_passIndex_elem]);
    int loc_vision_wrk_x_int_val_dim_width_px=int_vision_wrk_x_uint_val_dim_width_px/loc_vision_wrk_x_dbl_val_stat_scale_x,loc_vision_wrk_x_int_val_dim_height_px=int_vision_wrk_x_uint_val_dim_height_px/loc_vision_wrk_x_dbl_val_stat_scale_x;
    int loc_vision_wrk_x_int_val_flag_isLastPass_x=loc_vision_wrk_x_dbl_val_stat_scale_x==1 || prm_vision_wrk_x_uint_val_idx_passIndex_elem==2;
    if (!int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(loc_vision_wrk_x_int_val_dim_width_px,loc_vision_wrk_x_int_val_dim_height_px,1)) return -3;
    int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,0,0,loc_vision_wrk_x_dbl_val_stat_scale_x);
    file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x;
    loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x.fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem = 0;
    int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, int_vision_wrk_own_u8_ptr_stat_work_px,file_pixel_any_x_int_val_cnst_original_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
    if (loc_vision_wrk_x_int_val_flag_isLastPass_x && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_pixel_any_x_int_val_cnst_local_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
    /* Large labels need the same contrast check at reduced scales. */
    if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_pixel_any_x_int_val_cnst_unbiased_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
    if (loc_vision_wrk_x_int_val_flag_isLastPass_x && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) {
        int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
        if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) {
            int_hybrid_wrk_invert_image_x_x_void_x();
            loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x.fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem = 0;
            quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
            int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, int_vision_wrk_own_u8_ptr_stat_work_px,file_pixel_any_x_int_val_cnst_original_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
            if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(&loc_vision_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,loc_vision_wrk_x_dbl_val_stat_scale_x,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,0,NULL);
        }
        int_candidate_wrk_restore_region_x_x_void_x(int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px);
        if (!*int_vision_wrk_own_char_arr8897_stat_payload_byte && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_candidate_wrk_detect_code_x_x_void_x(0);
        if (!*int_vision_wrk_own_char_arr8897_stat_payload_byte && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_assist_wrk_begin_pass_x_x_void_x(-1,0,0,int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px);
    }
    if (int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_candidate_wrk_clear_state_x_x_void_x();
    return loc_vision_wrk_x_int_val_flag_isLastPass_x || int_vision_wrk_x_int_val_flag_isAmbiguous_x;
}
const char *single_result(void) {
    return int_vision_wrk_own_char_arr8897_stat_payload_byte;
}
const char *single(void) {
    unsigned loc_vision_wrk_x_uint_val_stat_pass_x=0;
    int loc_vision_wrk_x_int_val_stat_returnCode_x;
    do { loc_vision_wrk_x_int_val_stat_returnCode_x=single_step(loc_vision_wrk_x_uint_val_stat_pass_x++); } while (!loc_vision_wrk_x_int_val_stat_returnCode_x);
    return loc_vision_wrk_x_int_val_stat_returnCode_x>0 ? single_result() : NULL;
}
int multiple(void) { return int_vision_wrk_x_int_val_flag_isAmbiguous_x; }

const file_vision_any_x_recDetection_val_als_detection_x *detected(int prm_vision_wrk_x_int_val_in_marker_x) {
    if (prm_vision_wrk_x_int_val_in_marker_x==-1) return *int_vision_wrk_own_char_arr8897_stat_payload_byte ? &int_vision_wrk_x_detection_val_stat_observed_x : NULL;
    return (int_vision_wrk_x_uint_val_mask_cornerPresence_bit&ext_binding_call_get_cornerBit_x_x_uint_bit(prm_vision_wrk_x_int_val_in_marker_x)) && int_vision_wrk_x_int_val_stat_issue_x!=prm_vision_wrk_x_int_val_in_marker_x ? int_vision_wrk_own_detection_arr4_stat_observedMarkerList_x+prm_vision_wrk_x_int_val_in_marker_x : NULL;
}

#include "slots.h"
