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
typedef struct { double horizontalCoordinate, verticalCoordinate; } vision_point;
static struct quirc *vision_wrk_own_decoder;
static uint8_t *vision_wrk_own_grayscaleImage_px, *vision_wrk_own_stripe_px, *vision_wrk_own_workBuffer_px;
static unsigned vision_wrk_width_px, vision_wrk_height_px, vision_wrk_loadedRowCount_row;
static unsigned vision_wrk_sourceHorizontalCoordinate_px, vision_wrk_sourceVerticalCoordinate_px;
static int vision_wrk_decoderWidth_px, vision_wrk_decoderHeight_px, vision_wrk_fatalError,
    vision_wrk_isCalibrated, vision_wrk_cornerIssue;
static unsigned vision_wrk_cornerPresenceMask_bit;
/* TL TR BR BL in bits 0..3. Issue: -1 none, -2 foreign mold, -3 geometry, -4 mixed cabinets,
   0..3 repeated or inconsistent corner. Only valid after vision_wrk_locate_marker(). */
unsigned vision_wrk_get_cornerMask_bit(void) {
    return vision_wrk_cornerPresenceMask_bit;
}
int vision_wrk_get_cornerIssue(void) {
    return vision_wrk_cornerIssue;
}
static unsigned vision_wrk_workBufferCapacity_px;
static vision_point vision_wrk_own_corner_px[4], vision_wrk_own_metricCorner_mm[4];
static double tray_wrk_own_displacement_px[4];
static char vision_wrk_own_markerList_byte[4][QUIRC_MAX_PAYLOAD + 1];
extern char *pairing_get_inputBuffer_bor_byte(void);
typedef double vision_matrix[3][3];
static vision_matrix vision_wrk_projectionMatrix;
static char vision_wrk_own_code_byte[QUIRC_MAX_PAYLOAD + 1];
static int vision_wrk_ambiguityStatus;
static double vision_wrk_labelRadius_px;
static vision_point tray_wrk_own_vertexList_px[4];
static int tray_wrk_isCloseUp;
static int tray_wrk_protocolVersion;
static char tray_wrk_own_doorIdentifier_byte[QUIRC_MAX_PAYLOAD + 1];
/* Positions in the full, unrotated source frame. The matching radius
   is a quarter diagonal of the decoded symbol, excluding quiet zones. */
typedef struct {
    double horizontalCoordinate, verticalCoordinate, radius;
} vision_detection;
static vision_detection vision_wrk_observed, vision_wrk_own_observedMarkerList[4];
static double motion_wrk_own_projection[90];

/* Only the codes explicitly registered for this frame participate. A
   second physical copy of the same payload makes it unusable as an
   identity match, without affecting independent slot reads. */
static char tray_wrk_own_identity_byte[24][QUIRC_MAX_PAYLOAD + 1];
static vision_detection tray_wrk_own_center_px[24];
static int tray_wrk_referenceCount_elem;

int tray_wrk_register_slotHint(int slotIndex_elem) {
    if ((unsigned)slotIndex_elem >= 24 || slotIndex_elem != tray_wrk_referenceCount_elem ||
        !*pairing_get_inputBuffer_bor_byte())
        return 0;
    strcpy(tray_wrk_own_identity_byte[slotIndex_elem], pairing_get_inputBuffer_bor_byte());
    tray_wrk_own_center_px[slotIndex_elem] = (vision_detection){0};
    tray_wrk_referenceCount_elem = slotIndex_elem + 1;
    return 1;
}

const vision_detection *tray_wrk_get_slotMatch_bor(int slotIndex_elem) {
    if ((unsigned)slotIndex_elem >= (unsigned)tray_wrk_referenceCount_elem)
        return NULL;
    const vision_detection *bor_center_px = &tray_wrk_own_center_px[slotIndex_elem];
    return bor_center_px->radius > 0 ? bor_center_px : NULL;
}

static void tray_wrk_match_device(vision_detection observation_px) {
    for (int slotIndex_elem = 0; slotIndex_elem < tray_wrk_referenceCount_elem; slotIndex_elem++) {
        if (strcmp(vision_wrk_own_code_byte, tray_wrk_own_identity_byte[slotIndex_elem]))
            continue;
        vision_detection *bor_center_px = &tray_wrk_own_center_px[slotIndex_elem];
        if (!bor_center_px->radius)
            *bor_center_px = observation_px;
        else if (hypot(bor_center_px->horizontalCoordinate - observation_px.horizontalCoordinate,
                       bor_center_px->verticalCoordinate - observation_px.verticalCoordinate) >
                 fmin(bor_center_px->radius, observation_px.radius))
            bor_center_px->radius = -1;
    }
}

static void candidate_wrk_detect_code(int);
static void assist_wrk_clear_state(void);
static void candidate_wrk_clear_state(void);
void vision_wrk_release_photo(void) {
    memset(motion_wrk_own_projection, 0, sizeof motion_wrk_own_projection);
    candidate_wrk_clear_state();
    assist_wrk_clear_state();
    tray_wrk_referenceCount_elem = 0;
    free(vision_wrk_own_grayscaleImage_px);
    free(vision_wrk_own_stripe_px);
    free(vision_wrk_own_workBuffer_px);
    if (vision_wrk_own_decoder)
        quirc_destroy(vision_wrk_own_decoder);
    vision_wrk_own_grayscaleImage_px = vision_wrk_own_stripe_px = vision_wrk_own_workBuffer_px = NULL;
    vision_wrk_own_decoder = NULL;
    vision_wrk_width_px = vision_wrk_height_px = vision_wrk_loadedRowCount_row =
        vision_wrk_workBufferCapacity_px = vision_wrk_decoderWidth_px = vision_wrk_decoderHeight_px =
            vision_wrk_isCalibrated = 0;
    vision_wrk_sourceHorizontalCoordinate_px = vision_wrk_sourceVerticalCoordinate_px = 0;
    tray_wrk_protocolVersion = 0;
    *tray_wrk_own_doorIdentifier_byte = 0;
}
uint8_t *vision_wrk_prepare_frame_bor_px(unsigned width_px, unsigned height_px) {
    vision_wrk_release_photo();
    if (!binding_is_validPhoto(width_px, height_px))
        return NULL;
    vision_wrk_own_grayscaleImage_px = malloc(width_px * height_px);
    vision_wrk_own_decoder = quirc_new();
    if (!vision_wrk_own_grayscaleImage_px || !vision_wrk_own_decoder) {
        vision_wrk_release_photo();
        return NULL;
    }
    vision_wrk_width_px = width_px;
    vision_wrk_height_px = vision_wrk_loadedRowCount_row = height_px;
    return vision_wrk_own_grayscaleImage_px;
}
uint8_t *vision_wrk_prepare_photoStripe_bor_px(unsigned width_px, unsigned height_px) {
    if (!vision_wrk_prepare_frame_bor_px(width_px, height_px))
        return NULL;
    vision_wrk_loadedRowCount_row = 0;
    vision_wrk_own_stripe_px = malloc(width_px * 4 * binding_lineBatch_row);
    if (!vision_wrk_own_stripe_px)
        vision_wrk_release_photo();
    return vision_wrk_own_stripe_px;
}
int vision_wrk_append_photoRow(unsigned stripeHeight_px) {
    if (!vision_wrk_own_grayscaleImage_px || !binding_is_validStripe(vision_wrk_height_px,vision_wrk_loadedRowCount_row,stripeHeight_px)) return 0;
    pixel_convert_colorToGrayscale(vision_wrk_own_grayscaleImage_px+vision_wrk_width_px*vision_wrk_loadedRowCount_row,vision_wrk_own_stripe_px,stripeHeight_px*vision_wrk_width_px);
    vision_wrk_loadedRowCount_row += stripeHeight_px;
    return 1;
}

static uint8_t *vision_wrk_prepare_imageBuffer_bor_px(int width_px, int height_px, int shouldKeepSource) {
    if (!vision_wrk_own_decoder || !binding_is_validRegion(width_px,height_px)) return NULL;
    unsigned requiredBufferCapacity_px = (unsigned)width_px * height_px;
    if (shouldKeepSource && requiredBufferCapacity_px>vision_wrk_workBufferCapacity_px) {
        uint8_t *own_nextBuffer_px = realloc(vision_wrk_own_workBuffer_px,requiredBufferCapacity_px);
        if (!own_nextBuffer_px) return NULL;
        vision_wrk_own_workBuffer_px=own_nextBuffer_px; vision_wrk_workBufferCapacity_px=requiredBufferCapacity_px;
    }
    if (width_px!=vision_wrk_decoderWidth_px || height_px!=vision_wrk_decoderHeight_px) {
        if (quirc_resize(vision_wrk_own_decoder,width_px,height_px)) return NULL;
        vision_wrk_decoderWidth_px=width_px; vision_wrk_decoderHeight_px=height_px;
    }
    return quirc_begin(vision_wrk_own_decoder,NULL,NULL);
}
static inline uint8_t vision_wrk_sample_pixel(double horizontalCoordinate_px, double verticalCoordinate_px) {
    return pixel_sample_grayscalePixel(vision_wrk_own_grayscaleImage_px,vision_wrk_width_px,vision_wrk_height_px,horizontalCoordinate_px,verticalCoordinate_px);
}

static void vision_wrk_denoise_image(const uint8_t *bor_image_px) {
    pixel_smooth_neighborhood3(vision_wrk_own_workBuffer_px,bor_image_px,vision_wrk_decoderWidth_px,vision_wrk_decoderHeight_px);
}

#include "hybrid.h"
static void vision_wrk_filter_localNeighborhood(uint8_t *bor_output, int radius_px, enum pixel_filter kind) {
    if (kind==pixel_hybridThreshold && vision_wrk_decoderWidth_px>=40 && vision_wrk_decoderHeight_px>=40)
        hybrid_wrk_binarize_image(bor_output);
    else pixel_filter_window(bor_output,vision_wrk_own_workBuffer_px,vision_wrk_decoderWidth_px,vision_wrk_decoderHeight_px,radius_px,kind);
}
static int vision_wrk_decode_moduleGrid(struct quirc_code *bor_encodedSymbol,
                                        struct quirc_data *bor_decodedData) {
    if (!quirc_decode(bor_encodedSymbol, bor_decodedData))
        return 1;
    quirc_flip(bor_encodedSymbol);
    return !quirc_decode(bor_encodedSymbol, bor_decodedData);
}
#include "recover.h"
/* On soft edges a distorted outer finder corner can spoil the projective
   fit. Re-sample the *same* symbol using the three finder centroids. The
   QR standard separates adjacent finder centers by size - 7 modules.
   The complete payload still has to pass the normal QR decoder. */
