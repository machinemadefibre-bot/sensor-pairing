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
typedef struct { double x, y; } Point;
static struct quirc *qr;
static uint8_t *gray, *stripe, *work;
static unsigned width, height, loaded;
static unsigned source_x, source_y;
static int qw, qh, fatal, calibrated, issue;
static unsigned count;
/* TL TR BR BL in bits 0..3. Issue: -1 none, -2 foreign mold, -3 geometry, -4 mixed cabinets,
   0..3 repeated or inconsistent corner. Only valid after locate(). */
unsigned corner_mask(void) {return count;}
int corner_issue(void) {return issue;}
static unsigned capacity;
static Point corner[4], metric[4];
static char markers[4][QUIRC_MAX_PAYLOAD+1];
extern char *input(void);
typedef double Matrix[3][3];
static Matrix project;
static char code[QUIRC_MAX_PAYLOAD+1];
static int ambiguity;
static double label_radius;
static Point internal_tray_workerThread_owned_structPoint_array4_geometry_vertices_px[4];
static int internal_tray_workerThread_owned_int_value_state_closeUp_x;
static int internal_tray_workerThread_owned_int_value_version_protocol_x;
static char internal_tray_workerThread_owned_char_array_identity_door_x[QUIRC_MAX_PAYLOAD+1];
/* Positions in the full, unrotated source frame. The matching radius
   is a quarter diagonal of the decoded symbol, excluding quiet zones. */
typedef struct {double x,y,radius;} Detection;
static Detection observed, markers_seen[4];
static double internal_motion_workerThread_owned_double_array57_state_projection_x[57];

/* Only the codes explicitly registered for this frame participate. A
   second physical copy of the same payload makes it unusable as an
   identity match, without affecting independent slot reads. */
static char internal_tray_workerThread_owned_char_array13Array8897_state_identity_x[13][QUIRC_MAX_PAYLOAD+1];
static Detection internal_tray_workerThread_owned_detection_array13_result_center_pixel[13];
static int internal_tray_workerThread_owned_int_value_count_reference_element;

int slot_hint(int parameter_tray_workerThread_owned_int_value_index_slot_x) {
    if ((unsigned)parameter_tray_workerThread_owned_int_value_index_slot_x>=13 ||
        parameter_tray_workerThread_owned_int_value_index_slot_x!=internal_tray_workerThread_owned_int_value_count_reference_element || !*input()) return 0;
    strcpy(internal_tray_workerThread_owned_char_array13Array8897_state_identity_x[parameter_tray_workerThread_owned_int_value_index_slot_x],input());
    internal_tray_workerThread_owned_detection_array13_result_center_pixel[parameter_tray_workerThread_owned_int_value_index_slot_x]=(Detection){0};
    internal_tray_workerThread_owned_int_value_count_reference_element=parameter_tray_workerThread_owned_int_value_index_slot_x+1;
    return 1;
}

const Detection *slot_match(int parameter_tray_workerThread_owned_int_value_index_slot_x) {
    if ((unsigned)parameter_tray_workerThread_owned_int_value_index_slot_x>=(unsigned)internal_tray_workerThread_owned_int_value_count_reference_element) return NULL;
    const Detection *local_tray_workerThread_borrowed_detection_ptrConst_result_center_pixel =
        &internal_tray_workerThread_owned_detection_array13_result_center_pixel[parameter_tray_workerThread_owned_int_value_index_slot_x];
    return local_tray_workerThread_borrowed_detection_ptrConst_result_center_pixel->radius>0 ?
        local_tray_workerThread_borrowed_detection_ptrConst_result_center_pixel : NULL;
}

static void internal_tray_workerThread_x_void_function_result_matchDevice_x(Detection parameter_tray_workerThread_owned_detection_value_input_hit_pixel) {
    for (int local_tray_workerThread_owned_int_value_index_slot_x=0;
         local_tray_workerThread_owned_int_value_index_slot_x<internal_tray_workerThread_owned_int_value_count_reference_element;
         local_tray_workerThread_owned_int_value_index_slot_x++) {
        if (strcmp(code,internal_tray_workerThread_owned_char_array13Array8897_state_identity_x[local_tray_workerThread_owned_int_value_index_slot_x])) continue;
        Detection *local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel =
            &internal_tray_workerThread_owned_detection_array13_result_center_pixel[local_tray_workerThread_owned_int_value_index_slot_x];
        if (!local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel->radius)
            *local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel=parameter_tray_workerThread_owned_detection_value_input_hit_pixel;
        else if (hypot(local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel->x-parameter_tray_workerThread_owned_detection_value_input_hit_pixel.x,
                       local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel->y-parameter_tray_workerThread_owned_detection_value_input_hit_pixel.y)>
                 fmin(local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel->radius,parameter_tray_workerThread_owned_detection_value_input_hit_pixel.radius))
            local_tray_workerThread_borrowed_detection_ptr_inputOutput_center_pixel->radius=-1;
    }
}

static void internal_candidate_workerThread_x_void_function_result_detect_x(int);
static void internal_assist_workerThread_x_void_function_result_clear_x(void);
static void internal_candidate_workerThread_x_void_function_result_clear_x(void);
void release_photo(void) {
    memset(internal_motion_workerThread_owned_double_array57_state_projection_x,0,sizeof internal_motion_workerThread_owned_double_array57_state_projection_x);
    internal_candidate_workerThread_x_void_function_result_clear_x();
    internal_assist_workerThread_x_void_function_result_clear_x();
    internal_tray_workerThread_owned_int_value_count_reference_element=0;
    free(gray); free(stripe); free(work);
    if (qr) quirc_destroy(qr);
    gray = stripe = work = NULL;
    qr = NULL;
    width = height = loaded = capacity = qw = qh = calibrated = 0;
    source_x = source_y = 0;
    internal_tray_workerThread_owned_int_value_version_protocol_x=0;
    *internal_tray_workerThread_owned_char_array_identity_door_x=0;
}
uint8_t *frame(unsigned w, unsigned rows) {
    release_photo();
    if (!valid_photo(w,rows)) return NULL;
    gray = malloc(w*rows);
    qr = quirc_new();
    if (!gray || !qr) {
        release_photo();
        return NULL;
    }
    width = w; height = loaded = rows;
    return gray;
}
uint8_t *photo(unsigned w, unsigned rows) {
    if (!frame(w,rows)) return NULL;
    loaded = 0;
    stripe = malloc(w*4*LINE_BATCH);
    if (!stripe) release_photo();
    return stripe;
}
int push_rows(unsigned n) {
    if (!gray || !valid_stripe(height,loaded,n)) return 0;
    gray_rgba(gray+width*loaded,stripe,n*width);
    loaded += n;
    return 1;
}

static uint8_t *prepare(int w, int rows, int keep_source) {
    if (!qr || !valid_region(w,rows)) return NULL;
    unsigned n = (unsigned)w * rows;
    if (keep_source && n>capacity) {
        uint8_t *next = realloc(work,n);
        if (!next) return NULL;
        work=next; capacity=n;
    }
    if (w!=qw || rows!=qh) {
        if (quirc_resize(qr,w,rows)) return NULL;
        qw=w; qh=rows;
    }
    return quirc_begin(qr,NULL,NULL);
}
static inline uint8_t sample(double x, double y) {
    return sample_gray(gray,width,height,x,y);
}

static void denoise(const uint8_t *image) {
    smooth3(work,image,qw,qh);
}

