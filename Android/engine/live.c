#include <math.h>
#include <string.h>

/* Per-instance staging area in doubles. The caller owns and round-trips
   the first 149 opaque doubles per session. Only changed (index 3) is
   set at creation for a first pass. Entries 0..24 are physical slots,
   25..28 are corner bits. Each stored row is status, multiplicity, x,y,r.
   Matrix at 149, 29 observation rows at 158. Each 12-double row has
   kind,multiplicity,x,y,r,guide,reserved,differentFromOld,
   reserved[4]. Outputs replace kind with payload change (-1 erase, 1
   replace), multiplicity with visibility (1 projected, 2 real), xyz
   with displayed point, guide flag and reserved with
   guide endpoints. Only the caller holds the actual payload strings. */
static double int_liveTray_wrk_own_dbl_arr506_stat_session_x[506];

double *external_liveTray_workerThread_borrowed_double_functionPtr_result_acquireSession_x(void) {
    return int_liveTray_wrk_own_dbl_arr506_stat_session_x;
}

/* Session[0] records a registered tray, [1] a break in visual continuity.
   After a break the caller supplies only re-decoded device matches from
   a successful geometric fit. The tray coordinates survive a lost view. */
int external_liveTray_workerThread_x_int_function_result_beginFrame_x(int prm_liveTray_wrk_x_int_val_in_localization_x,int prm_liveTray_wrk_x_int_val_flag_isTracked_x,unsigned prm_liveTray_wrk_x_uint_val_mask_scanned_bit,unsigned prm_liveTray_wrk_x_uint_val_mask_matched_bit,int prm_liveTray_wrk_x_int_val_flag_isCabinetMismatch_x) {
    int loc_liveTray_wrk_x_int_val_flag_isVisible_x=(prm_liveTray_wrk_x_uint_val_mask_scanned_bit&prm_liveTray_wrk_x_uint_val_mask_matched_bit)!=0;
    if (prm_liveTray_wrk_x_int_val_in_localization_x==-1) {
        int_liveTray_wrk_own_dbl_arr506_stat_session_x[1]=!loc_liveTray_wrk_x_int_val_flag_isVisible_x;
        return 0;
    }
    if (prm_liveTray_wrk_x_int_val_in_localization_x==1 && !prm_liveTray_wrk_x_int_val_flag_isCabinetMismatch_x) {
        if (prm_liveTray_wrk_x_int_val_flag_isTracked_x && (!int_liveTray_wrk_own_dbl_arr506_stat_session_x[0] || !loc_liveTray_wrk_x_int_val_flag_isVisible_x)) {
            int_liveTray_wrk_own_dbl_arr506_stat_session_x[1]=1;
            return -1;
        }
        int_liveTray_wrk_own_dbl_arr506_stat_session_x[1]=0;
        return 1;
    }
    memset(int_liveTray_wrk_own_dbl_arr506_stat_session_x,0,3*sizeof(double));
    memset(int_liveTray_wrk_own_dbl_arr506_stat_session_x+4,0,145*sizeof(double));
    if (prm_liveTray_wrk_x_int_val_in_localization_x==1) return -2;
    return prm_liveTray_wrk_x_int_val_flag_isTracked_x?-1:1;
}

static int int_liveTray_wrk_project_point_x_x_int_x(const double *prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x,double prm_liveTray_wrk_x_dbl_val_in_horizontal_x,double prm_liveTray_wrk_x_dbl_val_in_vertical_x,double prm_liveTray_wrk_x_dbl_val_in_radius_x,double *prm_liveTray_wrk_bor_dbl_ptr_out_position_x) {
    double loc_liveTray_wrk_x_dbl_val_stat_depth_x=prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[6]*prm_liveTray_wrk_x_dbl_val_in_horizontal_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[7]*prm_liveTray_wrk_x_dbl_val_in_vertical_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[8];
    double loc_liveTray_wrk_x_dbl_val_stat_horizontal_x=(prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[0]*prm_liveTray_wrk_x_dbl_val_in_horizontal_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[1]*prm_liveTray_wrk_x_dbl_val_in_vertical_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[2])/loc_liveTray_wrk_x_dbl_val_stat_depth_x;
    double loc_liveTray_wrk_x_dbl_val_stat_vertical_x=(prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[3]*prm_liveTray_wrk_x_dbl_val_in_horizontal_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[4]*prm_liveTray_wrk_x_dbl_val_in_vertical_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[5])/loc_liveTray_wrk_x_dbl_val_stat_depth_x;
    double loc_liveTray_wrk_x_dbl_val_stat_radius_x=fabs(prm_liveTray_wrk_x_dbl_val_in_radius_x/(loc_liveTray_wrk_x_dbl_val_stat_depth_x+prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[6]*prm_liveTray_wrk_x_dbl_val_in_radius_x))*hypot(prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[0]-loc_liveTray_wrk_x_dbl_val_stat_horizontal_x*prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[6],prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[3]-loc_liveTray_wrk_x_dbl_val_stat_vertical_x*prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[6]);
    if (!isfinite(loc_liveTray_wrk_x_dbl_val_stat_horizontal_x+loc_liveTray_wrk_x_dbl_val_stat_vertical_x+loc_liveTray_wrk_x_dbl_val_stat_radius_x) || !(loc_liveTray_wrk_x_dbl_val_stat_radius_x>0)) return 0;
    prm_liveTray_wrk_bor_dbl_ptr_out_position_x[0]=loc_liveTray_wrk_x_dbl_val_stat_horizontal_x;prm_liveTray_wrk_bor_dbl_ptr_out_position_x[1]=loc_liveTray_wrk_x_dbl_val_stat_vertical_x;prm_liveTray_wrk_bor_dbl_ptr_out_position_x[2]=loc_liveTray_wrk_x_dbl_val_stat_radius_x;
    return 1;
}