static int vision_wrk_resample_grid(int positionIndex_elem, struct quirc_code *bor_encodedSymbol,
                                    struct quirc_data *bor_decodedData, const uint8_t *bor_source_px) {
    struct quirc_grid *bor_grid = &vision_wrk_own_decoder->grids[positionIndex_elem];
    vision_point own_point_px[3];
    for (int secondIndex_elem = 0; secondIndex_elem < 3; secondIndex_elem++)
        own_point_px[secondIndex_elem] = recovery_wrk_get_finderCenter_px(
            &vision_wrk_own_decoder->capstones[bor_grid->caps[secondIndex_elem]]);
    const double span = bor_encodedSymbol->size - 7;
    const vision_point origin = own_point_px[1];
    quirc_float_t own_saved[QUIRC_PERSPECTIVE_PARAMS];
    memcpy(own_saved, bor_grid->c, sizeof own_saved);
    bor_grid->c[0] = (own_point_px[2].horizontalCoordinate - origin.horizontalCoordinate) / span;
    bor_grid->c[1] = (own_point_px[0].horizontalCoordinate - origin.horizontalCoordinate) / span;
    bor_grid->c[3] = (own_point_px[2].verticalCoordinate - origin.verticalCoordinate) / span;
    bor_grid->c[4] = (own_point_px[0].verticalCoordinate - origin.verticalCoordinate) / span;
    bor_grid->c[2] = origin.horizontalCoordinate - 3.5 * (bor_grid->c[0] + bor_grid->c[1]);
    bor_grid->c[5] = origin.verticalCoordinate - 3.5 * (bor_grid->c[3] + bor_grid->c[4]);
    bor_grid->c[6] = bor_grid->c[7] = 0;
    quirc_extract(vision_wrk_own_decoder, positionIndex_elem, bor_encodedSymbol);
    int isValid = vision_wrk_decode_moduleGrid(bor_encodedSymbol, bor_decodedData);
    if (!isValid)
        grid_sample_grayscaleGrid(bor_encodedSymbol, bor_grid->c, bor_source_px, vision_wrk_decoderWidth_px,
                                  vision_wrk_decoderHeight_px);
    memcpy(bor_grid->c, own_saved, sizeof own_saved);
    return isValid || vision_wrk_decode_moduleGrid(bor_encodedSymbol, bor_decodedData) ||
           recovery_wrk_recover_code(own_point_px, bor_encodedSymbol->size, bor_source_px, bor_encodedSymbol,
                                     bor_decodedData);
}
static int vision_wrk_calculate_squareTransform(const vision_point bor_vertexList[4],
                                                vision_matrix bor_transformationMatrix);
/* The image of the centre is the intersection of the diagonals,
   independent of the pose of the tray or the other labels. */
static vision_point grid_get_symbolCenter_px(vision_point center_px) {
    vision_matrix projection;
    if (!vision_wrk_calculate_squareTransform(tray_wrk_own_vertexList_px, projection))
        return center_px;
    double denominator = projection[2][0] + projection[2][1] + 2;
    return (vision_point){(projection[0][0] + projection[0][1] + 2 * projection[0][2]) / denominator,
                          (projection[1][0] + projection[1][1] + 2 * projection[1][2]) / denominator};
}
static int vision_wrk_read_code(const struct quirc_code *bor_encodedSymbol,
                                const struct quirc_data *bor_decodedData, vision_point *bor_center_px) {
    if (!bor_decodedData->payload_len)
        return 0;
    if (memchr(bor_decodedData->payload, 0, bor_decodedData->payload_len)) {
        if (bor_decodedData->payload_len < 3 || bor_decodedData->payload[0] != 'V' ||
            bor_decodedData->payload[2] != ':')
            return 0;
        /* Propagate a malformed reserved envelope as a conflict, never
           truncate its tray identity at the embedded NUL. */
        strcpy(vision_wrk_own_code_byte, "V3:");
        *bor_center_px = (vision_point){0};
        return 1;
    }
    vision_wrk_labelRadius_px =
        0.25 * hypot((double)bor_encodedSymbol->corners[0].x - bor_encodedSymbol->corners[2].x,
                     (double)bor_encodedSymbol->corners[0].y - bor_encodedSymbol->corners[2].y);
    bor_center_px->horizontalCoordinate = bor_center_px->verticalCoordinate = 0;
    for (int secondIndex_elem = 0; secondIndex_elem < 4; secondIndex_elem++) {
        tray_wrk_own_vertexList_px[secondIndex_elem] = (vision_point){
            bor_encodedSymbol->corners[secondIndex_elem].x, bor_encodedSymbol->corners[secondIndex_elem].y};
        bor_center_px->horizontalCoordinate += bor_encodedSymbol->corners[secondIndex_elem].x * 0.25;
        bor_center_px->verticalCoordinate += bor_encodedSymbol->corners[secondIndex_elem].y * 0.25;
    }
    memcpy(vision_wrk_own_code_byte, bor_decodedData->payload, bor_decodedData->payload_len);
    vision_wrk_own_code_byte[bor_decodedData->payload_len] = 0;
    return 1;
}
static int vision_wrk_decode_symbol(int positionIndex_elem, vision_point *bor_center_px,
                                    const uint8_t *bor_source_px) {
    struct quirc_code encodedSymbol;
    struct quirc_data decodedData;
    quirc_extract(vision_wrk_own_decoder, positionIndex_elem, &encodedSymbol);
    if (encodedSymbol.size > QUIRC_MAX_GRID_SIZE || encodedSymbol.size < 21)
        return 0;
    if (!vision_wrk_decode_moduleGrid(&encodedSymbol, &decodedData) &&
        !vision_wrk_resample_grid(positionIndex_elem, &encodedSymbol, &decodedData, bor_source_px))
        return 0;
    return vision_wrk_read_code(&encodedSymbol, &decodedData, bor_center_px);
}
/* Zero denotes a legacy board. The two receiver faces use 18 mm
   printed symbols, with the quiet zone outside the geometric fit. */
static int tray_wrk_faceSlotCount_elem;
double tray_wrk_get_markerWidth_mm(void) {
    return tray_wrk_faceSlotCount_elem ? 18. : 20.;
}

/* Exactly eight reserved payloads. Return clockwise corner 0..3
   plus four for the back. Longer identifiers remain device codes. */
static int tray_wrk_parse_faceMarker_elem(const char *bor_marker_byte) {
    if (bor_marker_byte[0] != 'M' || (bor_marker_byte[1] != 'F' && bor_marker_byte[1] != 'B') ||
        (bor_marker_byte[2] != 'T' && bor_marker_byte[2] != 'B') ||
        (bor_marker_byte[3] != 'L' && bor_marker_byte[3] != 'R') || bor_marker_byte[4])
        return -1;
    return 4 * (bor_marker_byte[1] == 'B') +
           (bor_marker_byte[2] == 'T' ? bor_marker_byte[3] == 'R' : 2 + (bor_marker_byte[3] == 'L'));
}

int tray_wrk_set_marker(int markerIndex_elem, double horizontalCoordinate_mm, double verticalCoordinate_mm) {
    if ((unsigned)markerIndex_elem >= 4 || !*pairing_get_inputBuffer_bor_byte() ||
        !isfinite(horizontalCoordinate_mm) || !isfinite(verticalCoordinate_mm))
        return 0;
    int faceMarkerIndex_elem = tray_wrk_parse_faceMarker_elem(pairing_get_inputBuffer_bor_byte());
    int faceSlotCount_elem = faceMarkerIndex_elem < 0 ? 0 : faceMarkerIndex_elem < 4 ? 16 : 24;
    if ((faceSlotCount_elem && (faceMarkerIndex_elem & 3) != markerIndex_elem) ||
        (markerIndex_elem && faceSlotCount_elem != tray_wrk_faceSlotCount_elem))
        return 0;
    tray_wrk_faceSlotCount_elem = faceSlotCount_elem;
    vision_wrk_own_metricCorner_mm[markerIndex_elem] =
        (vision_point){horizontalCoordinate_mm, verticalCoordinate_mm};
    strcpy(vision_wrk_own_markerList_byte[markerIndex_elem], pairing_get_inputBuffer_bor_byte());
    vision_wrk_isCalibrated = 0;
    return 1;
}
/* Four outer QR vertices and three independent finder centres per symbol.
   Point order is TL TR BR BL, then TL TR BL. Distances exclude quiet zone. */
static vision_point tray_wrk_own_observedLandmarkList_px[4][7];
static int tray_wrk_own_moduleCount_module[4];
static const char *tray_wrk_get_doorSuffix_bor_byte(const char *bor_text) {
    return !strncmp(bor_text, "V3:", 3) && strlen(bor_text) > 6 && bor_text[5] == ':' ? bor_text + 6 : NULL;
}
int tray_wrk_get_cabinetVersion(void) {
    return vision_wrk_isCalibrated ? tray_wrk_protocolVersion : 0;
}
const char *tray_wrk_get_cabinetIdentifier_bor_byte(void) {
    return vision_wrk_isCalibrated ? tray_wrk_own_doorIdentifier_byte : "";
}

static int tray_wrk_get_doorIndex_elem(const char *bor_text) {
    if (!tray_wrk_get_doorSuffix_bor_byte(bor_text))
        return -2;
    for (int markIndex_elem = 0; markIndex_elem < 4; markIndex_elem++)
        if (!strncmp(vision_wrk_own_markerList_byte[markIndex_elem], "MOLD|12P_V1|", 12) &&
            !memcmp(bor_text + 3, vision_wrk_own_markerList_byte[markIndex_elem] + 12, 2))
            return markIndex_elem;
    return -2;
}