#include "hybrid.h"
static void local_filter(uint8_t *out, int r, enum filter kind) {
    if (kind==file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x && qw>=40 && qh>=40)
        internal_hybrid_workerThread_x_void_function_result_binarize_x(out);
    else window_filter(out,work,qw,qh,r,kind);
}
static int decode_grid(struct quirc_code *q,struct quirc_data *d) {
    if (!quirc_decode(q,d)) return 1;
    quirc_flip(q);
    return !quirc_decode(q,d);
}
#include "recover.h"
/* On soft edges a distorted outer finder corner can spoil the projective
   fit. Re-sample the *same* symbol using the three finder centroids. The
   QR standard separates adjacent finder centers by size - 7 modules.
   The complete payload still has to pass the normal QR decoder. */
static int resample_grid(int i,struct quirc_code *q,struct quirc_data *d,const uint8_t *src) {
    struct quirc_grid *g=&qr->grids[i];
    Point point[3];
    for (int j=0;j<3;j++) point[j]=finder_center(&qr->capstones[g->caps[j]]);
    const double span=q->size-7;
    const Point o=point[1];
    quirc_float_t saved[QUIRC_PERSPECTIVE_PARAMS];
    memcpy(saved,g->c,sizeof saved);
    g->c[0]=(point[2].x-o.x)/span; g->c[1]=(point[0].x-o.x)/span;
    g->c[3]=(point[2].y-o.y)/span; g->c[4]=(point[0].y-o.y)/span;
    g->c[2]=o.x-3.5*(g->c[0]+g->c[1]);
    g->c[5]=o.y-3.5*(g->c[3]+g->c[4]);
    g->c[6]=g->c[7]=0;
    quirc_extract(qr,i,q);
    int ok=decode_grid(q,d);
    if (!ok) gray_grid(q,g->c,src,qw,qh);
    memcpy(g->c,saved,sizeof saved);
    return ok || decode_grid(q,d) || recover(point,q->size,src,q,d);
}
static int square_to(const Point v[4], Matrix m);
/* The image of the centre is the intersection of the diagonals,
   independent of the pose of the tray or the other labels. */
static Point internal_grid_workerThread_x_point_function_result_symbolCenter_pixel(Point parameter_grid_workerThread_owned_point_value_input_center_pixel) {
    Matrix local_grid_workerThread_owned_matrix_value_result_projection_x;
    if (!square_to(internal_tray_workerThread_owned_structPoint_array4_geometry_vertices_px,local_grid_workerThread_owned_matrix_value_result_projection_x))
        return parameter_grid_workerThread_owned_point_value_input_center_pixel;
    double local_grid_workerThread_owned_double_value_state_denominator_x=local_grid_workerThread_owned_matrix_value_result_projection_x[2][0]+local_grid_workerThread_owned_matrix_value_result_projection_x[2][1]+2;
    return (Point){(local_grid_workerThread_owned_matrix_value_result_projection_x[0][0]+local_grid_workerThread_owned_matrix_value_result_projection_x[0][1]+2*local_grid_workerThread_owned_matrix_value_result_projection_x[0][2])/local_grid_workerThread_owned_double_value_state_denominator_x,
                   (local_grid_workerThread_owned_matrix_value_result_projection_x[1][0]+local_grid_workerThread_owned_matrix_value_result_projection_x[1][1]+2*local_grid_workerThread_owned_matrix_value_result_projection_x[1][2])/local_grid_workerThread_owned_double_value_state_denominator_x};
}
static int read_code(const struct quirc_code *q,const struct quirc_data *d,Point *p) {
    if (!d->payload_len) return 0;
    if (memchr(d->payload,0,d->payload_len)) {
        if (d->payload_len<3 || d->payload[0]!='V' || d->payload[2]!=':') return 0;
        /* Propagate a malformed reserved envelope as a conflict, never
           truncate its cabinet identity at the embedded NUL. */
        strcpy(code,"V1:");
        *p=(Point){0};
        return 1;
    }
    label_radius=0.25*hypot((double)q->corners[0].x-q->corners[2].x,
                            (double)q->corners[0].y-q->corners[2].y);
    p->x=p->y=0;
    for (int j=0;j<4;j++) {
        internal_tray_workerThread_owned_structPoint_array4_geometry_vertices_px[j]=(Point){q->corners[j].x,q->corners[j].y};
        p->x += q->corners[j].x * 0.25;
        p->y += q->corners[j].y * 0.25;
    }
    memcpy(code,d->payload,d->payload_len);
    code[d->payload_len]=0;
    return 1;
}
static int decode(int i, Point *p,const uint8_t *src) {
    struct quirc_code q;
    struct quirc_data d;
    quirc_extract(qr,i,&q);
    if (q.size > QUIRC_MAX_GRID_SIZE || q.size < 21) return 0;
    if (!decode_grid(&q,&d) && !resample_grid(i,&q,&d,src)) return 0;
    return read_code(&q,&d,p);
}
int set_marker(int i,double x,double y) {
    if ((unsigned)i>=4 || !*input() || !isfinite(x) || !isfinite(y)) return 0;
    metric[i]=(Point){x,y};
    strcpy(markers[i],input());
    calibrated=0;
    return 1;
}
/* Four outer QR vertices and three independent finder centres per symbol.
   Point order is TL TR BR BL, then TL TR BL. Distances exclude quiet zone. */
static Point internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px[4][7];
static int internal_tray_workerThread_owned_int_array4_size_modules_x[4];
static const char *
internal_tray_workerThread_borrowed_char_functionPtrConst_payload_doorTail_x(const char *parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x) {
    return (!strncmp(parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x, "V1:", 3) ||
            !strncmp(parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x, "V2:", 3)) &&
                   strlen(parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x) > 6 &&
                   parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x[5] == ':'
               ? parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x + 6
               : NULL;
}
int cabinet_version(void) { return calibrated ? internal_tray_workerThread_owned_int_value_version_protocol_x : 0; }
const char *cabinet_id(void) { return calibrated ? internal_tray_workerThread_owned_char_array_identity_door_x : ""; }

static int internal_tray_workerThread_x_int_function_index_doorIndex_x(const char *parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x) {
    if (!internal_tray_workerThread_borrowed_char_functionPtrConst_payload_doorTail_x(parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x))
        return -2;
    for (int local_tray_workerThread_owned_int_value_index_mark_x = 0; local_tray_workerThread_owned_int_value_index_mark_x < 4;
         local_tray_workerThread_owned_int_value_index_mark_x++)
        if (!strncmp(markers[local_tray_workerThread_owned_int_value_index_mark_x], "MOLD|12P_V1|", 12) &&
            !memcmp(parameter_tray_workerThread_borrowed_char_ptrConst_input_text_x + 3, markers[local_tray_workerThread_owned_int_value_index_mark_x] + 12,
                    2))
            return local_tray_workerThread_owned_int_value_index_mark_x;
    return -2;
}

static void internal_tray_workerThread_x_void_function_capture_landmarks_x(int parameter_tray_workerThread_owned_int_value_index_labelId_x,
                                                           const struct quirc_grid *parameter_tray_workerThread_borrowed_structQuircGrid_ptrConst_grid_grid_x,
                                                           unsigned parameter_tray_workerThread_owned_unsignedInt_value_origin_left_px,
                                                           unsigned parameter_tray_workerThread_owned_unsignedInt_value_origin_top_px,
                                                           double parameter_tray_workerThread_owned_double_value_scale_scale_x) {
    internal_tray_workerThread_owned_int_array4_size_modules_x[parameter_tray_workerThread_owned_int_value_index_labelId_x] =
        parameter_tray_workerThread_borrowed_structQuircGrid_ptrConst_grid_grid_x->grid_size;
    for (int local_tray_workerThread_owned_int_value_index_ix_x = 0; local_tray_workerThread_owned_int_value_index_ix_x < 7;
         local_tray_workerThread_owned_int_value_index_ix_x++) {
        Point local_tray_workerThread_owned_structPoint_value_position_item_px;
        if (local_tray_workerThread_owned_int_value_index_ix_x < 4)
            local_tray_workerThread_owned_structPoint_value_position_item_px =
                internal_tray_workerThread_owned_structPoint_array4_geometry_vertices_px[local_tray_workerThread_owned_int_value_index_ix_x];
        else
            local_tray_workerThread_owned_structPoint_value_position_item_px =
                finder_center(&qr->capstones[parameter_tray_workerThread_borrowed_structQuircGrid_ptrConst_grid_grid_x
                                                 ->caps[(local_tray_workerThread_owned_int_value_index_ix_x - 3) % 3]]);
        internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px
            [parameter_tray_workerThread_owned_int_value_index_labelId_x][local_tray_workerThread_owned_int_value_index_ix_x] =
                (Point){parameter_tray_workerThread_owned_unsignedInt_value_origin_left_px +
                            parameter_tray_workerThread_owned_double_value_scale_scale_x * local_tray_workerThread_owned_structPoint_value_position_item_px.x,
                        parameter_tray_workerThread_owned_unsignedInt_value_origin_top_px +
                            parameter_tray_workerThread_owned_double_value_scale_scale_x * local_tray_workerThread_owned_structPoint_value_position_item_px.y};
    }
}

