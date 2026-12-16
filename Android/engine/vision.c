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
static Point file_tray_worker_geometry_own_arr4_Point_vertices_px[4];
static int file_tray_worker_state_own_val_int_closeUp_x;
static int file_tray_worker_version_own_val_int_protocol_x;
static char file_tray_worker_identity_own_arr_char_door_x[QUIRC_MAX_PAYLOAD+1];
/* Positions in the full, unrotated source frame. The matching radius
   is a quarter diagonal of the decoded symbol, excluding quiet zones. */
typedef struct {double x,y,radius;} Detection;
static Detection observed, markers_seen[4];

void release_photo(void) {
    free(gray); free(stripe); free(work);
    if (qr) quirc_destroy(qr);
    gray = stripe = work = NULL;
    qr = NULL;
    width = height = loaded = capacity = qw = qh = calibrated = 0;
    source_x = source_y = 0;
    file_tray_worker_version_own_val_int_protocol_x=0;
    *file_tray_worker_identity_own_arr_char_door_x=0;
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

static void local_filter(uint8_t *out, int r, enum filter kind) {
    window_filter(out,work,qw,qh,r,kind);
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
        file_tray_worker_geometry_own_arr4_Point_vertices_px[j]=(Point){q->corners[j].x,q->corners[j].y};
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
static Point file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px[4][7];
static int file_tray_worker_size_own_arr4_int_modules_x[4];
static const char *
file_tray_worker_payload_borrow_fnPtrConst_char_doorTail_x(const char *arg_tray_worker_input_borrow_ptrConst_char_text_x) {
    return (!strncmp(arg_tray_worker_input_borrow_ptrConst_char_text_x, "V1:", 3) ||
            !strncmp(arg_tray_worker_input_borrow_ptrConst_char_text_x, "V2:", 3)) &&
                   strlen(arg_tray_worker_input_borrow_ptrConst_char_text_x) > 6 &&
                   arg_tray_worker_input_borrow_ptrConst_char_text_x[5] == ':'
               ? arg_tray_worker_input_borrow_ptrConst_char_text_x + 6
               : NULL;
}
int cabinet_version(void) { return calibrated ? file_tray_worker_version_own_val_int_protocol_x : 0; }
const char *cabinet_id(void) { return calibrated ? file_tray_worker_identity_own_arr_char_door_x : ""; }

static int file_tray_worker_index_x_fnVal_int_doorIndex_x(const char *arg_tray_worker_input_borrow_ptrConst_char_text_x) {
    if (!file_tray_worker_payload_borrow_fnPtrConst_char_doorTail_x(arg_tray_worker_input_borrow_ptrConst_char_text_x))
        return -2;
    for (int local_tray_worker_index_own_val_int_mark_x = 0; local_tray_worker_index_own_val_int_mark_x < 4;
         local_tray_worker_index_own_val_int_mark_x++)
        if (!strncmp(markers[local_tray_worker_index_own_val_int_mark_x], "MOLD|12P_V1|", 12) &&
            !memcmp(arg_tray_worker_input_borrow_ptrConst_char_text_x + 3, markers[local_tray_worker_index_own_val_int_mark_x] + 12,
                    2))
            return local_tray_worker_index_own_val_int_mark_x;
    return -2;
}

static void file_tray_worker_capture_x_fn_void_landmarks_x(int arg_tray_worker_index_own_val_int_labelId_x,
                                                           const struct quirc_grid *arg_tray_worker_grid_borrow_ptrConst_quircGrid_grid_x,
                                                           unsigned arg_tray_worker_origin_own_val_uint_left_px,
                                                           unsigned arg_tray_worker_origin_own_val_uint_top_px,
                                                           double arg_tray_worker_scale_own_val_double_scale_x) {
    file_tray_worker_size_own_arr4_int_modules_x[arg_tray_worker_index_own_val_int_labelId_x] =
        arg_tray_worker_grid_borrow_ptrConst_quircGrid_grid_x->grid_size;
    for (int local_tray_worker_index_own_val_int_ix_x = 0; local_tray_worker_index_own_val_int_ix_x < 7;
         local_tray_worker_index_own_val_int_ix_x++) {
        Point local_tray_worker_position_own_val_Point_item_px;
        if (local_tray_worker_index_own_val_int_ix_x < 4)
            local_tray_worker_position_own_val_Point_item_px =
                file_tray_worker_geometry_own_arr4_Point_vertices_px[local_tray_worker_index_own_val_int_ix_x];
        else
            local_tray_worker_position_own_val_Point_item_px =
                finder_center(&qr->capstones[arg_tray_worker_grid_borrow_ptrConst_quircGrid_grid_x
                                                 ->caps[(local_tray_worker_index_own_val_int_ix_x - 3) % 3]]);
        file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px
            [arg_tray_worker_index_own_val_int_labelId_x][local_tray_worker_index_own_val_int_ix_x] =
                (Point){arg_tray_worker_origin_own_val_uint_left_px +
                            arg_tray_worker_scale_own_val_double_scale_x * local_tray_worker_position_own_val_Point_item_px.x,
                        arg_tray_worker_origin_own_val_uint_top_px +
                            arg_tray_worker_scale_own_val_double_scale_x * local_tray_worker_position_own_val_Point_item_px.y};
    }
}

static int anchor(const char *s) {
    if (s[0]=='V' && s[1]>='0' && s[1]<='9' && s[1+strspn(s+1,"0123456789")]==':') return file_tray_worker_index_x_fnVal_int_doorIndex_x(s);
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
static void file_tray_worker_accept_x_fn_void_recordMark_x(
    const struct quirc_grid *arg_tray_worker_input_borrow_ptrConst_quircGrid_grid_x,
    Point arg_tray_worker_center_own_val_Point_p_px, unsigned *arg_tray_worker_seen_borrow_ptr_uint_seen_x,
    unsigned arg_tray_worker_offset_own_val_uint_ox_px, unsigned arg_tray_worker_offset_own_val_uint_oy_px,
    double arg_tray_worker_scale_own_val_double_k_x) {
    int local_tray_worker_index_own_val_int_id_x = anchor(code);
    if (local_tray_worker_index_own_val_int_id_x == -1)
        return;
    unsigned local_tray_worker_bit_own_val_uint_flag_x = corner_flag(local_tray_worker_index_own_val_int_id_x);
    const char *local_tray_worker_id_borrow_ptrConst_char_tailId_x =
        file_tray_worker_payload_borrow_fnPtrConst_char_doorTail_x(code);
    if (!local_tray_worker_id_borrow_ptrConst_char_tailId_x)
        local_tray_worker_id_borrow_ptrConst_char_tailId_x = "";
    int local_tray_worker_version_own_val_int_protocol_x = *local_tray_worker_id_borrow_ptrConst_char_tailId_x ? code[1] - '0' : 0;
    if (local_tray_worker_bit_own_val_uint_flag_x && count &&
        (file_tray_worker_version_own_val_int_protocol_x != local_tray_worker_version_own_val_int_protocol_x ||
         strcmp(file_tray_worker_identity_own_arr_char_door_x, local_tray_worker_id_borrow_ptrConst_char_tailId_x))) {
        fatal = -2;
        issue = -4;
        return;
    }
    if (!count) {
        file_tray_worker_version_own_val_int_protocol_x = local_tray_worker_version_own_val_int_protocol_x;
        strcpy(file_tray_worker_identity_own_arr_char_door_x, local_tray_worker_id_borrow_ptrConst_char_tailId_x);
    }
    if (!local_tray_worker_bit_own_val_uint_flag_x ||
        (*arg_tray_worker_seen_borrow_ptr_uint_seen_x & local_tray_worker_bit_own_val_uint_flag_x)) {
        fatal = -2;
        issue = local_tray_worker_index_own_val_int_id_x;
        return;
    }
    *arg_tray_worker_seen_borrow_ptr_uint_seen_x |= local_tray_worker_bit_own_val_uint_flag_x;
    arg_tray_worker_center_own_val_Point_p_px.x =
        arg_tray_worker_center_own_val_Point_p_px.x * arg_tray_worker_scale_own_val_double_k_x +
        arg_tray_worker_offset_own_val_uint_ox_px;
    arg_tray_worker_center_own_val_Point_p_px.y =
        arg_tray_worker_center_own_val_Point_p_px.y * arg_tray_worker_scale_own_val_double_k_x +
        arg_tray_worker_offset_own_val_uint_oy_px;
    if (count & local_tray_worker_bit_own_val_uint_flag_x) {
        if (hypot(arg_tray_worker_center_own_val_Point_p_px.x - corner[local_tray_worker_index_own_val_int_id_x].x,
                  arg_tray_worker_center_own_val_Point_p_px.y - corner[local_tray_worker_index_own_val_int_id_x].y) >
            fmax(width, height) * 0.01) {
            fatal = -2;
            issue = local_tray_worker_index_own_val_int_id_x;
        }
    } else {
        corner[local_tray_worker_index_own_val_int_id_x] = arg_tray_worker_center_own_val_Point_p_px;
        if (*file_tray_worker_identity_own_arr_char_door_x)
            file_tray_worker_capture_x_fn_void_landmarks_x(
                local_tray_worker_index_own_val_int_id_x, arg_tray_worker_input_borrow_ptrConst_quircGrid_grid_x,
                arg_tray_worker_offset_own_val_uint_ox_px, arg_tray_worker_offset_own_val_uint_oy_px,
                arg_tray_worker_scale_own_val_double_k_x);
        markers_seen[local_tray_worker_index_own_val_int_id_x] =
            (Detection){arg_tray_worker_center_own_val_Point_p_px.x, arg_tray_worker_center_own_val_Point_p_px.y,
                        label_radius * arg_tray_worker_scale_own_val_double_k_x};
        count |= local_tray_worker_bit_own_val_uint_flag_x;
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
    uint8_t local_tray_worker_mask_own_arr_u8_taken_x[QUIRC_MAX_CAPSTONES] = {0};
    for (int i = 0; i < quirc_count(qr); i++) {
        Point p;
        if (!decode(i, &p, attempt == ORIGINAL ? buf : work))
            continue;
        for (int local_tray_worker_index_own_val_int_z_x = 0; local_tray_worker_index_own_val_int_z_x < 3;
             local_tray_worker_index_own_val_int_z_x++)
            local_tray_worker_mask_own_arr_u8_taken_x[qr->grids[i].caps[local_tray_worker_index_own_val_int_z_x]] = 1;
        file_tray_worker_accept_x_fn_void_recordMark_x(&qr->grids[i], p, &seen, ox, oy, k);
        if (fatal)
            return;
    }
    /* Retry unused, actually detected finders only in local_tray_worker_index_own_val_int_a_x local crop.
       A fitted QR must decode and pass the same identity checks. */
    if (qr->finder_span || attempt != LOCAL)
        return;
    Finder local_tray_worker_geometry_own_arr_Finder_rims_x[QUIRC_MAX_CAPSTONES];
    for (int local_tray_worker_index_own_val_int_a_x = 0; local_tray_worker_index_own_val_int_a_x < qr->num_capstones;
         local_tray_worker_index_own_val_int_a_x++)
        if (!local_tray_worker_mask_own_arr_u8_taken_x[local_tray_worker_index_own_val_int_a_x])
            local_tray_worker_geometry_own_arr_Finder_rims_x[local_tray_worker_index_own_val_int_a_x] =
                measured_finder(&qr->capstones[local_tray_worker_index_own_val_int_a_x]);
    for (int local_tray_worker_index_own_val_int_a_x = 0; local_tray_worker_index_own_val_int_a_x < qr->num_capstones;
         local_tray_worker_index_own_val_int_a_x++) {
        for (int local_tray_worker_index_own_val_int_b_x = 0;
             local_tray_worker_index_own_val_int_b_x < qr->num_capstones &&
             !local_tray_worker_mask_own_arr_u8_taken_x[local_tray_worker_index_own_val_int_a_x];
             local_tray_worker_index_own_val_int_b_x++) {
            if (local_tray_worker_index_own_val_int_a_x == local_tray_worker_index_own_val_int_b_x ||
                local_tray_worker_mask_own_arr_u8_taken_x[local_tray_worker_index_own_val_int_b_x])
                continue;
            struct quirc_code local_tray_worker_qr_own_val_quircCode_symbol_x;
            struct quirc_data local_tray_worker_qr_own_val_quircData_details_x;
            struct quirc_grid local_tray_worker_grid_own_val_quircGrid_candidate_x;
            Point local_tray_worker_center_own_val_Point_location_px;
            if (match_finders(local_tray_worker_geometry_own_arr_Finder_rims_x, local_tray_worker_mask_own_arr_u8_taken_x,
                              local_tray_worker_index_own_val_int_a_x, local_tray_worker_index_own_val_int_b_x,
                              &local_tray_worker_qr_own_val_quircCode_symbol_x, &local_tray_worker_qr_own_val_quircData_details_x,
                              &local_tray_worker_grid_own_val_quircGrid_candidate_x) &&
                read_code(&local_tray_worker_qr_own_val_quircCode_symbol_x, &local_tray_worker_qr_own_val_quircData_details_x,
                          &local_tray_worker_center_own_val_Point_location_px)) {
                file_tray_worker_accept_x_fn_void_recordMark_x(&local_tray_worker_grid_own_val_quircGrid_candidate_x,
                                                               local_tray_worker_center_own_val_Point_location_px, &seen, ox, oy,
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
    Point local_tray_worker_position_own_arr4_Point_seed_px[4];
    memcpy(local_tray_worker_position_own_arr4_Point_seed_px, corner, sizeof local_tray_worker_position_own_arr4_Point_seed_px);
    if (count != 15) {
        int local_tray_worker_index_own_val_int_missing_x = __builtin_ctz(15u ^ count);
        Point local_tray_worker_position_own_val_Point_rowDelta_px = minus(
            corner[local_tray_worker_index_own_val_int_missing_x ^ 1], corner[local_tray_worker_index_own_val_int_missing_x ^ 2]);
        local_tray_worker_position_own_arr4_Point_seed_px[local_tray_worker_index_own_val_int_missing_x] = (Point){
            corner[local_tray_worker_index_own_val_int_missing_x ^ 3].x + local_tray_worker_position_own_val_Point_rowDelta_px.x,
            corner[local_tray_worker_index_own_val_int_missing_x ^ 3].y + local_tray_worker_position_own_val_Point_rowDelta_px.y};
    }
    if (!square_to(metric, a) || !square_to(local_tray_worker_position_own_arr4_Point_seed_px, b))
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
static inline int file_roi_worker_luma_x_fnVal_int_edge_x(const uint8_t *arg_roi_worker_src_borrow_ptrConst_u8_p_px) {
    int local_roi_worker_luma_own_val_int_v_x =
        (8*arg_roi_worker_src_borrow_ptrConst_u8_p_px[0]
         - arg_roi_worker_src_borrow_ptrConst_u8_p_px[-1] - arg_roi_worker_src_borrow_ptrConst_u8_p_px[1]
         - arg_roi_worker_src_borrow_ptrConst_u8_p_px[-(int)width] - arg_roi_worker_src_borrow_ptrConst_u8_p_px[width]+2)/4;
    return local_roi_worker_luma_own_val_int_v_x<0 ? 0 :
           local_roi_worker_luma_own_val_int_v_x>255 ? 255 : local_roi_worker_luma_own_val_int_v_x;
}

static inline uint8_t file_roi_worker_luma_x_fnVal_u8_detail_x(Point arg_roi_worker_pos_own_val_Point_p_px) {
    double local_roi_worker_pos_own_val_double_x_px=arg_roi_worker_pos_own_val_Point_p_px.x-source_x;
    double local_roi_worker_pos_own_val_double_y_px=arg_roi_worker_pos_own_val_Point_p_px.y-source_y;
    if (!(local_roi_worker_pos_own_val_double_x_px>=1 && local_roi_worker_pos_own_val_double_x_px<width-2. &&
          local_roi_worker_pos_own_val_double_y_px>=1 && local_roi_worker_pos_own_val_double_y_px<height-2.))
        return sample(local_roi_worker_pos_own_val_double_x_px,local_roi_worker_pos_own_val_double_y_px);
    const uint8_t *local_roi_worker_src_borrow_ptrConst_u8_p_px=gray+(unsigned)local_roi_worker_pos_own_val_double_x_px
        +width*(unsigned)local_roi_worker_pos_own_val_double_y_px;
    local_roi_worker_pos_own_val_double_x_px-=(unsigned)local_roi_worker_pos_own_val_double_x_px;
    local_roi_worker_pos_own_val_double_y_px-=(unsigned)local_roi_worker_pos_own_val_double_y_px;
    double local_roi_worker_luma_own_arr2_double_row_x[2];
    for (unsigned local_roi_worker_idx_own_val_uint_i_x=0;local_roi_worker_idx_own_val_uint_i_x<2;local_roi_worker_idx_own_val_uint_i_x++) {
        const uint8_t *local_roi_worker_src_borrow_ptrConst_u8_row_px=
            local_roi_worker_src_borrow_ptrConst_u8_p_px+width*local_roi_worker_idx_own_val_uint_i_x;
        int local_roi_worker_luma_own_val_int_a_x=file_roi_worker_luma_x_fnVal_int_edge_x(local_roi_worker_src_borrow_ptrConst_u8_row_px);
        int local_roi_worker_luma_own_val_int_b_x=file_roi_worker_luma_x_fnVal_int_edge_x(local_roi_worker_src_borrow_ptrConst_u8_row_px+1);
        local_roi_worker_luma_own_arr2_double_row_x[local_roi_worker_idx_own_val_uint_i_x]=local_roi_worker_luma_own_val_int_a_x+
            local_roi_worker_pos_own_val_double_x_px*(local_roi_worker_luma_own_val_int_b_x-local_roi_worker_luma_own_val_int_a_x);
    }
    return (uint8_t)(local_roi_worker_luma_own_arr2_double_row_x[0]+local_roi_worker_pos_own_val_double_y_px*
        (local_roi_worker_luma_own_arr2_double_row_x[1]-local_roi_worker_luma_own_arr2_double_row_x[0])+.5);
}

/* Project each scanline directly into an 8-bit gray ROI. */
static inline void file_roi_worker_project_x_fn_void_rectify_x(uint8_t *dest,double cx,double cy,double density,int arg_roi_worker_mode_own_val_int_detail_x) {
    double u[MAX_SAMPLING_SIDE];
    for (int x=0;x<qw;x++) u[x]=cx+(x-qw*0.5)/density;
    for (int y=0;y<qh;y++) {
        double v=cy+(y-qh*0.5)/density;
        int x=0;
#ifdef __wasm_simd128__
        if (!arg_roi_worker_mode_own_val_int_detail_x) for (;x+2<=qw;x+=2) {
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
            dest[y*qw+x]=arg_roi_worker_mode_own_val_int_detail_x ? file_roi_worker_luma_x_fnVal_u8_detail_x(p) : sample(p.x-source_x,p.y-source_y);
        }
    }
}
static void rectify(uint8_t *dest,double cx,double cy,double density) {
    file_roi_worker_project_x_fn_void_rectify_x(dest,cx,cy,density,0);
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
        count=fatal=calibrated=0;
        issue=-1;
        file_tray_worker_version_own_val_int_protocol_x=0;
        *file_tray_worker_identity_own_arr_char_door_x=0;
    }
    unsigned first=width>1750 || height>1750 ? 0 : 4;
    if (!gray || loaded!=height || pass>=sizeof checks/sizeof *checks-first) return -3;
    unsigned i=first+pass;
    qr->finder_span=40;
    find(checks[i].kind,checks[i].side,checks[i].tile);
    if (!fatal && i+1<sizeof checks/sizeof *checks) return 0;
    qr->finder_span=0;
    if (fatal) return fatal;
    if (*file_tray_worker_identity_own_arr_char_door_x && __builtin_popcount(count)<3) {
        file_tray_worker_search_x_fn_void_searchNeighbours_x();
        if(fatal) return fatal;
    }
    int local_tray_worker_status_own_val_int_resultFit_x=file_tray_worker_status_x_fnVal_int_calibrateTray_x();
    if(fatal) return fatal;
    if(local_tray_worker_status_own_val_int_resultFit_x<0) return -1;
    calibrated=local_tray_worker_status_own_val_int_resultFit_x;
    if(!calibrated)issue=-3;
    return calibrated?1:-2;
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
static int file_roi_worker_flag_own_val_int_extraFinders_x;

/* All successful observations must refer to a single label. Keep centres in
   common coordinates (mm for slots, source pixels for a close-up). */
static void observe(Point p,int *seen,double scale,double half_w,double half_h,
                    double arg_roi_worker_offset_own_val_double_phase_px) {
    int local_tray_worker_status_own_val_int_identified_x = anchor(code);
    if (local_tray_worker_status_own_val_int_identified_x != -1 &&
        !(file_tray_worker_state_own_val_int_closeUp_x && local_tray_worker_status_own_val_int_identified_x >= 0 &&
          file_tray_worker_payload_borrow_fnPtrConst_char_doorTail_x(code)))
        return;
    Detection hit={p.x*scale,p.y*scale,label_radius*scale};
    p.x=(p.x+arg_roi_worker_offset_own_val_double_phase_px-qw*0.5)*scale;
    p.y=(p.y+arg_roi_worker_offset_own_val_double_phase_px-qh*0.5)*scale;
    /* The additional border is decoding context, never assignable area. */
    if (!(fabs(p.x)<half_w && fabs(p.y)<half_h)) return;
    double distance=hypot(p.x-prior_center.x,p.y-prior_center.y);
    if (distinct_observation(*payload,*seen,!strcmp(payload,code),
                             distance<=fmin(prior_radius,label_radius*scale))) {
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
                     double arg_roi_worker_offset_own_val_double_phase_px) {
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
        observe(p,&seen,scale,half_w,half_h,arg_roi_worker_offset_own_val_double_phase_px);
        if (ambiguity) return;
    }
    /* A single QR has three finder patterns. Extra candidates warrant
       an independent detail check even if a first code was readable. */
    if (qr->num_capstones>3) file_roi_worker_flag_own_val_int_extraFinders_x=1;
    /* A recovered symbol participates in the same per-pass conflict
       checks. Never reuse the finders of a decoded symbol. */
    Finder finders[QUIRC_MAX_CAPSTONES];
    for (int i=0;i<qr->num_capstones;i++)
        if (!used[i]) finders[i]=measured_finder(&qr->capstones[i]);
    for (int i=0;i<qr->num_capstones;i++) {
        for (int j=0;j<qr->num_capstones && !used[i];j++) {
            if (i==j || used[j]) continue;
            struct quirc_code q;
            struct quirc_data d;
            Point p;
            if (match_finders(finders,used,i,j,&q,&d,NULL) && read_code(&q,&d,&p)) {
                observe(p,&seen,scale,half_w,half_h,arg_roi_worker_offset_own_val_double_phase_px);
                if (ambiguity) return;
            }
        }
    }
}
static void start_area(void) {
    payload[0]=ambiguity=unresolved=0;
    file_roi_worker_flag_own_val_int_extraFinders_x=0;
}
static const double pitches[]={8.,16.,12.};
const char *read_slot(int slot,double cx,double cy,double ww,double hh) {
    if (!calibrated || slot<0 || slot>12) return NULL;
    if (!(ww>0 && hh>0 && isfinite(ww) && isfinite(hh))) return NULL;
    double half_w=ww*0.5,half_h=hh*0.5;
    ww*=1.15; hh*=1.15;
    file_tray_worker_state_own_val_int_closeUp_x=0;
    start_area();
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
        for (int local_roi_worker_mode_own_val_int_detail_x=0;
             local_roi_worker_mode_own_val_int_detail_x<3 && !ambiguity;
             local_roi_worker_mode_own_val_int_detail_x++) {
            if (local_roi_worker_mode_own_val_int_detail_x && *payload &&
                (a!=2 || local_roi_worker_mode_own_val_int_detail_x!=1 || !file_roi_worker_flag_own_val_int_extraFinders_x))
                break;
            double local_roi_worker_offset_own_val_double_phase_px=local_roi_worker_mode_own_val_int_detail_x==2 ? .5 : 0;
            if (local_roi_worker_mode_own_val_int_detail_x==1)
                file_roi_worker_project_x_fn_void_rectify_x(dest,cx,cy,density,1);
            else
                rectify(dest,cx+local_roi_worker_offset_own_val_double_phase_px/density,
                        cy+local_roi_worker_offset_own_val_double_phase_px/density,density);
            if (!local_roi_worker_mode_own_val_int_detail_x || !*payload) {
                if (local_roi_worker_mode_own_val_int_detail_x) quirc_begin(qr,NULL,NULL);
                read_area(dest,ORIGINAL,1/density,half_w,half_h,local_roi_worker_offset_own_val_double_phase_px);
                /* At the coarsest density a full 41-pixel window spans several
                   modules. A second, faint symbol can survive only without bias. */
                if (!ambiguity)
                    read_area(quirc_begin(qr,NULL,NULL),a?LOCAL:UNBIASED,1/density,half_w,half_h,local_roi_worker_offset_own_val_double_phase_px);
                if (!ambiguity && !a)
                    read_area(quirc_begin(qr,NULL,NULL),LOCAL,1/density,half_w,half_h,local_roi_worker_offset_own_val_double_phase_px);
            }
            /* At the intermediate density check both detail scales, even if the first
               produced a payload. Keep all observations in physical units. */
            if (a==2) for(int j=2;j<=3 && !ambiguity;j++) {
                uint8_t *detail=quirc_begin(qr,NULL,NULL);
                local_filter(detail,(int)lround(density*j/5),SHARPEN);
                read_area(detail,ORIGINAL,1/density,half_w,half_h,local_roi_worker_offset_own_val_double_phase_px);
            }
        }
    }
    if (!slot && !*payload && unresolved && !ambiguity) ambiguity=2;
    if (*payload) {
        /* prior_center is the measured offset in mm. The matrix targets
           the original frame even when this worker received a crop. */
        double x=cx+prior_center.x,y=cy+prior_center.y;
        Point p=map(x,y), edge=map(x+prior_radius,y);
        observed=(Detection){p.x,p.y,hypot(edge.x-p.x,edge.y-p.y)};
    }
    return payload;
}
int single_step(unsigned a) {
    const int sides[]={1280,2100,MAX_SAMPLING_SIDE};
    if (!gray || loaded!=height || a>=sizeof sides/sizeof *sides) return -3;
    if (!a) {file_tray_worker_state_own_val_int_closeUp_x=1;start_area();}
    double k=fmax(1,fmax(width,height)/sides[a]);
    int w=width/k,rows=height/k;
    int last=k==1 || a==2;
    if (!prepare(w,rows,1)) return -3;
    extract(work,0,0,k);
    read_area(work,ORIGINAL,k,width,height,0);
    if (last && !ambiguity) read_area(quirc_begin(qr,NULL,NULL),LOCAL,k,width,height,0);
    /* Large labels need the same contrast check at reduced scales. */
    if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),UNBIASED,k,width,height,0);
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