static void tray_wrk_find_landmark(int labelIdentifier_elem, const struct quirc_grid *bor_grid,
                                   unsigned left_px, unsigned top_px, double scale) {
    tray_wrk_own_moduleCount_module[labelIdentifier_elem] = bor_grid->grid_size;
    for (int referencePointIndex_elem = 0; referencePointIndex_elem < 7; referencePointIndex_elem++) {
        vision_point item_px;
        if (referencePointIndex_elem < 4)
            item_px = tray_wrk_own_vertexList_px[referencePointIndex_elem];
        else
            item_px = recovery_wrk_get_finderCenter_px(
                &vision_wrk_own_decoder->capstones[bor_grid->caps[(referencePointIndex_elem - 3) % 3]]);
        tray_wrk_own_observedLandmarkList_px[labelIdentifier_elem][referencePointIndex_elem] = (vision_point){
            left_px + scale * item_px.horizontalCoordinate, top_px + scale * item_px.verticalCoordinate};
    }
}

static int vision_wrk_find_anchor(const char *bor_string_byte) {
    int faceMarkerIndex_elem = tray_wrk_parse_faceMarker_elem(bor_string_byte);
    if (faceMarkerIndex_elem >= 0)
        return tray_wrk_faceSlotCount_elem == (faceMarkerIndex_elem < 4 ? 16 : 24) ? faceMarkerIndex_elem & 3
                                                                                   : -2;
    if (bor_string_byte[0] == 'V' && bor_string_byte[1] >= '0' && bor_string_byte[1] <= '9' &&
        bor_string_byte[1 + strspn(bor_string_byte + 1, "0123456789")] == ':')
        return tray_wrk_get_doorIndex_elem(bor_string_byte);
    if (tray_wrk_faceSlotCount_elem && bor_string_byte[0] != 'M')
        return -1;
    for (int markerIndex_elem = 0; markerIndex_elem < 4; markerIndex_elem++) {
        const char *bor_expectedMarker = vision_wrk_own_markerList_byte[markerIndex_elem],
                   *bor_observedMarker = bor_string_byte;
        while (*bor_expectedMarker &&
               (*bor_expectedMarker == *bor_observedMarker ||
                (!tray_wrk_faceSlotCount_elem && *bor_expectedMarker == '|' && *bor_observedMarker == ':'))) {
            bor_expectedMarker++;
            bor_observedMarker++;
        }
        if (!*bor_expectedMarker && !*bor_observedMarker)
            return markerIndex_elem;
    }
    return !strncmp(bor_string_byte, "MOLD|", 5) || !strncmp(bor_string_byte, "MOLD:", 5) ? -2 : -1;
}
/* Exact integer tiles need no interpolation and no second gray buffer. */
static void vision_wrk_extract_region(uint8_t *bor_destination_px, unsigned horizontalOrigin_px, unsigned verticalOrigin_px, double step) {
    if (step==1) {
        for (int verticalCoordinate_px=0;verticalCoordinate_px<vision_wrk_decoderHeight_px;verticalCoordinate_px++) memcpy(bor_destination_px+verticalCoordinate_px*vision_wrk_decoderWidth_px,vision_wrk_own_grayscaleImage_px+(verticalOrigin_px+verticalCoordinate_px)*vision_wrk_width_px+horizontalOrigin_px,vision_wrk_decoderWidth_px);
        return;
    }
    /* Axis-aligned scaling has the same source columns on every row.
       Keep the exact binary64 fractions and horizontal-first rounding. */
    unsigned own_sourceColumnIndex_elem[binding_maximumSamplingSide_px];
    double own_fraction[binding_maximumSamplingSide_px];
    int end=0;
    for (;end<vision_wrk_decoderWidth_px;end++) {
        double sourceHorizontalCoordinate_px=horizontalOrigin_px+end*step;
        if (!(sourceHorizontalCoordinate_px<vision_wrk_width_px-1)) break;
        own_sourceColumnIndex_elem[end]=(unsigned)sourceHorizontalCoordinate_px;
        own_fraction[end]=sourceHorizontalCoordinate_px-own_sourceColumnIndex_elem[end];
    }
    for (int verticalCoordinate_px=0;verticalCoordinate_px<vision_wrk_decoderHeight_px;verticalCoordinate_px++) {
        uint8_t *bor_destinationRow_px=bor_destination_px+verticalCoordinate_px*vision_wrk_decoderWidth_px;
        double sourceVerticalCoordinate_px=verticalOrigin_px+verticalCoordinate_px*step;
        if (!(sourceVerticalCoordinate_px<vision_wrk_height_px-1)) {
            memset(bor_destinationRow_px,255,(vision_wrk_decoderHeight_px-verticalCoordinate_px)*vision_wrk_decoderWidth_px);
            return;
        }
        unsigned sourceRowIndex_elem=(unsigned)sourceVerticalCoordinate_px;
        const uint8_t *bor_source_px=vision_wrk_own_grayscaleImage_px+sourceRowIndex_elem*vision_wrk_width_px;
        sourceVerticalCoordinate_px-=sourceRowIndex_elem;
        int horizontalCoordinate_px=0;
#ifdef __wasm_simd128__
        for (;horizontalCoordinate_px+2<=end;horizontalCoordinate_px+=2) {
            v128_t result=pixel_blend_pixel2(bor_source_px+own_sourceColumnIndex_elem[horizontalCoordinate_px],bor_source_px+own_sourceColumnIndex_elem[horizontalCoordinate_px+1],vision_wrk_width_px,
                                 wasm_v128_load(own_fraction+horizontalCoordinate_px),wasm_f64x2_splat(sourceVerticalCoordinate_px));
            bor_destinationRow_px[horizontalCoordinate_px]=wasm_u8x16_extract_lane(result,0);
            bor_destinationRow_px[horizontalCoordinate_px+1]=wasm_u8x16_extract_lane(result,8);
        }
#endif
        for (;horizontalCoordinate_px<end;horizontalCoordinate_px++) {
            const uint8_t *bor_samplePixel_px=bor_source_px+own_sourceColumnIndex_elem[horizontalCoordinate_px];
            double upperIntensity=bor_samplePixel_px[0]+own_fraction[horizontalCoordinate_px]*(bor_samplePixel_px[1]-bor_samplePixel_px[0]);
            double lowerIntensity=bor_samplePixel_px[vision_wrk_width_px]+own_fraction[horizontalCoordinate_px]*(bor_samplePixel_px[vision_wrk_width_px+1]-bor_samplePixel_px[vision_wrk_width_px]);
            bor_destinationRow_px[horizontalCoordinate_px]=(uint8_t)(upperIntensity+sourceVerticalCoordinate_px*(lowerIntensity-upperIntensity)+0.5);
        }
        if (end<vision_wrk_decoderWidth_px) memset(bor_destinationRow_px+end,255,vision_wrk_decoderWidth_px-end);
    }
}
static void tray_wrk_record_marker(const struct quirc_grid *bor_grid, vision_point markerCenter_px,
                                   unsigned *bor_seenCornerMask_bit, unsigned horizontalOrigin_px,
                                   unsigned verticalOrigin_px, double samplingScale) {
    int markerIndex_elem = vision_wrk_find_anchor(vision_wrk_own_code_byte);
    if (markerIndex_elem == -1) {
        markerCenter_px = grid_get_symbolCenter_px(markerCenter_px);
        tray_wrk_match_device(
            (vision_detection){markerCenter_px.horizontalCoordinate * samplingScale + horizontalOrigin_px,
                               markerCenter_px.verticalCoordinate * samplingScale + verticalOrigin_px,
                               vision_wrk_labelRadius_px * samplingScale});
        return;
    }
    unsigned cornerMask_bit = binding_get_cornerBit_bit(markerIndex_elem);
    const char *bor_tailIdentifier = tray_wrk_get_doorSuffix_bor_byte(vision_wrk_own_code_byte);
    if (!bor_tailIdentifier)
        bor_tailIdentifier = "";
    int protocolVersion = *bor_tailIdentifier ? vision_wrk_own_code_byte[1] - '0' : 0;
    if (cornerMask_bit && vision_wrk_cornerPresenceMask_bit &&
        (tray_wrk_protocolVersion != protocolVersion ||
         strcmp(tray_wrk_own_doorIdentifier_byte, bor_tailIdentifier))) {
        vision_wrk_fatalError = -2;
        vision_wrk_cornerIssue = -4;
        return;
    }
    if (!vision_wrk_cornerPresenceMask_bit) {
        tray_wrk_protocolVersion = protocolVersion;
        strcpy(tray_wrk_own_doorIdentifier_byte, bor_tailIdentifier);
    }
    if (!cornerMask_bit || (*bor_seenCornerMask_bit & cornerMask_bit)) {
        vision_wrk_fatalError = -2;
        vision_wrk_cornerIssue = markerIndex_elem;
        return;
    }
    *bor_seenCornerMask_bit |= cornerMask_bit;
    markerCenter_px.horizontalCoordinate =
        markerCenter_px.horizontalCoordinate * samplingScale + horizontalOrigin_px;
    markerCenter_px.verticalCoordinate =
        markerCenter_px.verticalCoordinate * samplingScale + verticalOrigin_px;
    if (vision_wrk_cornerPresenceMask_bit & cornerMask_bit) {
        double displacement_px = hypot(markerCenter_px.horizontalCoordinate -
                                           vision_wrk_own_corner_px[markerIndex_elem].horizontalCoordinate,
                                       markerCenter_px.verticalCoordinate -
                                           vision_wrk_own_corner_px[markerIndex_elem].verticalCoordinate);
        tray_wrk_own_displacement_px[markerIndex_elem] =
            fmax(tray_wrk_own_displacement_px[markerIndex_elem], displacement_px);
        if (displacement_px > fmax(vision_wrk_width_px, vision_wrk_height_px) * 0.01) {
            vision_wrk_fatalError = -2;
            vision_wrk_cornerIssue = markerIndex_elem;
        }
    } else {
        vision_wrk_own_corner_px[markerIndex_elem] = markerCenter_px;
        if (*tray_wrk_own_doorIdentifier_byte || tray_wrk_faceSlotCount_elem ||
            !strncmp(vision_wrk_own_markerList_byte[0], "MOLD|12P_V1|", 12))
            tray_wrk_find_landmark(markerIndex_elem, bor_grid, horizontalOrigin_px, verticalOrigin_px,
                                   samplingScale);
        vision_wrk_own_observedMarkerList[markerIndex_elem] =
            (vision_detection){markerCenter_px.horizontalCoordinate, markerCenter_px.verticalCoordinate,
                               vision_wrk_labelRadius_px * samplingScale};
        vision_wrk_cornerPresenceMask_bit |= cornerMask_bit;
    }
}
static void vision_wrk_scan_marker(uint8_t *bor_buffer_px, enum pixel_filter attempt,
                                   unsigned horizontalOrigin_px, unsigned verticalOrigin_px,
                                   double samplingScale) {
    if (attempt == pixel_original)
        quirc_end(vision_wrk_own_decoder);
    else {
        vision_wrk_filter_localNeighborhood(bor_buffer_px,
                                            attempt == pixel_unbiased         ? 20
                                            : attempt == pixel_localThreshold ? 12
                                                                              : 8,
                                            attempt);
        grid_identify_binaryImage(vision_wrk_own_decoder);
    }
    unsigned seenCornerMask_bit = 0;
    uint8_t own_isFinderUsed[QUIRC_MAX_CAPSTONES] = {0};
    for (int symbolIndex_elem = 0; symbolIndex_elem < quirc_count(vision_wrk_own_decoder);
         symbolIndex_elem++) {
        vision_point markerCenter_px;
        if (!vision_wrk_decode_symbol(symbolIndex_elem, &markerCenter_px,
                                      attempt == pixel_original ? bor_buffer_px
                                                                : vision_wrk_own_workBuffer_px))
            continue;
        for (int finderIndex_elem = 0; finderIndex_elem < 3; finderIndex_elem++)
            own_isFinderUsed[vision_wrk_own_decoder->grids[symbolIndex_elem].caps[finderIndex_elem]] = 1;
        tray_wrk_record_marker(&vision_wrk_own_decoder->grids[symbolIndex_elem], markerCenter_px,
                               &seenCornerMask_bit, horizontalOrigin_px, verticalOrigin_px, samplingScale);
        if (vision_wrk_fatalError)
            return;
    }
    /* Retry unused, actually detected finders only in a local crop.
       A fitted QR must decode and pass the same identity checks. */
    if (vision_wrk_own_decoder->finderSpan_module || attempt != pixel_localThreshold)
        return;
    recovery_finder own_rimList[QUIRC_MAX_CAPSTONES];
    for (int firstFinderIndex_elem = 0; firstFinderIndex_elem < vision_wrk_own_decoder->num_capstones;
         firstFinderIndex_elem++)
        if (!own_isFinderUsed[firstFinderIndex_elem])
            own_rimList[firstFinderIndex_elem] =
                recovery_wrk_measure_finder_px(&vision_wrk_own_decoder->capstones[firstFinderIndex_elem]);
    for (int firstFinderIndex_elem = 0; firstFinderIndex_elem < vision_wrk_own_decoder->num_capstones;
         firstFinderIndex_elem++) {
        for (int secondFinderIndex_elem = 0; secondFinderIndex_elem < vision_wrk_own_decoder->num_capstones &&
                                             !own_isFinderUsed[firstFinderIndex_elem];
             secondFinderIndex_elem++) {
            if (firstFinderIndex_elem == secondFinderIndex_elem || own_isFinderUsed[secondFinderIndex_elem])
                continue;
            struct quirc_code symbol;
            struct quirc_data detailList;
            struct quirc_grid candidate;
            vision_point location_px;
            if (recovery_wrk_match_finderPattern(own_rimList, own_isFinderUsed, NULL, firstFinderIndex_elem,
                                                 secondFinderIndex_elem, &symbol, &detailList, &candidate) &&
                vision_wrk_read_code(&symbol, &detailList, &location_px)) {
                tray_wrk_record_marker(&candidate, location_px, &seenCornerMask_bit, horizontalOrigin_px,
                                       verticalOrigin_px, samplingScale);
                if (vision_wrk_fatalError)
                    return;
            }
        }
    }
}
static void vision_wrk_find_marker(enum pixel_filter attempt, int maximumSide_px, int split) {
    unsigned width_px=vision_wrk_width_px,height_px=vision_wrk_height_px,horizontalOrigin_px=0,verticalOrigin_px=0;
    if (split>=0) {
        width_px=vision_wrk_width_px-vision_wrk_width_px*0.40; height_px=vision_wrk_height_px-vision_wrk_height_px*0.40;
        if (split&1) horizontalOrigin_px=vision_wrk_width_px-width_px;
        if (split&2) verticalOrigin_px=vision_wrk_height_px-height_px;
    }
    double scale=fmax(1,fmax(width_px,height_px)/maximumSide_px);
    int destinationWidth_px=width_px/scale, destinationHeight_px=height_px/scale;
    uint8_t *bor_buffer_px=vision_wrk_prepare_imageBuffer_bor_px(destinationWidth_px,destinationHeight_px,attempt);
    if (!bor_buffer_px) {vision_wrk_fatalError=-3;return;}
    /* The second threshold reuses the immediately preceding source.
       prepare() begins a fresh detection at the same dimensions. */
    if (attempt!=pixel_unbiased && attempt!=pixel_lowContrast) {
        vision_wrk_extract_region(attempt==pixel_localThreshold?vision_wrk_own_workBuffer_px:bor_buffer_px,horizontalOrigin_px,verticalOrigin_px,scale);
        if (attempt==pixel_filtered) vision_wrk_denoise_image(bor_buffer_px);
    }
    vision_wrk_scan_marker(bor_buffer_px,attempt,horizontalOrigin_px,verticalOrigin_px,scale);
}
static inline vision_point vision_wrk_subtract_point(vision_point minuend, vision_point subtrahend) {
    return (vision_point){minuend.horizontalCoordinate - subtrahend.horizontalCoordinate,
                          minuend.verticalCoordinate - subtrahend.verticalCoordinate};
}
static inline double vision_wrk_calculate_crossProduct(vision_point firstVector, vision_point secondVector) {
    return firstVector.horizontalCoordinate * secondVector.verticalCoordinate -
           firstVector.verticalCoordinate * secondVector.horizontalCoordinate;
}