static int anchor(const char *s) {
    if (s[0]=='V' && s[1]>='0' && s[1]<='9' && s[1+strspn(s+1,"0123456789")]==':') return internal_tray_workerThread_x_int_function_index_doorIndex_x(s);
    for (int i=0;i<4;i++) {
        const char *a=markers[i], *b=s;
        while (*a && (*a==*b || (*a=='|' && *b==':'))) {a++;b++;}
        if (!*a && !*b) return i;
    }
    return !strncmp(s,"MOLD|",5) || !strncmp(s,"MOLD:",5) ? -2 : -1;
}
/* Exact integer tiles need no interpolation and no second gray buffer. */
static void extract(uint8_t *dest, unsigned ox, unsigned oy, double step) {
    if (step==1) {
        for (int y=0;y<qh;y++) memcpy(dest+y*qw,gray+(oy+y)*width+ox,qw);
        return;
    }
    /* Axis-aligned scaling has the same source columns on every row.
       Keep the exact binary64 fractions and horizontal-first rounding. */
    unsigned col[MAX_SAMPLING_SIDE];
    double frac[MAX_SAMPLING_SIDE];
    int end=0;
    for (;end<qw;end++) {
        double u=ox+end*step;
        if (!(u<width-1)) break;
        col[end]=(unsigned)u;
        frac[end]=u-col[end];
    }
    for (int y=0;y<qh;y++) {
        uint8_t *row=dest+y*qw;
        double v=oy+y*step;
        if (!(v<height-1)) {
            memset(row,255,(qh-y)*qw);
            return;
        }
        unsigned j=(unsigned)v;
        const uint8_t *src=gray+j*width;
        v-=j;
        int x=0;
#ifdef __wasm_simd128__
        for (;x+2<=end;x+=2) {
            v128_t result=blend2(src+col[x],src+col[x+1],width,
                                 wasm_v128_load(frac+x),wasm_f64x2_splat(v));
            row[x]=wasm_u8x16_extract_lane(result,0);
            row[x+1]=wasm_u8x16_extract_lane(result,8);
        }
#endif
        for (;x<end;x++) {
            const uint8_t *p=src+col[x];
            double a=p[0]+frac[x]*(p[1]-p[0]);
            double b=p[width]+frac[x]*(p[width+1]-p[width]);
            row[x]=(uint8_t)(a+v*(b-a)+0.5);
        }
        if (end<qw) memset(row+end,255,qw-end);
    }
}
static void internal_tray_workerThread_x_void_function_accept_recordMark_x(
    const struct quirc_grid *parameter_tray_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x,
    Point parameter_tray_workerThread_owned_structPoint_value_center_p_px, unsigned *parameter_tray_workerThread_borrowed_unsignedInt_ptr_seen_seen_x,
    unsigned parameter_tray_workerThread_owned_unsignedInt_value_offset_ox_px, unsigned parameter_tray_workerThread_owned_unsignedInt_value_offset_oy_px,
    double parameter_tray_workerThread_owned_double_value_scale_k_x) {
    int local_tray_workerThread_owned_int_value_index_id_x = anchor(code);
    if (local_tray_workerThread_owned_int_value_index_id_x == -1) {
        parameter_tray_workerThread_owned_structPoint_value_center_p_px=internal_grid_workerThread_x_point_function_result_symbolCenter_pixel(parameter_tray_workerThread_owned_structPoint_value_center_p_px);
        internal_tray_workerThread_x_void_function_result_matchDevice_x((Detection){
            parameter_tray_workerThread_owned_structPoint_value_center_p_px.x*parameter_tray_workerThread_owned_double_value_scale_k_x+parameter_tray_workerThread_owned_unsignedInt_value_offset_ox_px,
            parameter_tray_workerThread_owned_structPoint_value_center_p_px.y*parameter_tray_workerThread_owned_double_value_scale_k_x+parameter_tray_workerThread_owned_unsignedInt_value_offset_oy_px,
            label_radius*parameter_tray_workerThread_owned_double_value_scale_k_x});
        return;
    }
    unsigned local_tray_workerThread_owned_unsignedInt_value_bit_flag_x = corner_flag(local_tray_workerThread_owned_int_value_index_id_x);
    const char *local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x =
        internal_tray_workerThread_borrowed_char_functionPtrConst_payload_doorTail_x(code);
    if (!local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x)
        local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x = "";
    int local_tray_workerThread_owned_int_value_version_protocol_x = *local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x ? code[1] - '0' : 0;
    if (local_tray_workerThread_owned_unsignedInt_value_bit_flag_x && count &&
        (internal_tray_workerThread_owned_int_value_version_protocol_x != local_tray_workerThread_owned_int_value_version_protocol_x ||
         strcmp(internal_tray_workerThread_owned_char_array_identity_door_x, local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x))) {
        fatal = -2;
        issue = -4;
        return;
    }
    if (!count) {
        internal_tray_workerThread_owned_int_value_version_protocol_x = local_tray_workerThread_owned_int_value_version_protocol_x;
        strcpy(internal_tray_workerThread_owned_char_array_identity_door_x, local_tray_workerThread_borrowed_char_ptrConst_id_tailId_x);
    }
    if (!local_tray_workerThread_owned_unsignedInt_value_bit_flag_x ||
        (*parameter_tray_workerThread_borrowed_unsignedInt_ptr_seen_seen_x & local_tray_workerThread_owned_unsignedInt_value_bit_flag_x)) {
        fatal = -2;
        issue = local_tray_workerThread_owned_int_value_index_id_x;
        return;
    }
    *parameter_tray_workerThread_borrowed_unsignedInt_ptr_seen_seen_x |= local_tray_workerThread_owned_unsignedInt_value_bit_flag_x;
    parameter_tray_workerThread_owned_structPoint_value_center_p_px.x =
        parameter_tray_workerThread_owned_structPoint_value_center_p_px.x * parameter_tray_workerThread_owned_double_value_scale_k_x +
        parameter_tray_workerThread_owned_unsignedInt_value_offset_ox_px;
    parameter_tray_workerThread_owned_structPoint_value_center_p_px.y =
        parameter_tray_workerThread_owned_structPoint_value_center_p_px.y * parameter_tray_workerThread_owned_double_value_scale_k_x +
        parameter_tray_workerThread_owned_unsignedInt_value_offset_oy_px;
    if (count & local_tray_workerThread_owned_unsignedInt_value_bit_flag_x) {
        if (hypot(parameter_tray_workerThread_owned_structPoint_value_center_p_px.x - corner[local_tray_workerThread_owned_int_value_index_id_x].x,
                  parameter_tray_workerThread_owned_structPoint_value_center_p_px.y - corner[local_tray_workerThread_owned_int_value_index_id_x].y) >
            fmax(width, height) * 0.01) {
            fatal = -2;
            issue = local_tray_workerThread_owned_int_value_index_id_x;
        }
    } else {
        corner[local_tray_workerThread_owned_int_value_index_id_x] = parameter_tray_workerThread_owned_structPoint_value_center_p_px;
        if (*internal_tray_workerThread_owned_char_array_identity_door_x || !strncmp(markers[0],"MOLD|12P_V1|",12))
            internal_tray_workerThread_x_void_function_capture_landmarks_x(
                local_tray_workerThread_owned_int_value_index_id_x, parameter_tray_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x,
                parameter_tray_workerThread_owned_unsignedInt_value_offset_ox_px, parameter_tray_workerThread_owned_unsignedInt_value_offset_oy_px,
                parameter_tray_workerThread_owned_double_value_scale_k_x);
        markers_seen[local_tray_workerThread_owned_int_value_index_id_x] =
            (Detection){parameter_tray_workerThread_owned_structPoint_value_center_p_px.x, parameter_tray_workerThread_owned_structPoint_value_center_p_px.y,
                        label_radius * parameter_tray_workerThread_owned_double_value_scale_k_x};
        count |= local_tray_workerThread_owned_unsignedInt_value_bit_flag_x;
    }
}
static void scan_markers(uint8_t *buf, enum filter attempt, unsigned ox, unsigned oy, double k) {
    if (attempt == ORIGINAL)
        quirc_end(qr);
    else {
        local_filter(buf, attempt == UNBIASED ? 20 : attempt == LOCAL ? 12 : 8, attempt);
        quirc_end_binary(qr);
    }
    unsigned seen = 0;
    uint8_t local_tray_workerThread_owned_uint8T_array_mask_taken_x[QUIRC_MAX_CAPSTONES] = {0};
    for (int i = 0; i < quirc_count(qr); i++) {
        Point p;
        if (!decode(i, &p, attempt == ORIGINAL ? buf : work))
            continue;
        for (int local_tray_workerThread_owned_int_value_index_z_x = 0; local_tray_workerThread_owned_int_value_index_z_x < 3;
             local_tray_workerThread_owned_int_value_index_z_x++)
            local_tray_workerThread_owned_uint8T_array_mask_taken_x[qr->grids[i].caps[local_tray_workerThread_owned_int_value_index_z_x]] = 1;
        internal_tray_workerThread_x_void_function_accept_recordMark_x(&qr->grids[i], p, &seen, ox, oy, k);
        if (fatal)
            return;
    }
    /* Retry unused, actually detected finders only in local_tray_workerThread_owned_int_value_index_a_x local crop.
       A fitted QR must decode and pass the same identity checks. */
    if (qr->finder_span || attempt != LOCAL)
        return;
    Finder local_tray_workerThread_owned_structFinder_array_geometry_rims_x[QUIRC_MAX_CAPSTONES];
    for (int local_tray_workerThread_owned_int_value_index_a_x = 0; local_tray_workerThread_owned_int_value_index_a_x < qr->num_capstones;
         local_tray_workerThread_owned_int_value_index_a_x++)
        if (!local_tray_workerThread_owned_uint8T_array_mask_taken_x[local_tray_workerThread_owned_int_value_index_a_x])
            local_tray_workerThread_owned_structFinder_array_geometry_rims_x[local_tray_workerThread_owned_int_value_index_a_x] =
                measured_finder(&qr->capstones[local_tray_workerThread_owned_int_value_index_a_x]);
    for (int local_tray_workerThread_owned_int_value_index_a_x = 0; local_tray_workerThread_owned_int_value_index_a_x < qr->num_capstones;
         local_tray_workerThread_owned_int_value_index_a_x++) {
        for (int local_tray_workerThread_owned_int_value_index_b_x = 0;
             local_tray_workerThread_owned_int_value_index_b_x < qr->num_capstones &&
             !local_tray_workerThread_owned_uint8T_array_mask_taken_x[local_tray_workerThread_owned_int_value_index_a_x];
             local_tray_workerThread_owned_int_value_index_b_x++) {
            if (local_tray_workerThread_owned_int_value_index_a_x == local_tray_workerThread_owned_int_value_index_b_x ||
                local_tray_workerThread_owned_uint8T_array_mask_taken_x[local_tray_workerThread_owned_int_value_index_b_x])
                continue;
            struct quirc_code local_tray_workerThread_owned_structQuircCode_value_qr_symbol_x;
            struct quirc_data local_tray_workerThread_owned_structQuircData_value_qr_details_x;
            struct quirc_grid local_tray_workerThread_owned_structQuircGrid_value_grid_candidate_x;
            Point local_tray_workerThread_owned_structPoint_value_center_location_px;
            if (match_finders(local_tray_workerThread_owned_structFinder_array_geometry_rims_x, local_tray_workerThread_owned_uint8T_array_mask_taken_x,
                              local_tray_workerThread_owned_int_value_index_a_x, local_tray_workerThread_owned_int_value_index_b_x,
                              &local_tray_workerThread_owned_structQuircCode_value_qr_symbol_x, &local_tray_workerThread_owned_structQuircData_value_qr_details_x,
                              &local_tray_workerThread_owned_structQuircGrid_value_grid_candidate_x) &&
                read_code(&local_tray_workerThread_owned_structQuircCode_value_qr_symbol_x, &local_tray_workerThread_owned_structQuircData_value_qr_details_x,
                          &local_tray_workerThread_owned_structPoint_value_center_location_px)) {
                internal_tray_workerThread_x_void_function_accept_recordMark_x(&local_tray_workerThread_owned_structQuircGrid_value_grid_candidate_x,
                                                               local_tray_workerThread_owned_structPoint_value_center_location_px, &seen, ox, oy,
                                                               k);
                if (fatal)
                    return;
            }
        }
    }
}
static void find(enum filter attempt, int maxside, int split) {
    unsigned w=width,rows=height,ox=0,oy=0;
    if (split>=0) {
        w=width-width*0.40; rows=height-height*0.40;
        if (split&1) ox=width-w;
        if (split&2) oy=height-rows;
    }
    double k=fmax(1,fmax(w,rows)/maxside);
    int dw=w/k, dh=rows/k;
    uint8_t *buf=prepare(dw,dh,attempt);
    if (!buf) {fatal=-3;return;}
    /* The second threshold reuses the immediately preceding source.
       prepare() begins a fresh detection at the same dimensions. */
    if (attempt!=UNBIASED && attempt!=LOW_CONTRAST) {
        extract(attempt==LOCAL?work:buf,ox,oy,k);
        if (attempt==FILTERED) denoise(buf);
    }
    scan_markers(buf,attempt,ox,oy,k);
}
static inline Point minus(Point a, Point b) { return (Point){a.x-b.x,a.y-b.y}; }
static inline double cross(Point a, Point b) { return a.x*b.y-a.y*b.x; }