static void int_liveTray_wrk_invert_matrix_x_x_void_x(const double *prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x,double *prm_liveTray_wrk_bor_dbl_ptr_out_inverse_x) {
    for (int loc_liveTray_wrk_x_int_val_idx_position_elem=0;loc_liveTray_wrk_x_int_val_idx_position_elem<3;loc_liveTray_wrk_x_int_val_idx_position_elem++) for (int loc_liveTray_wrk_x_int_val_idx_column_elem=0;loc_liveTray_wrk_x_int_val_idx_column_elem<3;loc_liveTray_wrk_x_int_val_idx_column_elem++) {
        int loc_liveTray_wrk_x_int_val_idx_firstRow_elem=3*((loc_liveTray_wrk_x_int_val_idx_column_elem+1)%3),loc_liveTray_wrk_x_int_val_idx_secondRow_elem=3*((loc_liveTray_wrk_x_int_val_idx_column_elem+2)%3),loc_liveTray_wrk_x_int_val_idx_firstColumn_elem=(loc_liveTray_wrk_x_int_val_idx_position_elem+1)%3,loc_liveTray_wrk_x_int_val_idx_secondColumn_elem=(loc_liveTray_wrk_x_int_val_idx_position_elem+2)%3;
        prm_liveTray_wrk_bor_dbl_ptr_out_inverse_x[3*loc_liveTray_wrk_x_int_val_idx_position_elem+loc_liveTray_wrk_x_int_val_idx_column_elem]=prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[loc_liveTray_wrk_x_int_val_idx_firstRow_elem+loc_liveTray_wrk_x_int_val_idx_firstColumn_elem]*prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[loc_liveTray_wrk_x_int_val_idx_secondRow_elem+loc_liveTray_wrk_x_int_val_idx_secondColumn_elem]-prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[loc_liveTray_wrk_x_int_val_idx_firstRow_elem+loc_liveTray_wrk_x_int_val_idx_secondColumn_elem]*prm_liveTray_wrk_bor_dbl_ptrC_in_matrix_x[loc_liveTray_wrk_x_int_val_idx_secondRow_elem+loc_liveTray_wrk_x_int_val_idx_firstColumn_elem];
    }
}

/* The only irreversible state within a tray is multiple==1 (conflict).
   A measured replacement beats a guess. Tracked readings never move
   a previously established world coordinate. */
static int int_liveTray_wrk_merge_observation_x_x_int_x(double *prm_liveTray_wrk_bor_dbl_ptr_io_slot_x,const double *prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x,int prm_liveTray_wrk_x_int_val_flag_isMeasured_x,int prm_liveTray_wrk_x_int_val_flag_isTracked_x) {
    if (prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[1]==1) return 0;
    if (prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x[1]==1 || (prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[0]==1 && prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x[0]==1 && prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x[7])) {
        prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[0]=2;prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[1]=1;
        return -1;
    }
    if (prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[0]==1 && (!prm_liveTray_wrk_x_int_val_flag_isMeasured_x || prm_liveTray_wrk_x_int_val_flag_isTracked_x)) return 0;
    prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[0]=prm_liveTray_wrk_x_int_val_flag_isMeasured_x?1:2;
    prm_liveTray_wrk_bor_dbl_ptr_io_slot_x[1]=prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x[1];
    if (prm_liveTray_wrk_x_int_val_flag_isMeasured_x) memcpy(prm_liveTray_wrk_bor_dbl_ptr_io_slot_x+2,prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x+8,3*sizeof(double));
    return prm_liveTray_wrk_bor_dbl_ptrC_in_observation_x[0]==1?1:-1;
}