/* Project the unit square onto the ordered fiducial quadrilateral. */
static int vision_wrk_calculate_squareTransform(const vision_point bor_vertexList[4],
                                                vision_matrix bor_transformationMatrix) {
    for (int vertexIndex_elem = 0; vertexIndex_elem < 4; vertexIndex_elem++) {
        vision_point nextVertex = bor_vertexList[(vertexIndex_elem + 1) % 4];
        if (!(vision_wrk_calculate_crossProduct(
                  vision_wrk_subtract_point(nextVertex, bor_vertexList[vertexIndex_elem]),
                  vision_wrk_subtract_point(bor_vertexList[(vertexIndex_elem + 2) % 4], nextVertex)) > 0))
            return 0;
    }
    vision_point firstEdge = vision_wrk_subtract_point(bor_vertexList[1], bor_vertexList[2]),
                 secondEdge = vision_wrk_subtract_point(bor_vertexList[3], bor_vertexList[2]);
    vision_point edgeDifference = vision_wrk_subtract_point(
        vision_wrk_subtract_point(bor_vertexList[0], bor_vertexList[1]), secondEdge);
    double determinant = vision_wrk_calculate_crossProduct(firstEdge, secondEdge);
    double horizontalPerspective =
               vision_wrk_calculate_crossProduct(edgeDifference, secondEdge) / determinant,
           verticalPerspective = vision_wrk_calculate_crossProduct(firstEdge, edgeDifference) / determinant;
    bor_transformationMatrix[0][0] = bor_vertexList[1].horizontalCoordinate * (1 + horizontalPerspective) -
                                     bor_vertexList[0].horizontalCoordinate;
    bor_transformationMatrix[0][1] = bor_vertexList[3].horizontalCoordinate * (1 + verticalPerspective) -
                                     bor_vertexList[0].horizontalCoordinate;
    bor_transformationMatrix[0][2] = bor_vertexList[0].horizontalCoordinate;
    bor_transformationMatrix[1][0] = bor_vertexList[1].verticalCoordinate * (1 + horizontalPerspective) -
                                     bor_vertexList[0].verticalCoordinate;
    bor_transformationMatrix[1][1] = bor_vertexList[3].verticalCoordinate * (1 + verticalPerspective) -
                                     bor_vertexList[0].verticalCoordinate;
    bor_transformationMatrix[1][2] = bor_vertexList[0].verticalCoordinate;
    bor_transformationMatrix[2][0] = horizontalPerspective;
    bor_transformationMatrix[2][1] = verticalPerspective;
    bor_transformationMatrix[2][2] = 1;
    return 1;
}
static int vision_wrk_calibrate_projection(void) {
    vision_matrix metricTransform, imageTransform;
    /* With three identities the affine completion seeds the local axes only.
       It is never added to count, detections or landmark correspondences. */
    vision_point own_seed_px[4];
    memcpy(own_seed_px, vision_wrk_own_corner_px, sizeof own_seed_px);
    if (vision_wrk_cornerPresenceMask_bit != 15) {
        int missingIndex_elem = __builtin_ctz(15u ^ vision_wrk_cornerPresenceMask_bit);
        vision_point rowDelta_px = vision_wrk_subtract_point(vision_wrk_own_corner_px[missingIndex_elem ^ 1],
                                                             vision_wrk_own_corner_px[missingIndex_elem ^ 2]);
        own_seed_px[missingIndex_elem] =
            (vision_point){vision_wrk_own_corner_px[missingIndex_elem ^ 3].horizontalCoordinate +
                               rowDelta_px.horizontalCoordinate,
                           vision_wrk_own_corner_px[missingIndex_elem ^ 3].verticalCoordinate +
                               rowDelta_px.verticalCoordinate};
    }
    if (!vision_wrk_calculate_squareTransform(vision_wrk_own_metricCorner_mm, metricTransform) ||
        !vision_wrk_calculate_squareTransform(own_seed_px, imageTransform))
        return 0;
    /* B * adj(A). The common scale cancels at homogeneous division. */
    for (int rowIndex_elem = 0; rowIndex_elem < 3; rowIndex_elem++)
        for (int columnIndex_elem = 0; columnIndex_elem < 3; columnIndex_elem++) {
            int firstMinorRow = (columnIndex_elem + 1) % 3, secondMinorRow = (columnIndex_elem + 2) % 3;
            double coefficient = 0;
            for (int productIndex_elem = 0; productIndex_elem < 3; productIndex_elem++) {
                int firstMinorColumn = (productIndex_elem + 1) % 3,
                    secondMinorColumn = (productIndex_elem + 2) % 3;
                coefficient += imageTransform[rowIndex_elem][productIndex_elem] *
                               (metricTransform[firstMinorRow][firstMinorColumn] *
                                    metricTransform[secondMinorRow][secondMinorColumn] -
                                metricTransform[firstMinorRow][secondMinorColumn] *
                                    metricTransform[secondMinorRow][firstMinorColumn]);
            }
            vision_wrk_projectionMatrix[rowIndex_elem][columnIndex_elem] = coefficient;
        }
    return 1;
}
static inline double vision_wrk_apply_affineTransform(const double *bor_coefficient,
                                                      double horizontalCoordinate_mm,
                                                      double verticalCoordinate_mm) {
    return horizontalCoordinate_mm * bor_coefficient[0] + verticalCoordinate_mm * bor_coefficient[1] +
           bor_coefficient[2];
}
static inline vision_point vision_wrk_map_point_px(double horizontalCoordinate_mm, double verticalCoordinate_mm) {
    double depth=vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[2],horizontalCoordinate_mm,verticalCoordinate_mm);
    if(depth==0) return (vision_point){-1,-1};
    return (vision_point){vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[0],horizontalCoordinate_mm,verticalCoordinate_mm)/depth,vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[1],horizontalCoordinate_mm,verticalCoordinate_mm)/depth};
}
#include "tray.h"
/* Preserve weak finder rims before bilinear magnification. Apply the
   symmetric four-neighbour Laplacian in sensor pixels, never in mm.
   The numerator ranges from -1018 to 2042 before clipping. */