/* Project the unit square onto the ordered fiducial quadrilateral. */
static int square_to(const Point v[4], Matrix m) {
    for (int i=0;i<4;i++) {
        Point b=v[(i+1)%4];
        if (!(cross(minus(b,v[i]),minus(v[(i+2)%4],b))>0)) return 0;
    }
    Point u=minus(v[1],v[2]), w=minus(v[3],v[2]);
    Point d=minus(minus(v[0],v[1]),w);
    double det=cross(u,w);
    double g=cross(d,w)/det, h=cross(u,d)/det;
    m[0][0]=v[1].x*(1+g)-v[0].x; m[0][1]=v[3].x*(1+h)-v[0].x; m[0][2]=v[0].x;
    m[1][0]=v[1].y*(1+g)-v[0].y; m[1][1]=v[3].y*(1+h)-v[0].y; m[1][2]=v[0].y;
    m[2][0]=g; m[2][1]=h; m[2][2]=1;
    return 1;
}
static int calibrate(void) {
    Matrix a, b;
    /* With three identities the affine completion seeds the local axes only.
       It is never added to count, detections or landmark correspondences. */
    Point local_tray_workerThread_owned_structPoint_array4_position_seed_px[4];
    memcpy(local_tray_workerThread_owned_structPoint_array4_position_seed_px, corner, sizeof local_tray_workerThread_owned_structPoint_array4_position_seed_px);
    if (count != 15) {
        int local_tray_workerThread_owned_int_value_index_missing_x = __builtin_ctz(15u ^ count);
        Point local_tray_workerThread_owned_structPoint_value_position_rowDelta_px = minus(
            corner[local_tray_workerThread_owned_int_value_index_missing_x ^ 1], corner[local_tray_workerThread_owned_int_value_index_missing_x ^ 2]);
        local_tray_workerThread_owned_structPoint_array4_position_seed_px[local_tray_workerThread_owned_int_value_index_missing_x] = (Point){
            corner[local_tray_workerThread_owned_int_value_index_missing_x ^ 3].x + local_tray_workerThread_owned_structPoint_value_position_rowDelta_px.x,
            corner[local_tray_workerThread_owned_int_value_index_missing_x ^ 3].y + local_tray_workerThread_owned_structPoint_value_position_rowDelta_px.y};
    }
    if (!square_to(metric, a) || !square_to(local_tray_workerThread_owned_structPoint_array4_position_seed_px, b))
        return 0;
    /* B * adj(A). The common scale cancels at homogeneous division. */
    for (int i=0;i<3;i++) for (int j=0;j<3;j++) {
        int u=(j+1)%3,v=(j+2)%3;
        double t=0;
        for (int k=0;k<3;k++){
            int x=(k+1)%3,y=(k+2)%3;
            t+=b[i][k]*(a[u][x]*a[v][y]-a[u][y]*a[v][x]);
        }
        project[i][j]=t;
    }
    return 1;
}
static inline double affine(const double *a,double x,double y){
    return x*a[0]+y*a[1]+a[2];
}
static inline Point map(double x, double y) {
    double z=affine(project[2],x,y);
    if(z==0) return (Point){-1,-1};
    return (Point){affine(project[0],x,y)/z,affine(project[1],x,y)/z};
}
#include "tray.h"
/* Preserve weak finder rims before bilinear magnification. Apply the
   symmetric four-neighbour Laplacian in sensor pixels, never in mm.
   The numerator ranges from -1018 to 2042 before clipping. */