/* Kind 1 is a decoded symbol, 2 a multiple, 3 a temporary crop,
   4 a measured corner. Resolve a tray change before merging any row.
   Result 1 prompts a swap, 2 enables review, 3 completes the frame. */
unsigned external_liveTray_workerThread_x_unsignedInt_function_result_projectFrame_x(void) {
    double *loc_liveTray_wrk_bor_dbl_ptr_in_projection_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+149,loc_liveTray_wrk_own_dbl_arr9_stat_inverse_x[9];
    int_liveTray_wrk_invert_matrix_x_x_void_x(loc_liveTray_wrk_bor_dbl_ptr_in_projection_x,loc_liveTray_wrk_own_dbl_arr9_stat_inverse_x);
    unsigned loc_liveTray_wrk_x_uint_val_mask_candidate_bit=0;
    for (int loc_liveTray_wrk_x_int_val_idx_position_elem=0;loc_liveTray_wrk_x_int_val_idx_position_elem<29;loc_liveTray_wrk_x_int_val_idx_position_elem++) {
        double *loc_liveTray_wrk_bor_dbl_ptr_io_observation_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+158+12*loc_liveTray_wrk_x_int_val_idx_position_elem;
        double *loc_liveTray_wrk_bor_dbl_ptr_in_slot_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+4+5*loc_liveTray_wrk_x_int_val_idx_position_elem;
        if (loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==1 || loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==4) {
            if (!int_liveTray_wrk_project_point_x_x_int_x(loc_liveTray_wrk_own_dbl_arr9_stat_inverse_x,loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[2],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[3],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[4],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x+8)) loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]=0;
            else if (loc_liveTray_wrk_x_int_val_idx_position_elem<25) loc_liveTray_wrk_x_uint_val_mask_candidate_bit|=1u<<loc_liveTray_wrk_x_int_val_idx_position_elem;
        } else if (loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==3 && int_liveTray_wrk_own_dbl_arr506_stat_session_x[3] && !loc_liveTray_wrk_bor_dbl_ptr_in_slot_x[0]) {
            double loc_liveTray_wrk_own_dbl_arr3_res_edge_mm[3];
            if (int_liveTray_wrk_project_point_x_x_int_x(loc_liveTray_wrk_own_dbl_arr9_stat_inverse_x,loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[2],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[3],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[4],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x+8) &&
                int_liveTray_wrk_project_point_x_x_int_x(loc_liveTray_wrk_own_dbl_arr9_stat_inverse_x,loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[2]+loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[4],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[3],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[4],loc_liveTray_wrk_own_dbl_arr3_res_edge_mm)) {
                loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[10]=loc_liveTray_wrk_own_dbl_arr3_res_edge_mm[0];loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[11]=loc_liveTray_wrk_own_dbl_arr3_res_edge_mm[1];loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[5]=1;
            }
        }
    }
    return loc_liveTray_wrk_x_uint_val_mask_candidate_bit;
}