static inline int regionOfInterest_wrk_measure_edge(const uint8_t *bor_pixel_px) {
    int response = (8 * bor_pixel_px[0] - bor_pixel_px[-1] - bor_pixel_px[1] -
                    bor_pixel_px[-(int)vision_wrk_width_px] - bor_pixel_px[vision_wrk_width_px] + 2) /
                   4;
    return response < 0 ? 0 : response > 255 ? 255 : response;
}

static inline uint8_t regionOfInterest_wrk_calculate_detailScore(vision_point position_px) {
    double horizontalCoordinate_px =
        position_px.horizontalCoordinate - vision_wrk_sourceHorizontalCoordinate_px;
    double verticalCoordinate_px = position_px.verticalCoordinate - vision_wrk_sourceVerticalCoordinate_px;
    if (!(horizontalCoordinate_px >= 1 && horizontalCoordinate_px < vision_wrk_width_px - 2. &&
          verticalCoordinate_px >= 1 && verticalCoordinate_px < vision_wrk_height_px - 2.))
        return vision_wrk_sample_pixel(horizontalCoordinate_px, verticalCoordinate_px);
    const uint8_t *bor_position_px = vision_wrk_own_grayscaleImage_px + (unsigned)horizontalCoordinate_px +
                                     vision_wrk_width_px * (unsigned)verticalCoordinate_px;
    horizontalCoordinate_px -= (unsigned)horizontalCoordinate_px;
    verticalCoordinate_px -= (unsigned)verticalCoordinate_px;
    double own_row[2];
    for (unsigned positionIndex_elem = 0; positionIndex_elem < 2; positionIndex_elem++) {
        const uint8_t *bor_row_px = bor_position_px + vision_wrk_width_px * positionIndex_elem;
        int response = regionOfInterest_wrk_measure_edge(bor_row_px);
        int second = regionOfInterest_wrk_measure_edge(bor_row_px + 1);
        own_row[positionIndex_elem] = response + horizontalCoordinate_px * (second - response);
    }
    return (uint8_t)(own_row[0] + verticalCoordinate_px * (own_row[1] - own_row[0]) + .5);
}

/* Project each scanline directly into an 8-bit gray ROI. */
/* Bound numerator and denominator independently over the scanline.
   Their rounded affine evaluations are monotone. Positive denominators
   let us enclose every quotient without an epsilon or a linear fit.
   Include the full Laplacian halo as well as the bilinear neighbours. */
static inline int regionOfInterest_wrk_is_uniformSpan(double left_mm, double right_mm, double vertical_mm,
                                                      uint8_t *bor_luminance) {
    double first = vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[2], left_mm, vertical_mm),
           last = vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[2], right_mm, vertical_mm);
    if (!(first > 0 && last > 0))
        return 0;
    double nearDepth = fmin(first, last), farDepth = fmax(first, last);
    int own_lower_px[2], own_upper_px[2];
    for (int axisIndex_elem = 0; axisIndex_elem < 2; axisIndex_elem++) {
        double start = vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[axisIndex_elem], left_mm,
                                                        vertical_mm),
               finish = vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[axisIndex_elem],
                                                         right_mm, vertical_mm);
        if (!(start >= 0 && finish >= 0))
            return 0;
        double origin_px = axisIndex_elem ? vision_wrk_sourceVerticalCoordinate_px
                                          : vision_wrk_sourceHorizontalCoordinate_px;
        double minimum_px = fmin(start, finish) / farDepth - origin_px,
               maximum_px = fmax(start, finish) / nearDepth - origin_px;
        if (!(minimum_px >= 1 &&
              maximum_px < (axisIndex_elem ? vision_wrk_height_px : vision_wrk_width_px) - 2.))
            return 0;
        own_lower_px[axisIndex_elem] = (int)minimum_px - 1;
        own_upper_px[axisIndex_elem] = (int)maximum_px + 2;
    }
    /* Fall back to direct sampling if the projected footprint costs
       more to inspect than the 32 bilinear neighbourhoods. */
    if ((own_upper_px[0] - own_lower_px[0] + 1) * (own_upper_px[1] - own_lower_px[1] + 1) > 32 * 4)
        return 0;
    uint8_t value = vision_wrk_own_grayscaleImage_px[own_lower_px[1] * vision_wrk_width_px + own_lower_px[0]];
    uint64_t pattern = value * UINT64_C(0x0101010101010101);
    for (int rowIndex_elem = own_lower_px[1]; rowIndex_elem <= own_upper_px[1]; rowIndex_elem++) {
        int columnIndex_elem = own_lower_px[0];
        for (; columnIndex_elem + 7 <= own_upper_px[0]; columnIndex_elem += 8) {
            uint64_t word;
            memcpy(&word,
                   vision_wrk_own_grayscaleImage_px + rowIndex_elem * vision_wrk_width_px + columnIndex_elem,
                   8);
            if (word != pattern)
                return 0;
        }
        for (; columnIndex_elem <= own_upper_px[0]; columnIndex_elem++)
            if (vision_wrk_own_grayscaleImage_px[rowIndex_elem * vision_wrk_width_px + columnIndex_elem] !=
                value)
                return 0;
    }
    *bor_luminance = value;
    return 1;
}
static inline void regionOfInterest_wrk_rectify_image(uint8_t *bor_destination_px,
                                                      double centerHorizontalCoordinate_mm,
                                                      double centerVerticalCoordinate_mm,
                                                      double samplingDensity_pxPerMm, int detail) {
    double own_horizontalCoordinateList_mm[binding_maximumSamplingSide_px];
    for (int horizontalCoordinate_px = 0; horizontalCoordinate_px < vision_wrk_decoderWidth_px;
         horizontalCoordinate_px++)
        own_horizontalCoordinateList_mm[horizontalCoordinate_px] =
            centerHorizontalCoordinate_mm +
            (horizontalCoordinate_px - vision_wrk_decoderWidth_px * 0.5) / samplingDensity_pxPerMm;
    for (int verticalCoordinate_px = 0; verticalCoordinate_px < vision_wrk_decoderHeight_px;
         verticalCoordinate_px++) {
        double verticalPosition_mm =
            centerVerticalCoordinate_mm +
            (verticalCoordinate_px - vision_wrk_decoderHeight_px * 0.5) / samplingDensity_pxPerMm;
        int horizontalCoordinate_px = 0;
        int stride_px = 32;
        while (horizontalCoordinate_px < vision_wrk_decoderWidth_px) {
            int end_px = horizontalCoordinate_px + 32 < vision_wrk_decoderWidth_px
                             ? horizontalCoordinate_px + 32
                             : vision_wrk_decoderWidth_px;
            uint8_t value;
            if (regionOfInterest_wrk_is_uniformSpan(own_horizontalCoordinateList_mm[horizontalCoordinate_px],
                                                    own_horizontalCoordinateList_mm[end_px - 1],
                                                    verticalPosition_mm, &value)) {
                memset(bor_destination_px + verticalCoordinate_px * vision_wrk_decoderWidth_px +
                           horizontalCoordinate_px,
                       value, end_px - horizontalCoordinate_px);
                horizontalCoordinate_px = end_px;
                stride_px = 32;
                continue;
            }
            /* On textured rows, probe progressively less often. */
            end_px = horizontalCoordinate_px + stride_px < vision_wrk_decoderWidth_px
                         ? horizontalCoordinate_px + stride_px
                         : vision_wrk_decoderWidth_px;
            stride_px *= 2;
#ifdef __wasm_simd128__
            if (!detail)
                for (; horizontalCoordinate_px + 2 <= end_px; horizontalCoordinate_px += 2) {
                    v128_t columnIndex_elem =
                        wasm_v128_load(own_horizontalCoordinateList_mm + horizontalCoordinate_px);
                    v128_t depth = pixel_apply_affineTransform2(vision_wrk_projectionMatrix[2],
                                                                columnIndex_elem, verticalPosition_mm);
                    /* Map either signed zero to NaN. Ordered comparisons in
                   sample2 reject the singular lane before either gather. */
                    depth = wasm_v128_or(depth, wasm_f64x2_eq(depth, wasm_f64x2_splat(0)));
                    v128_t sourceHorizontalCoordinate_px =
                        wasm_f64x2_div(pixel_apply_affineTransform2(vision_wrk_projectionMatrix[0],
                                                                    columnIndex_elem, verticalPosition_mm),
                                       depth);
                    v128_t sourceVerticalCoordinate_px =
                        wasm_f64x2_div(pixel_apply_affineTransform2(vision_wrk_projectionMatrix[1],
                                                                    columnIndex_elem, verticalPosition_mm),
                                       depth);
                    /* Translate after division. Subtracting an integer within a
                   valid sample coordinate preserves its binary64 fraction. */
                    pixel_sample_pixel2(
                        bor_destination_px + verticalCoordinate_px * vision_wrk_decoderWidth_px +
                            horizontalCoordinate_px,
                        vision_wrk_own_grayscaleImage_px, vision_wrk_width_px, vision_wrk_height_px,
                        wasm_f64x2_sub(sourceHorizontalCoordinate_px,
                                       wasm_f64x2_splat(vision_wrk_sourceHorizontalCoordinate_px)),
                        wasm_f64x2_sub(sourceVerticalCoordinate_px,
                                       wasm_f64x2_splat(vision_wrk_sourceVerticalCoordinate_px)));
                }
#endif
            for (; horizontalCoordinate_px < end_px; horizontalCoordinate_px++) {
                vision_point imagePoint_px = vision_wrk_map_point_px(
                    own_horizontalCoordinateList_mm[horizontalCoordinate_px], verticalPosition_mm);
                bor_destination_px[verticalCoordinate_px * vision_wrk_decoderWidth_px +
                                   horizontalCoordinate_px] =
                    detail
                        ? regionOfInterest_wrk_calculate_detailScore(imagePoint_px)
                        : vision_wrk_sample_pixel(
                              imagePoint_px.horizontalCoordinate - vision_wrk_sourceHorizontalCoordinate_px,
                              imagePoint_px.verticalCoordinate - vision_wrk_sourceVerticalCoordinate_px);
            }
        }
    }
}
static void vision_wrk_rectify_image(uint8_t *bor_destination_px,double centerHorizontalCoordinate_mm,double centerVerticalCoordinate_mm,double samplingDensity_pxPerMm) {
    regionOfInterest_wrk_rectify_image(bor_destination_px,centerHorizontalCoordinate_mm,centerVerticalCoordinate_mm,samplingDensity_pxPerMm,0);
}
int vision_wrk_calculate_focusScore(void) {
    if (!vision_wrk_own_grayscaleImage_px || vision_wrk_loadedRowCount_row != vision_wrk_height_px)
        return 0;
    double sum = 0, squareSum = 0, sampleCount_elem = 0;
    for (unsigned verticalCoordinate_px = 1; verticalCoordinate_px + 1 < vision_wrk_height_px;
         verticalCoordinate_px += 3) {
        unsigned offset_elem = verticalCoordinate_px * vision_wrk_width_px;
        for (unsigned horizontalCoordinate_px = 1; horizontalCoordinate_px + 1 < vision_wrk_width_px;
             horizontalCoordinate_px += 3) {
            unsigned pixelIndex_elem = offset_elem + horizontalCoordinate_px;
            int response = 4 * vision_wrk_own_grayscaleImage_px[pixelIndex_elem] -
                           vision_wrk_own_grayscaleImage_px[pixelIndex_elem - 1] -
                           vision_wrk_own_grayscaleImage_px[pixelIndex_elem + 1] -
                           vision_wrk_own_grayscaleImage_px[pixelIndex_elem - vision_wrk_width_px] -
                           vision_wrk_own_grayscaleImage_px[pixelIndex_elem + vision_wrk_width_px];
            squareSum += (double)response * response;
            sum += response;
            sampleCount_elem++;
        }
    }
    return sampleCount_elem
               ? (int)(squareSum / sampleCount_elem - (sum / sampleCount_elem) * (sum / sampleCount_elem))
               : 0;
}
/* The inverted view is independent. A second physical marker with the
   same name must still pass the usual duplicate and identity checks. */