static inline int internal_roi_workerThread_x_int_function_luma_edge_x(const uint8_t *parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px) {
    int local_roi_workerThread_owned_int_value_luma_v_x =
        (8*parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px[0]
         - parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px[-1] - parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px[1]
         - parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px[-(int)width] - parameter_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px[width]+2)/4;
    return local_roi_workerThread_owned_int_value_luma_v_x<0 ? 0 :
           local_roi_workerThread_owned_int_value_luma_v_x>255 ? 255 : local_roi_workerThread_owned_int_value_luma_v_x;
}

static inline uint8_t internal_roi_workerThread_x_uint8T_function_luma_detail_x(Point parameter_roi_workerThread_owned_structPoint_value_position_p_px) {
    double local_roi_workerThread_owned_double_value_position_x_px=parameter_roi_workerThread_owned_structPoint_value_position_p_px.x-source_x;
    double local_roi_workerThread_owned_double_value_position_y_px=parameter_roi_workerThread_owned_structPoint_value_position_p_px.y-source_y;
    if (!(local_roi_workerThread_owned_double_value_position_x_px>=1 && local_roi_workerThread_owned_double_value_position_x_px<width-2. &&
          local_roi_workerThread_owned_double_value_position_y_px>=1 && local_roi_workerThread_owned_double_value_position_y_px<height-2.))
        return sample(local_roi_workerThread_owned_double_value_position_x_px,local_roi_workerThread_owned_double_value_position_y_px);
    const uint8_t *local_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px=gray+(unsigned)local_roi_workerThread_owned_double_value_position_x_px
        +width*(unsigned)local_roi_workerThread_owned_double_value_position_y_px;
    local_roi_workerThread_owned_double_value_position_x_px-=(unsigned)local_roi_workerThread_owned_double_value_position_x_px;
    local_roi_workerThread_owned_double_value_position_y_px-=(unsigned)local_roi_workerThread_owned_double_value_position_y_px;
    double local_roi_workerThread_owned_double_array2_luma_row_x[2];
    for (unsigned local_roi_workerThread_owned_unsignedInt_value_index_i_x=0;local_roi_workerThread_owned_unsignedInt_value_index_i_x<2;local_roi_workerThread_owned_unsignedInt_value_index_i_x++) {
        const uint8_t *local_roi_workerThread_borrowed_uint8T_ptrConst_source_row_px=
            local_roi_workerThread_borrowed_uint8T_ptrConst_source_p_px+width*local_roi_workerThread_owned_unsignedInt_value_index_i_x;
        int local_roi_workerThread_owned_int_value_luma_a_x=internal_roi_workerThread_x_int_function_luma_edge_x(local_roi_workerThread_borrowed_uint8T_ptrConst_source_row_px);
        int local_roi_workerThread_owned_int_value_luma_b_x=internal_roi_workerThread_x_int_function_luma_edge_x(local_roi_workerThread_borrowed_uint8T_ptrConst_source_row_px+1);
        local_roi_workerThread_owned_double_array2_luma_row_x[local_roi_workerThread_owned_unsignedInt_value_index_i_x]=local_roi_workerThread_owned_int_value_luma_a_x+
            local_roi_workerThread_owned_double_value_position_x_px*(local_roi_workerThread_owned_int_value_luma_b_x-local_roi_workerThread_owned_int_value_luma_a_x);
    }
    return (uint8_t)(local_roi_workerThread_owned_double_array2_luma_row_x[0]+local_roi_workerThread_owned_double_value_position_y_px*
        (local_roi_workerThread_owned_double_array2_luma_row_x[1]-local_roi_workerThread_owned_double_array2_luma_row_x[0])+.5);
}

/* Project each scanline directly into an 8-bit gray ROI. */
static inline void internal_roi_workerThread_x_void_function_project_rectify_x(uint8_t *dest,double cx,double cy,double density,int parameter_roi_workerThread_owned_int_value_mode_detail_x) {
    double u[MAX_SAMPLING_SIDE];
    for (int x=0;x<qw;x++) u[x]=cx+(x-qw*0.5)/density;
    for (int y=0;y<qh;y++) {
        double v=cy+(y-qh*0.5)/density;
        int x=0;
#ifdef __wasm_simd128__
        if (!parameter_roi_workerThread_owned_int_value_mode_detail_x) for (;x+2<=qw;x+=2) {
            v128_t col=wasm_v128_load(u+x);
            v128_t z=affine2(project[2],col,v);
            /* Map either signed zero to NaN. Ordered comparisons in
               sample2 reject the singular lane before either gather. */
            z=wasm_v128_or(z,wasm_f64x2_eq(z,wasm_f64x2_splat(0)));
            v128_t sx=wasm_f64x2_div(affine2(project[0],col,v),z);
            v128_t sy=wasm_f64x2_div(affine2(project[1],col,v),z);
            /* Translate after division. Subtracting an integer within a
               valid sample coordinate preserves its binary64 fraction. */
            sample2(dest+y*qw+x,gray,width,height,
                    wasm_f64x2_sub(sx,wasm_f64x2_splat(source_x)),
                    wasm_f64x2_sub(sy,wasm_f64x2_splat(source_y)));
        }
#endif
        for (;x<qw;x++) {
            Point p=map(u[x],v);
            dest[y*qw+x]=parameter_roi_workerThread_owned_int_value_mode_detail_x ? internal_roi_workerThread_x_uint8T_function_luma_detail_x(p) : sample(p.x-source_x,p.y-source_y);
        }
    }
}
static void rectify(uint8_t *dest,double cx,double cy,double density) {
    internal_roi_workerThread_x_void_function_project_rectify_x(dest,cx,cy,density,0);
}
int focus(void) {
    if (!gray || loaded!=height) return 0;
    double sum=0, sq=0, n=0;
    for (unsigned y=1;y+1<height;y+=3) {
        unsigned off=y*width;
        for (unsigned x=1;x+1<width;x+=3) {
            unsigned i=off+x;
            int a=4*gray[i]-gray[i-1]-gray[i+1]-gray[i-width]-gray[i+width];
            sq+=(double)a*a; sum+=a; n++;
        }
    }
    return n?(int)(sq/n-(sum/n)*(sum/n)):0;
}
/* The inverted view is independent. A second physical marker with the
   same name must still pass the usual duplicate and identity checks. */