int external_liveTray_workerThread_x_int_function_result_mergeFrame_x(unsigned prm_liveTray_wrk_x_uint_val_mask_target_bit,unsigned prm_liveTray_wrk_x_uint_val_mask_optional_bit,unsigned prm_liveTray_wrk_x_uint_val_mask_accepted_bit,unsigned prm_liveTray_wrk_x_uint_val_mask_replacement_bit,int prm_liveTray_wrk_x_int_val_flag_isTracked_x,int prm_liveTray_wrk_x_int_val_in_width_px,int prm_liveTray_wrk_x_int_val_in_height_px) {
    double *loc_liveTray_wrk_bor_dbl_ptr_in_projection_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+149;
    int loc_liveTray_wrk_x_int_val_flag_isTrayChanged_x=(prm_liveTray_wrk_x_uint_val_mask_accepted_bit&prm_liveTray_wrk_x_uint_val_mask_replacement_bit)!=0;
    if (!int_liveTray_wrk_own_dbl_arr506_stat_session_x[3] && loc_liveTray_wrk_x_int_val_flag_isTrayChanged_x) {
        memset(int_liveTray_wrk_own_dbl_arr506_stat_session_x+4,0,125*sizeof(double));
        int_liveTray_wrk_own_dbl_arr506_stat_session_x[3]=1;
    } else loc_liveTray_wrk_x_int_val_flag_isTrayChanged_x=0;
    int loc_liveTray_wrk_x_int_val_flag_isComplete_x=1;
    unsigned loc_liveTray_wrk_x_uint_val_mask_accepted_bit=0;
    for (int loc_liveTray_wrk_x_int_val_idx_position_elem=0;loc_liveTray_wrk_x_int_val_idx_position_elem<29;loc_liveTray_wrk_x_int_val_idx_position_elem++) {
        unsigned loc_liveTray_wrk_x_uint_val_mask_slot_bit=1u<<loc_liveTray_wrk_x_int_val_idx_position_elem;
        if (!(prm_liveTray_wrk_x_uint_val_mask_target_bit&loc_liveTray_wrk_x_uint_val_mask_slot_bit)) continue;
        double *loc_liveTray_wrk_bor_dbl_ptr_io_observation_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+158+12*loc_liveTray_wrk_x_int_val_idx_position_elem,*loc_liveTray_wrk_bor_dbl_ptr_io_slot_x=int_liveTray_wrk_own_dbl_arr506_stat_session_x+4+5*loc_liveTray_wrk_x_int_val_idx_position_elem;
        int loc_liveTray_wrk_x_int_val_flag_isMeasured_x=loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==4 || (loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==1 && (prm_liveTray_wrk_x_uint_val_mask_accepted_bit&loc_liveTray_wrk_x_uint_val_mask_slot_bit));
        int loc_liveTray_wrk_x_int_val_res_payloadChange_x=loc_liveTray_wrk_x_int_val_flag_isTrayChanged_x && loc_liveTray_wrk_x_int_val_idx_position_elem<25?-1:0;
        if (loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==1 || loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==2 || loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==4)
            loc_liveTray_wrk_x_int_val_res_payloadChange_x=int_liveTray_wrk_merge_observation_x_x_int_x(loc_liveTray_wrk_bor_dbl_ptr_io_slot_x,loc_liveTray_wrk_bor_dbl_ptr_io_observation_x,loc_liveTray_wrk_x_int_val_flag_isMeasured_x,prm_liveTray_wrk_x_int_val_flag_isTracked_x && loc_liveTray_wrk_x_int_val_idx_position_elem<25);
        loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[5]=loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]==3 && loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[5];
        loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[0]=loc_liveTray_wrk_x_int_val_res_payloadChange_x;
        loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[1]=0;
        if (loc_liveTray_wrk_bor_dbl_ptr_io_slot_x[0]==1) {
            loc_liveTray_wrk_x_uint_val_mask_accepted_bit|=loc_liveTray_wrk_x_uint_val_mask_slot_bit;
            if (loc_liveTray_wrk_x_int_val_flag_isMeasured_x) loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[1]=2;
            else if (int_liveTray_wrk_project_point_x_x_int_x(loc_liveTray_wrk_bor_dbl_ptr_in_projection_x,loc_liveTray_wrk_bor_dbl_ptr_io_slot_x[2],loc_liveTray_wrk_bor_dbl_ptr_io_slot_x[3],loc_liveTray_wrk_bor_dbl_ptr_io_slot_x[4],loc_liveTray_wrk_bor_dbl_ptr_io_observation_x+2) &&
                loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[2]>=0 && loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[3]>=0 && loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[2]<prm_liveTray_wrk_x_int_val_in_width_px && loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[3]<prm_liveTray_wrk_x_int_val_in_height_px) loc_liveTray_wrk_bor_dbl_ptr_io_observation_x[1]=1;
        } else if (loc_liveTray_wrk_x_int_val_idx_position_elem<25 && (!(prm_liveTray_wrk_x_uint_val_mask_optional_bit&loc_liveTray_wrk_x_uint_val_mask_slot_bit) || loc_liveTray_wrk_bor_dbl_ptr_io_slot_x[0])) loc_liveTray_wrk_x_int_val_flag_isComplete_x=0;
    }
    int_liveTray_wrk_own_dbl_arr506_stat_session_x[0]=1;
    int_liveTray_wrk_own_dbl_arr506_stat_session_x[2]=loc_liveTray_wrk_x_uint_val_mask_accepted_bit;
    return !int_liveTray_wrk_own_dbl_arr506_stat_session_x[3]?1:loc_liveTray_wrk_x_int_val_flag_isComplete_x?3:2;
}