static void candidate_wrk_scan_polarity(void) {
    double step_px =
        fmax(1., fmax(vision_wrk_width_px, vision_wrk_height_px) /
                     (vision_wrk_cornerPresenceMask_bit == 15 ? 2160 : binding_maximumSamplingSide_px));
    uint8_t *bor_image_px = vision_wrk_prepare_imageBuffer_bor_px((int)(vision_wrk_width_px / step_px),
                                                                  (int)(vision_wrk_height_px / step_px), 1);
    if (!bor_image_px) {
        vision_wrk_fatalError = -3;
        return;
    }
    vision_wrk_extract_region(vision_wrk_own_workBuffer_px, 0, 0, step_px);
    vision_wrk_own_decoder->finderSpan_module = 40;
    if (vision_wrk_cornerPresenceMask_bit != 15)
        vision_wrk_scan_marker(bor_image_px, pixel_hybridThreshold, 0, 0, step_px);
    if (!vision_wrk_fatalError) {
        hybrid_wrk_invert_image();
        memcpy(quirc_begin(vision_wrk_own_decoder, NULL, NULL), vision_wrk_own_workBuffer_px,
               vision_wrk_decoderWidth_px * vision_wrk_decoderHeight_px);
        vision_wrk_scan_marker(bor_image_px, pixel_original, 0, 0, step_px);
        if (!vision_wrk_fatalError && vision_wrk_cornerPresenceMask_bit != 15)
            vision_wrk_scan_marker(quirc_begin(vision_wrk_own_decoder, NULL, NULL), pixel_hybridThreshold, 0,
                                   0, step_px);
    }
    vision_wrk_own_decoder->finderSpan_module = 0;
}

#include "motion.h"
/* Four observed marks need no missing-corner search. Only estimate
   the projection here. The caller must still finish every locate pass. */
int tray_wrk_preview_projection(void) {
    return vision_wrk_cornerPresenceMask_bit == 15 && !vision_wrk_fatalError &&
           tray_wrk_calibrate_tray() == 1;
}
/* Pass numbers start at zero. A zero result requests the next pass.
   Keep all overlapping tiles and rechecks even after finding four tags. */
int vision_wrk_process_markerPass(unsigned pass) {
    static const struct {
        int side;
        enum pixel_filter kind;
        int tile;
    } own_checkList_elem[] = {{binding_maximumSamplingSide_px, pixel_original, 0},
                              {binding_maximumSamplingSide_px, pixel_original, 1},
                              {binding_maximumSamplingSide_px, pixel_original, 2},
                              {binding_maximumSamplingSide_px, pixel_original, 3},
                              {1750, pixel_original, -1},
                              {2160, pixel_localThreshold, -1},
                              {2160, pixel_unbiased, -1},
                              {1920, pixel_original, -1},
                              {960, pixel_original, -1},
                              {1280, pixel_original, -1},
                              {1536, pixel_localThreshold, -1},
                              {1536, pixel_unbiased, -1},
                              {2560, pixel_filtered, -1},
                              {2560, pixel_lowContrast, -1},
                              {1800, pixel_filtered, 0},
                              {1800, pixel_filtered, 1},
                              {1800, pixel_filtered, 2},
                              {1800, pixel_filtered, 3}};
    if (!pass) {
        candidate_wrk_clear_state();
        assist_wrk_clear_state();
        vision_wrk_cornerPresenceMask_bit = vision_wrk_fatalError = vision_wrk_isCalibrated = 0;
        vision_wrk_cornerIssue = -1;
        tray_wrk_protocolVersion = 0;
        *tray_wrk_own_doorIdentifier_byte = 0;
    }
    unsigned first = vision_wrk_width_px > 1750 || vision_wrk_height_px > 1750 ? 0 : 4;
    if (!vision_wrk_own_grayscaleImage_px || vision_wrk_loadedRowCount_row != vision_wrk_height_px ||
        pass >= sizeof own_checkList_elem / sizeof *own_checkList_elem - first)
        return -3;
    unsigned checkIndex_elem = first + pass;
    /* Full-frame passes at native resolution with the same filter
       read identical pixels. Skip only exact repeats. */
    if (own_checkList_elem[checkIndex_elem].tile < 0 &&
        vision_wrk_width_px <= own_checkList_elem[checkIndex_elem].side &&
        vision_wrk_height_px <= own_checkList_elem[checkIndex_elem].side)
        for (unsigned previousIndex_elem = first; previousIndex_elem < checkIndex_elem; previousIndex_elem++)
            if (own_checkList_elem[previousIndex_elem].tile < 0 &&
                own_checkList_elem[checkIndex_elem].kind == own_checkList_elem[previousIndex_elem].kind &&
                vision_wrk_width_px <= own_checkList_elem[previousIndex_elem].side &&
                vision_wrk_height_px <= own_checkList_elem[previousIndex_elem].side)
                return 0;
    vision_wrk_own_decoder->finderSpan_module = 40;
    vision_wrk_find_marker(own_checkList_elem[checkIndex_elem].kind, own_checkList_elem[checkIndex_elem].side,
                           own_checkList_elem[checkIndex_elem].tile);
    if (!vision_wrk_fatalError &&
        checkIndex_elem + 1 < sizeof own_checkList_elem / sizeof *own_checkList_elem)
        return 0;
    vision_wrk_own_decoder->finderSpan_module = 0;
    if (vision_wrk_fatalError)
        return vision_wrk_fatalError;
    candidate_wrk_scan_polarity();
    if (motion_wrk_own_projection[8])
        motion_wrk_search_region();
    if (vision_wrk_fatalError)
        return vision_wrk_fatalError;
    if ((*tray_wrk_own_doorIdentifier_byte || tray_wrk_faceSlotCount_elem) &&
        __builtin_popcount(vision_wrk_cornerPresenceMask_bit) < 3) {
        tray_wrk_search_neighbor();
        if (vision_wrk_fatalError)
            return vision_wrk_fatalError;
    }
    /* Subpixel finder edges on small frames can merge in a binary scan.
       Retry at twice the sampling density, mapping observations back
       to the original frame before the usual calibration checks. */
    if (__builtin_popcount(vision_wrk_cornerPresenceMask_bit) < 3 &&
        vision_wrk_width_px <= binding_maximumSamplingSide_px / 2 &&
        vision_wrk_height_px <= binding_maximumSamplingSide_px / 2) {
        uint8_t *bor_enlarged_px =
            vision_wrk_prepare_imageBuffer_bor_px(vision_wrk_width_px * 2, vision_wrk_height_px * 2, 1);
        if (!bor_enlarged_px)
            return -3;
        vision_wrk_extract_region(vision_wrk_own_workBuffer_px, 0, 0, .5);
        vision_wrk_own_decoder->finderSpan_module = 40;
        vision_wrk_scan_marker(bor_enlarged_px, pixel_localThreshold, 0, 0, .5);
        vision_wrk_own_decoder->finderSpan_module = 0;
        if (vision_wrk_fatalError)
            return vision_wrk_fatalError;
    }
    if (__builtin_popcount(vision_wrk_cornerPresenceMask_bit) < 3) {
        candidate_wrk_detect_code(1);
        if (vision_wrk_fatalError)
            return vision_wrk_fatalError;
    }
    int resultFit = tray_wrk_calibrate_tray();
    if (vision_wrk_fatalError)
        return vision_wrk_fatalError;
    if (resultFit < 0)
        return -1;
    vision_wrk_isCalibrated = resultFit;
    if (!vision_wrk_isCalibrated)
        vision_wrk_cornerIssue = -3;
    return vision_wrk_isCalibrated ? 1 : -2;
}
/* Raw identity is needed before allowing cross-frame continuation.
   Keep the existing cabinet accessors restricted to calibrated frames. */