static void internal_candidate_workerThread_x_void_function_result_scanPolarity_x(void) {
    double local_candidate_workerThread_owned_double_value_state_step_pixel=fmax(1.,fmax(width,height)/(count==15?2160:MAX_SAMPLING_SIDE));
    uint8_t *local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel=prepare((int)(width/local_candidate_workerThread_owned_double_value_state_step_pixel),(int)(height/local_candidate_workerThread_owned_double_value_state_step_pixel),1);
    if (!local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel) {fatal=-3;return;}
    extract(work,0,0,local_candidate_workerThread_owned_double_value_state_step_pixel);
    qr->finder_span=40;
    if (count!=15) scan_markers(local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel,file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,0,0,local_candidate_workerThread_owned_double_value_state_step_pixel);
    if (!fatal) {
        internal_hybrid_workerThread_x_void_function_result_invert_x();
        memcpy(quirc_begin(qr,NULL,NULL),work,qw*qh);
        scan_markers(local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel,ORIGINAL,0,0,local_candidate_workerThread_owned_double_value_state_step_pixel);
        if (!fatal && count!=15) scan_markers(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,0,0,local_candidate_workerThread_owned_double_value_state_step_pixel);
    }
    qr->finder_span=0;
}

#include "motion.h"
/* Pass numbers start at zero. A zero result requests the next pass.
   Keep all overlapping tiles and rechecks even after finding four tags. */
int locate_step(unsigned pass) {
    static const struct { int side; enum filter kind; int tile; } checks[]={
        {MAX_SAMPLING_SIDE,ORIGINAL,0},{MAX_SAMPLING_SIDE,ORIGINAL,1},
        {MAX_SAMPLING_SIDE,ORIGINAL,2},{MAX_SAMPLING_SIDE,ORIGINAL,3},
        {1750,ORIGINAL,-1},{2160,LOCAL,-1},{2160,UNBIASED,-1},
        {1920,ORIGINAL,-1},{960,ORIGINAL,-1},{1280,ORIGINAL,-1},
        {1536,LOCAL,-1},{1536,UNBIASED,-1},{2560,FILTERED,-1},{2560,LOW_CONTRAST,-1},
        {1800,FILTERED,0},{1800,FILTERED,1},{1800,FILTERED,2},{1800,FILTERED,3}
    };
    if (!pass) {
        internal_candidate_workerThread_x_void_function_result_clear_x();
        internal_assist_workerThread_x_void_function_result_clear_x();
        count=fatal=calibrated=0;
        issue=-1;
        internal_tray_workerThread_owned_int_value_version_protocol_x=0;
        *internal_tray_workerThread_owned_char_array_identity_door_x=0;
    }
    unsigned first=width>1750 || height>1750 ? 0 : 4;
    if (!gray || loaded!=height || pass>=sizeof checks/sizeof *checks-first) return -3;
    unsigned i=first+pass;
    /* Full-frame passes at native resolution with the same filter
       read identical pixels. Skip only exact repeats. */
    if (checks[i].tile<0 && width<=checks[i].side && height<=checks[i].side)
        for (unsigned j=first;j<i;j++)
            if (checks[j].tile<0 && checks[i].kind==checks[j].kind &&
                width<=checks[j].side && height<=checks[j].side) return 0;
    qr->finder_span=40;
    find(checks[i].kind,checks[i].side,checks[i].tile);
    if (!fatal && i+1<sizeof checks/sizeof *checks) return 0;
    qr->finder_span=0;
    if (fatal) return fatal;
    internal_candidate_workerThread_x_void_function_result_scanPolarity_x();
    if (internal_motion_workerThread_owned_double_array57_state_projection_x[8]) internal_motion_workerThread_x_void_function_result_search_x();
    if (fatal) return fatal;
    if (*internal_tray_workerThread_owned_char_array_identity_door_x && __builtin_popcount(count)<3) {
        internal_tray_workerThread_x_void_function_search_searchNeighbours_x();
        if(fatal) return fatal;
    }
    /* Subpixel finder edges on small frames can merge in a binary scan.
       Retry at twice the sampling density, mapping observations back
       to the original frame before the usual calibration checks. */
    if (__builtin_popcount(count)<3 && width<=MAX_SAMPLING_SIDE/2 && height<=MAX_SAMPLING_SIDE/2) {
        uint8_t *local_tray_workerThread_borrowed_uint8T_ptr_inputOutput_enlarged_pixel=prepare(width*2,height*2,1);
        if (!local_tray_workerThread_borrowed_uint8T_ptr_inputOutput_enlarged_pixel) return -3;
        extract(work,0,0,.5);
        qr->finder_span=40;
        scan_markers(local_tray_workerThread_borrowed_uint8T_ptr_inputOutput_enlarged_pixel,LOCAL,0,0,.5);
        qr->finder_span=0;
        if (fatal) return fatal;
    }
    if (__builtin_popcount(count)<3) {
        internal_candidate_workerThread_x_void_function_result_detect_x(1);
        if (fatal) return fatal;
    }
    int local_tray_workerThread_owned_int_value_state_resultFit_x=internal_tray_workerThread_x_int_function_state_calibrateTray_x();
    if(fatal) return fatal;
    if(local_tray_workerThread_owned_int_value_state_resultFit_x<0) return -1;
    calibrated=local_tray_workerThread_owned_int_value_state_resultFit_x;
    if(!calibrated)issue=-3;
    return calibrated?1:-2;
}
/* Raw identity is needed before allowing cross-frame continuation.
   Keep the existing cabinet accessors restricted to calibrated frames. */
const char *observed_cabinet(void) { return internal_tray_workerThread_owned_char_array_identity_door_x; }
int observed_version(void) { return internal_tray_workerThread_owned_int_value_version_protocol_x; }
int slot_resume(void) {
    if (!gray || fatal || issue!=-1 || __builtin_popcount(count)>=3) return 0;
    Point local_tray_workerThread_owned_point_array4_result_corner_pixel[4];
    Matrix local_tray_workerThread_owned_matrix_value_result_orientation_x;
    for(int local_tray_workerThread_owned_int_value_index_corner_x=0;local_tray_workerThread_owned_int_value_index_corner_x<4;local_tray_workerThread_owned_int_value_index_corner_x++) {
        Point local_tray_workerThread_owned_point_value_input_position_millimeter=metric[local_tray_workerThread_owned_int_value_index_corner_x];
        local_tray_workerThread_owned_point_array4_result_corner_pixel[local_tray_workerThread_owned_int_value_index_corner_x]=map(
            local_tray_workerThread_owned_point_value_input_position_millimeter.x,local_tray_workerThread_owned_point_value_input_position_millimeter.y);
    }
    calibrated=square_to(local_tray_workerThread_owned_point_array4_result_corner_pixel,local_tray_workerThread_owned_matrix_value_result_orientation_x);
    return calibrated;
}
int locate(void) {
    unsigned pass=0;
    int rc;
    do { rc=locate_step(pass++); } while (!rc);
    return rc;
}
static char payload[QUIRC_MAX_PAYLOAD+1];
static Point prior_center;
static double prior_radius;
static int unresolved;
static int internal_roi_workerThread_owned_int_value_flag_extraFinders_x;

/* All successful observations must refer to a single label. Keep centres in
   common coordinates (mm for slots, source pixels for a close-up). */
#include "volume.h"
#include "candidate.h"
static void observe(Point p,int *seen,double scale,double half_w,double half_h,
                    double parameter_roi_workerThread_owned_double_value_offset_phase_px, const Point *parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel) {
    int local_tray_workerThread_owned_int_value_state_identified_x = anchor(code);
    if (local_tray_workerThread_owned_int_value_state_identified_x != -1 &&
        !(internal_tray_workerThread_owned_int_value_state_closeUp_x && local_tray_workerThread_owned_int_value_state_identified_x >= 0 &&
          internal_tray_workerThread_borrowed_char_functionPtrConst_payload_doorTail_x(code)))
        return;
    p=internal_grid_workerThread_x_point_function_result_symbolCenter_pixel(p);
    Detection hit={p.x*scale,p.y*scale,label_radius*scale};
    if (parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel) {
        hit.x+=parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel->x;
        hit.y+=parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel->y;
        if (internal_tray_workerThread_owned_int_value_state_closeUp_x) {
            p=(Point){hit.x-width*.5,hit.y-height*.5};
        } else {
            Point local_candidate_workerThread_owned_point_value_result_center_millimeter=internal_candidate_workerThread_x_point_function_result_unproject_millimeter((Point){hit.x,hit.y});
            Point local_candidate_workerThread_owned_point_value_result_edge_millimeter=internal_candidate_workerThread_x_point_function_result_unproject_millimeter((Point){hit.x+hit.radius,hit.y});
            p=minus(local_candidate_workerThread_owned_point_value_result_center_millimeter,internal_volume_workerThread_owned_point_value_state_origin_x);
            hit.radius=hypot(local_candidate_workerThread_owned_point_value_result_center_millimeter.x-local_candidate_workerThread_owned_point_value_result_edge_millimeter.x,local_candidate_workerThread_owned_point_value_result_center_millimeter.y-local_candidate_workerThread_owned_point_value_result_edge_millimeter.y);
            if (!(hit.radius>0 && isfinite(hit.radius))) return;
        }
    } else {
        p.x=(p.x+parameter_roi_workerThread_owned_double_value_offset_phase_px-qw*0.5)*scale;
        p.y=(p.y+parameter_roi_workerThread_owned_double_value_offset_phase_px-qh*0.5)*scale;
    }
    /* The additional border is decoding context, never assignable area. */
    if (!internal_volume_workerThread_x_int_function_result_unique_x(p,half_w,half_h)) return;
    double distance=hypot(p.x-prior_center.x,p.y-prior_center.y);
    if (distinct_observation(*payload,*seen,!strcmp(payload,code),
                             distance<=fmin(prior_radius,hit.radius))) {
        ambiguity=1;
        payload[0]=0;
        return;
    }
    prior_center=p;
    prior_radius=hit.radius;
    observed=hit;
    *seen=1;
    strcpy(payload,code);
}
static void read_area(uint8_t *buf, enum filter kind, double scale, double half_w, double half_h,
                     double parameter_roi_workerThread_owned_double_value_offset_phase_px, const Point *parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel) {
    if (kind!=ORIGINAL) {
        local_filter(buf,20,kind);
        quirc_end_binary(qr);
    } else {
        if (buf!=qr->image) memcpy(qr->image,buf,qw*qh);
        quirc_end(qr);
    }
    uint8_t used[QUIRC_MAX_CAPSTONES]={0};
    int seen=0;
    for (int i=0;i<quirc_count(qr);i++) {
        Point p;
        if (!decode(i,&p,kind==ORIGINAL?buf:work)) {unresolved=1;continue;}
        for (int j=0;j<3;j++) used[qr->grids[i].caps[j]]=1;
        observe(p,&seen,scale,half_w,half_h,parameter_roi_workerThread_owned_double_value_offset_phase_px,parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel);
        if (ambiguity) return;
    }
    /* A single QR has three finder patterns. Extra candidates warrant
       an independent detail check even if a first code was readable. */
    if (qr->num_capstones>3) internal_roi_workerThread_owned_int_value_flag_extraFinders_x=1;
    /* A recovered symbol participates in the same per-pass conflict
       checks. Never reuse the finders of a decoded symbol. */
    Finder finders[QUIRC_MAX_CAPSTONES];
    for (int i=0;i<qr->num_capstones;i++)
        if (!used[i]) finders[i]=measured_finder(&qr->capstones[i]);
    if (!parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel && !*payload && internal_candidate_workerThread_owned_int_value_count_support_element<3)
        internal_candidate_workerThread_x_void_function_result_collect_x(finders,used,scale,parameter_roi_workerThread_owned_double_value_offset_phase_px,half_w,half_h);
    for (int i=0;i<qr->num_capstones;i++) {
        for (int j=0;j<qr->num_capstones && !used[i];j++) {
            if (i==j || used[j]) continue;
            struct quirc_code q;
            struct quirc_data d;
            Point p;
            if (match_finders(finders,used,i,j,&q,&d,NULL) && read_code(&q,&d,&p)) {
                observe(p,&seen,scale,half_w,half_h,parameter_roi_workerThread_owned_double_value_offset_phase_px,parameter_candidate_workerThread_borrowed_point_ptrConst_input_origin_pixel);
                if (ambiguity) return;
            }
        }
    }
}
const unsigned *slot_band(double,double,double,double);
#include "enhance.h"
/* Measurements from all slot passes use the same reference plane. */
static void internal_candidate_workerThread_x_void_function_result_store_x(double parameter_candidate_workerThread_owned_double_value_input_horizontal_millimeter,double parameter_candidate_workerThread_owned_double_value_input_vertical_millimeter) {
    double local_candidate_workerThread_owned_double_value_state_horizontal_millimeter=parameter_candidate_workerThread_owned_double_value_input_horizontal_millimeter+prior_center.x, local_candidate_workerThread_owned_double_value_state_vertical_millimeter=parameter_candidate_workerThread_owned_double_value_input_vertical_millimeter+prior_center.y;
    Point local_candidate_workerThread_owned_point_value_result_center_pixel=map(local_candidate_workerThread_owned_double_value_state_horizontal_millimeter,local_candidate_workerThread_owned_double_value_state_vertical_millimeter), local_candidate_workerThread_owned_point_value_state_edge_pixel=map(local_candidate_workerThread_owned_double_value_state_horizontal_millimeter+prior_radius,local_candidate_workerThread_owned_double_value_state_vertical_millimeter);
    observed=(Detection){local_candidate_workerThread_owned_point_value_result_center_pixel.x,local_candidate_workerThread_owned_point_value_result_center_pixel.y,hypot(local_candidate_workerThread_owned_point_value_state_edge_pixel.x-local_candidate_workerThread_owned_point_value_result_center_pixel.x,local_candidate_workerThread_owned_point_value_state_edge_pixel.y-local_candidate_workerThread_owned_point_value_result_center_pixel.y)};
}