const char *tray_wrk_get_observedCabinet_bor_byte(void) {
    return tray_wrk_own_doorIdentifier_byte;
}
int tray_wrk_get_observedVersion(void) {
    return tray_wrk_protocolVersion;
}
int slot_wrk_resume_projection(void) {
    if (!vision_wrk_own_grayscaleImage_px || vision_wrk_fatalError || vision_wrk_cornerIssue != -1 ||
        __builtin_popcount(vision_wrk_cornerPresenceMask_bit) >= 3)
        return 0;
    vision_point own_corner_px[4];
    vision_matrix orientation;
    for (int cornerIndex_elem = 0; cornerIndex_elem < 4; cornerIndex_elem++) {
        vision_point position_mm = vision_wrk_own_metricCorner_mm[cornerIndex_elem];
        own_corner_px[cornerIndex_elem] =
            vision_wrk_map_point_px(position_mm.horizontalCoordinate, position_mm.verticalCoordinate);
    }
    vision_wrk_isCalibrated = vision_wrk_calculate_squareTransform(own_corner_px, orientation);
    return vision_wrk_isCalibrated;
}
int vision_wrk_locate_marker(void) {
    unsigned pass = 0;
    int returnCode;
    do {
        returnCode = vision_wrk_process_markerPass(pass++);
    } while (!returnCode);
    return returnCode;
}
static char vision_wrk_own_payload_byte[QUIRC_MAX_PAYLOAD + 1];
static vision_point vision_wrk_priorCenter;
static double vision_wrk_priorRadius;
static int vision_wrk_isUnresolved;
static int regionOfInterest_wrk_hasExtraFinder;

/* All successful observations must refer to a single label. Keep centres in
   common coordinates (mm for slots, source pixels for a close-up). */
#include "volume.h"
#include "candidate.h"
static void vision_wrk_record_observation(vision_point position_px, int *bor_hasObservation, double scale,
                                          double halfWidth, double halfHeight, double phaseOffset_px,
                                          const vision_point *bor_origin) {
    int anchorIndex_elem = vision_wrk_find_anchor(vision_wrk_own_code_byte);
    if (anchorIndex_elem != -1 && !(tray_wrk_isCloseUp && anchorIndex_elem >= 0 &&
                                    tray_wrk_get_doorSuffix_bor_byte(vision_wrk_own_code_byte)))
        return;
    position_px = grid_get_symbolCenter_px(position_px);
    vision_detection observation = {position_px.horizontalCoordinate * scale,
                                    position_px.verticalCoordinate * scale,
                                    vision_wrk_labelRadius_px * scale};
    if (bor_origin) {
        observation.horizontalCoordinate += bor_origin->horizontalCoordinate;
        observation.verticalCoordinate += bor_origin->verticalCoordinate;
        if (tray_wrk_isCloseUp) {
            position_px = (vision_point){observation.horizontalCoordinate - vision_wrk_width_px * .5,
                                         observation.verticalCoordinate - vision_wrk_height_px * .5};
        } else {
            vision_point center_mm = candidate_wrk_unproject_point_mm(
                (vision_point){observation.horizontalCoordinate, observation.verticalCoordinate});
            vision_point edge_mm = candidate_wrk_unproject_point_mm((vision_point){
                observation.horizontalCoordinate + observation.radius, observation.verticalCoordinate});
            position_px = vision_wrk_subtract_point(center_mm, volume_wrk_origin_mm);
            observation.radius = hypot(center_mm.horizontalCoordinate - edge_mm.horizontalCoordinate,
                                       center_mm.verticalCoordinate - edge_mm.verticalCoordinate);
            if (!(observation.radius > 0 && isfinite(observation.radius)))
                return;
        }
    } else {
        position_px.horizontalCoordinate =
            (position_px.horizontalCoordinate + phaseOffset_px - vision_wrk_decoderWidth_px * 0.5) * scale;
        position_px.verticalCoordinate =
            (position_px.verticalCoordinate + phaseOffset_px - vision_wrk_decoderHeight_px * 0.5) * scale;
    }
    /* The additional border is decoding context, never assignable area. */
    if (!volume_wrk_is_uniquePoint(position_px, halfWidth, halfHeight))
        return;
    double distance = hypot(position_px.horizontalCoordinate - vision_wrk_priorCenter.horizontalCoordinate,
                            position_px.verticalCoordinate - vision_wrk_priorCenter.verticalCoordinate);
    if (binding_is_distinctObservation(*vision_wrk_own_payload_byte, *bor_hasObservation,
                                       !strcmp(vision_wrk_own_payload_byte, vision_wrk_own_code_byte),
                                       distance <= fmin(vision_wrk_priorRadius, observation.radius))) {
        vision_wrk_ambiguityStatus = 1;
        vision_wrk_own_payload_byte[0] = 0;
        return;
    }
    vision_wrk_priorCenter = position_px;
    vision_wrk_priorRadius = observation.radius;
    vision_wrk_observed = observation;
    *bor_hasObservation = 1;
    strcpy(vision_wrk_own_payload_byte, vision_wrk_own_code_byte);
}
static void vision_wrk_read_area(recovery_rejectedGridList *bor_failureList, uint8_t *bor_buffer_px,
                                 enum pixel_filter kind, double scale, double halfWidth, double halfHeight,
                                 double phaseOffset_px, const vision_point *bor_origin) {
    if (kind != pixel_original) {
        vision_wrk_filter_localNeighborhood(bor_buffer_px, 20, kind);
        grid_identify_binaryImage(vision_wrk_own_decoder);
    } else {
        if (bor_buffer_px != vision_wrk_own_decoder->image)
            memcpy(vision_wrk_own_decoder->image, bor_buffer_px,
                   vision_wrk_decoderWidth_px * vision_wrk_decoderHeight_px);
        quirc_end(vision_wrk_own_decoder);
    }
    uint8_t own_isFinderUsed[QUIRC_MAX_CAPSTONES] = {0};
    int hasObservation = 0;
    for (int positionIndex_elem = 0; positionIndex_elem < quirc_count(vision_wrk_own_decoder);
         positionIndex_elem++) {
        vision_point center_px;
        if (!vision_wrk_decode_symbol(positionIndex_elem, &center_px,
                                      kind == pixel_original ? bor_buffer_px
                                                             : vision_wrk_own_workBuffer_px)) {
            vision_wrk_isUnresolved = 1;
            continue;
        }
        for (int secondIndex_elem = 0; secondIndex_elem < 3; secondIndex_elem++)
            own_isFinderUsed[vision_wrk_own_decoder->grids[positionIndex_elem].caps[secondIndex_elem]] = 1;
        vision_wrk_record_observation(center_px, &hasObservation, scale, halfWidth, halfHeight,
                                      phaseOffset_px, bor_origin);
        if (vision_wrk_ambiguityStatus)
            return;
    }
    /* A single QR has three finder patterns. Extra candidates warrant
       an independent detail check even if a first code was readable. */
    if (vision_wrk_own_decoder->num_capstones > 3)
        regionOfInterest_wrk_hasExtraFinder = 1;
    /* A recovered symbol participates in the same per-pass conflict
       checks. Never reuse the finders of a decoded symbol. */
    recovery_finder own_finderList[QUIRC_MAX_CAPSTONES];
    for (int positionIndex_elem = 0; positionIndex_elem < vision_wrk_own_decoder->num_capstones;
         positionIndex_elem++)
        if (!own_isFinderUsed[positionIndex_elem])
            own_finderList[positionIndex_elem] =
                recovery_wrk_measure_finder_px(&vision_wrk_own_decoder->capstones[positionIndex_elem]);
    if (!bor_origin && !*vision_wrk_own_payload_byte && candidate_wrk_supportCount_elem < 3)
        candidate_wrk_collect_candidate(own_finderList, own_isFinderUsed, scale, phaseOffset_px, halfWidth,
                                        halfHeight);
    for (int positionIndex_elem = 0; positionIndex_elem < vision_wrk_own_decoder->num_capstones;
         positionIndex_elem++) {
        for (int secondIndex_elem = 0; secondIndex_elem < vision_wrk_own_decoder->num_capstones &&
                                       !own_isFinderUsed[positionIndex_elem];
             secondIndex_elem++) {
            if (positionIndex_elem == secondIndex_elem || own_isFinderUsed[secondIndex_elem])
                continue;
            struct quirc_code encodedSymbol;
            struct quirc_data decodedData;
            vision_point center_px;
            if (recovery_wrk_match_finderPattern(own_finderList, own_isFinderUsed, bor_failureList,
                                                 positionIndex_elem, secondIndex_elem, &encodedSymbol,
                                                 &decodedData, NULL) &&
                vision_wrk_read_code(&encodedSymbol, &decodedData, &center_px)) {
                vision_wrk_record_observation(center_px, &hasObservation, scale, halfWidth, halfHeight,
                                              phaseOffset_px, bor_origin);
                if (vision_wrk_ambiguityStatus)
                    return;
            }
        }
    }
}
const unsigned *slot_wrk_get_band_bor_px(double, double, double, double);
#include "enhance.h"
/* Measurements from all slot passes use the same reference plane. */
static void candidate_wrk_store_code(double horizontal_mm, double vertical_mm) {
    double absoluteHorizontal_mm = horizontal_mm + vision_wrk_priorCenter.horizontalCoordinate,
           absoluteVertical_mm = vertical_mm + vision_wrk_priorCenter.verticalCoordinate;
    vision_point center_px = vision_wrk_map_point_px(absoluteHorizontal_mm, absoluteVertical_mm),
                 edge_px = vision_wrk_map_point_px(absoluteHorizontal_mm + vision_wrk_priorRadius,
                                                   absoluteVertical_mm);
    vision_wrk_observed =
        (vision_detection){center_px.horizontalCoordinate, center_px.verticalCoordinate,
                           hypot(edge_px.horizontalCoordinate - center_px.horizontalCoordinate,
                                 edge_px.verticalCoordinate - center_px.verticalCoordinate)};
}