#include "assist.h"
static void start_area(void) {
    payload[0]=ambiguity=unresolved=0;
    internal_roi_workerThread_owned_int_value_flag_extraFinders_x=0;
}
static const double pitches[]={8.,16.,12.};
const char *read_slot(int slot,double cx,double cy,double ww,double hh) {
    internal_assist_workerThread_x_void_function_result_clear_x();
    internal_candidate_workerThread_x_void_function_result_clear_x();
    if (!calibrated || slot<0 || slot>12) return NULL;
    if (!(ww>0 && hh>0 && isfinite(ww) && isfinite(hh))) return NULL;
    double half_w=ww*0.5,half_h=hh*0.5;
    internal_volume_workerThread_x_void_function_result_extent_x(cx,cy,&ww,&hh);
    internal_tray_workerThread_owned_int_value_state_closeUp_x=0;
    start_area();
    /* The enclosing image changes histogram thresholds and finder
       grouping. Recover missed labels on the original sampling window,
       retaining the same ray and conflict tests in both passes. */
    for (int local_volume_workerThread_owned_int_value_index_pass_x=0;
         local_volume_workerThread_owned_int_value_index_pass_x<2 && !ambiguity && !*payload;
         local_volume_workerThread_owned_int_value_index_pass_x++) {
        if (local_volume_workerThread_owned_int_value_index_pass_x) {
            if (ww==2.3*half_w && hh==2.3*half_h) break;
            ww=2.3*half_w;
            hh=2.3*half_h;
        }
        /* A dim second label can be visible only in the detail passes. Every
           active slot needs all scales until a conflict is established. */
        for (size_t a=0;a<sizeof pitches/sizeof *pitches && !ambiguity;a++) {
            double density=fmin(pitches[a],MAX_SAMPLING_SIDE/fmax(ww,hh));
            if (!(density>0)) return NULL;
            int w=lround(ww*density), rows=lround(hh*density);
            uint8_t *buf=prepare(w,rows,1);
            if (!buf) return NULL;
            uint8_t *dest=work;
            /* Always keep the raw observations. Recover weak edges in source
               pixels and retry unread grids midway between samples. The shift
               stays inside the original sampling band and is undone in observe. */
            for (int local_roi_workerThread_owned_int_value_mode_detail_x=0;
                 local_roi_workerThread_owned_int_value_mode_detail_x<3 && !ambiguity;
                 local_roi_workerThread_owned_int_value_mode_detail_x++) {
                if (local_roi_workerThread_owned_int_value_mode_detail_x && *payload &&
                    (a!=2 || local_roi_workerThread_owned_int_value_mode_detail_x!=1 || !internal_roi_workerThread_owned_int_value_flag_extraFinders_x))
                    break;
                double local_roi_workerThread_owned_double_value_offset_phase_px=local_roi_workerThread_owned_int_value_mode_detail_x==2 ? .5 : 0;
                if (local_roi_workerThread_owned_int_value_mode_detail_x==1)
                    internal_roi_workerThread_x_void_function_project_rectify_x(dest,cx,cy,density,1);
                else
                    rectify(dest,cx+local_roi_workerThread_owned_double_value_offset_phase_px/density,
                            cy+local_roi_workerThread_owned_double_value_offset_phase_px/density,density);
                if (!local_roi_workerThread_owned_int_value_mode_detail_x || !*payload) {
                    if (local_roi_workerThread_owned_int_value_mode_detail_x) quirc_begin(qr,NULL,NULL);
                    read_area(dest,ORIGINAL,1/density,half_w,half_h,local_roi_workerThread_owned_double_value_offset_phase_px,NULL);
                    /* At the coarsest density a full 41-pixel window spans several
                       modules. A second, faint symbol can survive only without bias. */
                    if (!ambiguity)
                        read_area(quirc_begin(qr,NULL,NULL),a?LOCAL:UNBIASED,1/density,half_w,half_h,local_roi_workerThread_owned_double_value_offset_phase_px,NULL);
                    if (!ambiguity && !a)
                        read_area(quirc_begin(qr,NULL,NULL),LOCAL,1/density,half_w,half_h,local_roi_workerThread_owned_double_value_offset_phase_px,NULL);
                }
                if (!a && !local_roi_workerThread_owned_int_value_mode_detail_x && !ambiguity) {
                    read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,1/density,half_w,half_h,0,NULL);
                    if (!ambiguity) {
                        internal_hybrid_workerThread_x_void_function_result_invert_x();
                        quirc_begin(qr,NULL,NULL);
                        read_area(work,ORIGINAL,1/density,half_w,half_h,0,NULL);
                        if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,1/density,half_w,half_h,0,NULL);
                    }
                }
                /* At the intermediate density check both detail scales, even if the first
                   produced a payload. Keep all observations in physical units. */
                if (a==2) for(int j=2;j<=3 && !ambiguity;j++) {
                    uint8_t *detail=quirc_begin(qr,NULL,NULL);
                    local_filter(detail,(int)lround(density*j/5),SHARPEN);
                    read_area(detail,ORIGINAL,1/density,half_w,half_h,local_roi_workerThread_owned_double_value_offset_phase_px,NULL);
                }
            }
        }
    }
    internal_candidate_workerThread_x_void_function_result_restore_x(half_w,half_h);
    if (!slot && !*payload && unresolved && !ambiguity) ambiguity=2;
    if (*payload) internal_candidate_workerThread_x_void_function_result_store_x(cx,cy);
    else if (!ambiguity) internal_assist_workerThread_x_void_function_result_begin_x(slot,cx,cy,half_w,half_h);
    return payload;
}
int single_step(unsigned a) {
    if (!a) {internal_assist_workerThread_x_void_function_result_clear_x(); internal_candidate_workerThread_x_void_function_result_clear_x();}
    const int sides[]={1280,2100,MAX_SAMPLING_SIDE};
    if (!gray || loaded!=height || a>=sizeof sides/sizeof *sides) return -3;
    if (!a) {internal_tray_workerThread_owned_int_value_state_closeUp_x=1;start_area();}
    double k=fmax(1,fmax(width,height)/sides[a]);
    int w=width/k,rows=height/k;
    int last=k==1 || a==2;
    if (!prepare(w,rows,1)) return -3;
    extract(work,0,0,k);
    read_area(work,ORIGINAL,k,width,height,0,NULL);
    if (last && !ambiguity) read_area(quirc_begin(qr,NULL,NULL),LOCAL,k,width,height,0,NULL);
    /* Large labels need the same contrast check at reduced scales. */
    if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),UNBIASED,k,width,height,0,NULL);
    if (last && !ambiguity) {
        read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,k,width,height,0,NULL);
        if (!ambiguity) {
            internal_hybrid_workerThread_x_void_function_result_invert_x();
            quirc_begin(qr,NULL,NULL);
            read_area(work,ORIGINAL,k,width,height,0,NULL);
            if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,k,width,height,0,NULL);
        }
        internal_candidate_workerThread_x_void_function_result_restore_x(width,height);
        if (!*payload && !ambiguity) internal_candidate_workerThread_x_void_function_result_detect_x(0);
        if (!*payload && !ambiguity) internal_assist_workerThread_x_void_function_result_begin_x(-1,0,0,width,height);
    }
    if (ambiguity) internal_candidate_workerThread_x_void_function_result_clear_x();
    return last || ambiguity;
}
const char *single_result(void) {
    return payload;
}
const char *single(void) {
    unsigned pass=0;
    int rc;
    do { rc=single_step(pass++); } while (!rc);
    return rc>0 ? single_result() : NULL;
}
int multiple(void) { return ambiguity; }

const Detection *detected(int marker) {
    if (marker==-1) return *payload ? &observed : NULL;
    return (count&corner_flag(marker)) && issue!=marker ? markers_seen+marker : NULL;
}

#include "slots.h"