#include "assist.h"
static void vision_wrk_start_area(void) {
    vision_wrk_own_payload_byte[0] = vision_wrk_ambiguityStatus = vision_wrk_isUnresolved = 0;
    regionOfInterest_wrk_hasExtraFinder = 0;
}
static const double vision_wrk_own_samplingPitch_pxPerMm[] = {8., 16., 12.};
const char *vision_wrk_read_slot_bor_byte(int slotIndex_elem,double centerHorizontalCoordinate_mm,double centerVerticalCoordinate_mm,double regionWidth_mm,double regionHeight_mm) {
    assist_wrk_clear_state();
    candidate_wrk_clear_state();
    if (!vision_wrk_isCalibrated ||
        (tray_wrk_faceSlotCount_elem ? slotIndex_elem<1 ||
             slotIndex_elem>tray_wrk_faceSlotCount_elem :
         (unsigned)slotIndex_elem>12)) return NULL;
    if (!(regionWidth_mm>0 && regionHeight_mm>0 && isfinite(regionWidth_mm) && isfinite(regionHeight_mm))) return NULL;
    double halfWidth_mm=regionWidth_mm*0.5,halfHeight_mm=regionHeight_mm*0.5;
    volume_wrk_get_extent(centerHorizontalCoordinate_mm,centerVerticalCoordinate_mm,&regionWidth_mm,&regionHeight_mm);
    tray_wrk_isCloseUp=0;
    vision_wrk_start_area();
    /* The enclosing image changes histogram thresholds and finder
       grouping. Recover missed labels on the original sampling window,
       retaining the same ray and conflict tests in both passes. */
    for (int passIndex_elem=0;
         passIndex_elem<2 && !vision_wrk_ambiguityStatus && !*vision_wrk_own_payload_byte;
         passIndex_elem++) {
        if (passIndex_elem) {
            if (regionWidth_mm==2.3*halfWidth_mm && regionHeight_mm==2.3*halfHeight_mm) break;
            regionWidth_mm=2.3*halfWidth_mm;
            regionHeight_mm=2.3*halfHeight_mm;
        }
        /* A dim second label can be visible only in the detail passes. Every
           active slot needs all scales until a conflict is established. */
        for (size_t pitchIndex_elem=0;pitchIndex_elem<sizeof vision_wrk_own_samplingPitch_pxPerMm/sizeof *vision_wrk_own_samplingPitch_pxPerMm && !vision_wrk_ambiguityStatus;pitchIndex_elem++) {
            double samplingDensity_pxPerMm=fmin(vision_wrk_own_samplingPitch_pxPerMm[pitchIndex_elem],binding_maximumSamplingSide_px/fmax(regionWidth_mm,regionHeight_mm));
            if (!(samplingDensity_pxPerMm>0)) return NULL;
            int width_px=lround(regionWidth_mm*samplingDensity_pxPerMm), height_px=lround(regionHeight_mm*samplingDensity_pxPerMm);
            uint8_t *bor_buffer_px=vision_wrk_prepare_imageBuffer_bor_px(width_px,height_px,1);
            if (!bor_buffer_px) return NULL;
            uint8_t *bor_destination_px=vision_wrk_own_workBuffer_px;
            /* Always keep the raw observations. Recover weak edges in source
               pixels and retry unread grids midway between samples. The shift
               stays inside the original sampling band and is undone in observe. */
            for (int detail=0;
                 detail<3 && !vision_wrk_ambiguityStatus;
                 detail++) {
                if (detail && *vision_wrk_own_payload_byte &&
                    (pitchIndex_elem!=2 || detail!=1 || !regionOfInterest_wrk_hasExtraFinder))
                    break;
                double phaseOffset_px=detail==2 ? .5 : 0;
                if (detail==1)
                    regionOfInterest_wrk_rectify_image(bor_destination_px,centerHorizontalCoordinate_mm,centerVerticalCoordinate_mm,samplingDensity_pxPerMm,1);
                else
                    vision_wrk_rectify_image(bor_destination_px,centerHorizontalCoordinate_mm+phaseOffset_px/samplingDensity_pxPerMm,
                            centerVerticalCoordinate_mm+phaseOffset_px/samplingDensity_pxPerMm,samplingDensity_pxPerMm);
                if (!detail || !*vision_wrk_own_payload_byte) {
                    if (detail) quirc_begin(vision_wrk_own_decoder,NULL,NULL);
                    vision_wrk_read_area(NULL, bor_destination_px,pixel_original,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,phaseOffset_px,NULL);
                    /* At the coarsest density a full 41-pixel window spans several
                       modules. A second, faint symbol can survive only without bias. */
                    if (!vision_wrk_ambiguityStatus)
                        vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pitchIndex_elem?pixel_localThreshold:pixel_unbiased,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,phaseOffset_px,NULL);
                    if (!vision_wrk_ambiguityStatus && !pitchIndex_elem)
                        vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_localThreshold,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,phaseOffset_px,NULL);
                }
                if (!pitchIndex_elem && !detail && !vision_wrk_ambiguityStatus) {
                    vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_hybridThreshold,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,0,NULL);
                    if (!vision_wrk_ambiguityStatus) {
                        hybrid_wrk_invert_image();
                        quirc_begin(vision_wrk_own_decoder,NULL,NULL);
                        vision_wrk_read_area(NULL, vision_wrk_own_workBuffer_px,pixel_original,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,0,NULL);
                        if (!vision_wrk_ambiguityStatus) vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_hybridThreshold,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,0,NULL);
                    }
                }
                /* At the intermediate density check both detail scales, even if the first
                   produced a payload. Keep all observations in physical units. */
                if (pitchIndex_elem==2) for(int secondIndex_elem=2;secondIndex_elem<=3 && !vision_wrk_ambiguityStatus;secondIndex_elem++) {
                    uint8_t *bor_detail=quirc_begin(vision_wrk_own_decoder,NULL,NULL);
                    vision_wrk_filter_localNeighborhood(bor_detail,(int)lround(samplingDensity_pxPerMm*secondIndex_elem/5),pixel_sharpen);
                    vision_wrk_read_area(NULL, bor_detail,pixel_original,1/samplingDensity_pxPerMm,halfWidth_mm,halfHeight_mm,phaseOffset_px,NULL);
                }
            }
        }
    }
    candidate_wrk_restore_region(halfWidth_mm,halfHeight_mm);
    if (!slotIndex_elem && !*vision_wrk_own_payload_byte && vision_wrk_isUnresolved && !vision_wrk_ambiguityStatus) vision_wrk_ambiguityStatus=2;
    if (*vision_wrk_own_payload_byte) candidate_wrk_store_code(centerHorizontalCoordinate_mm,centerVerticalCoordinate_mm);
    else if (!vision_wrk_ambiguityStatus) assist_wrk_start_pass(slotIndex_elem,centerHorizontalCoordinate_mm,centerVerticalCoordinate_mm,halfWidth_mm,halfHeight_mm);
    return vision_wrk_own_payload_byte;
}
int vision_wrk_process_singleCodePass(unsigned passIndex_elem) {
    if (!passIndex_elem) {assist_wrk_clear_state(); candidate_wrk_clear_state();}
    const int own_sideList[]={1280,2100,binding_maximumSamplingSide_px};
    if (!vision_wrk_own_grayscaleImage_px || vision_wrk_loadedRowCount_row!=vision_wrk_height_px || passIndex_elem>=sizeof own_sideList/sizeof *own_sideList) return -3;
    if (!passIndex_elem) {tray_wrk_isCloseUp=1;vision_wrk_start_area();}
    double scale=fmax(1,fmax(vision_wrk_width_px,vision_wrk_height_px)/own_sideList[passIndex_elem]);
    int width_px=vision_wrk_width_px/scale,height_px=vision_wrk_height_px/scale;
    int isLastPass=scale==1 || passIndex_elem==2;
    if (!vision_wrk_prepare_imageBuffer_bor_px(width_px,height_px,1)) return -3;
    vision_wrk_extract_region(vision_wrk_own_workBuffer_px,0,0,scale);
    recovery_rejectedGridList failureList;
    failureList.rejectedGridCount_elem = 0;
    vision_wrk_read_area(&failureList, vision_wrk_own_workBuffer_px,pixel_original,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
    if (isLastPass && !vision_wrk_ambiguityStatus) vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_localThreshold,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
    /* Large labels need the same contrast check at reduced scales. */
    if (!vision_wrk_ambiguityStatus) vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_unbiased,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
    if (isLastPass && !vision_wrk_ambiguityStatus) {
        vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_hybridThreshold,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
        if (!vision_wrk_ambiguityStatus) {
            hybrid_wrk_invert_image();
            failureList.rejectedGridCount_elem = 0;
            quirc_begin(vision_wrk_own_decoder,NULL,NULL);
            vision_wrk_read_area(&failureList, vision_wrk_own_workBuffer_px,pixel_original,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
            if (!vision_wrk_ambiguityStatus) vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_hybridThreshold,scale,vision_wrk_width_px,vision_wrk_height_px,0,NULL);
        }
        candidate_wrk_restore_region(vision_wrk_width_px,vision_wrk_height_px);
        if (!*vision_wrk_own_payload_byte && !vision_wrk_ambiguityStatus) candidate_wrk_detect_code(0);
        if (!*vision_wrk_own_payload_byte && !vision_wrk_ambiguityStatus) assist_wrk_start_pass(-1,0,0,vision_wrk_width_px,vision_wrk_height_px);
    }
    if (vision_wrk_ambiguityStatus) candidate_wrk_clear_state();
    return isLastPass || vision_wrk_ambiguityStatus;
}
const char *vision_wrk_get_singleCode_bor_byte(void) {
    return vision_wrk_own_payload_byte;
}
const char *vision_wrk_read_singleCode_bor_byte(void) {
    unsigned pass=0;
    int returnCode;
    do { returnCode=vision_wrk_process_singleCodePass(pass++); } while (!returnCode);
    return returnCode>0 ? vision_wrk_get_singleCode_bor_byte() : NULL;
}
int vision_wrk_get_ambiguityStatus(void) { return vision_wrk_ambiguityStatus; }

const vision_detection *vision_wrk_get_detection_bor(int marker) {
    if (marker == -1)
        return *vision_wrk_own_payload_byte ? &vision_wrk_observed : NULL;
    return (vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(marker)) &&
                   vision_wrk_cornerIssue != marker
               ? vision_wrk_own_observedMarkerList + marker
               : NULL;
}

#include "slots.h"
