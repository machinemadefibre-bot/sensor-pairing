/* Camera centre in tray coordinates. A ray through a measured tray-plane
   point P crosses height z at P+(C-P)*z/H. The same z must satisfy both
   slot axes. The reference rectangles are the physical mold ROIs. */
static double int_volume_wrk_own_dbl_arr103_stat_layout_x[103];
double *slot_volume(void) { return int_volume_wrk_own_dbl_arr103_stat_layout_x; }
static file_vision_any_x_recPoint_val_als_point_x int_volume_wrk_x_point_val_stat_camera_mm, int_volume_wrk_x_point_val_stat_origin_mm;
static double int_volume_wrk_x_dbl_val_stat_ratio_x;

/* Pinhole model, centred principal point and square pixels. If the
   camera supplies no focal length, minimize the equal-length and
   orthogonality residuals of the first two columns of K^-1 H.
   One pixel across the image regularizes the front-facing degeneracy. */
static void int_volume_wrk_calculate_pose_x_x_void_x(double prm_volume_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,double prm_volume_wrk_x_dbl_val_in_centerVerticalCoordinate_mm) {
    int_volume_wrk_x_point_val_stat_origin_mm = (file_vision_any_x_recPoint_val_als_point_x){
        prm_volume_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm, prm_volume_wrk_x_dbl_val_in_centerVerticalCoordinate_mm};
    int_volume_wrk_x_dbl_val_stat_ratio_x=0;
    double loc_volume_wrk_x_dbl_val_stat_imageWidth_px=int_volume_wrk_own_dbl_arr103_stat_layout_x[0],loc_volume_wrk_x_dbl_val_stat_imageHeight_px=int_volume_wrk_own_dbl_arr103_stat_layout_x[1],loc_volume_wrk_x_dbl_val_stat_focalLength_px=int_volume_wrk_own_dbl_arr103_stat_layout_x[2];
    if (!(loc_volume_wrk_x_dbl_val_stat_imageWidth_px>0 && loc_volume_wrk_x_dbl_val_stat_imageHeight_px>0)) return;
    file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_horizontalAxis_x = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][0] -
            loc_volume_wrk_x_dbl_val_stat_imageWidth_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][0] -
            loc_volume_wrk_x_dbl_val_stat_imageHeight_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0]};
    file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_verticalAxis_x = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][1] -
            loc_volume_wrk_x_dbl_val_stat_imageWidth_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][1] -
            loc_volume_wrk_x_dbl_val_stat_imageHeight_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1]};
    file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_translation_x = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][2] -
            loc_volume_wrk_x_dbl_val_stat_imageWidth_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][2] -
            loc_volume_wrk_x_dbl_val_stat_imageHeight_px * .5 * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2]};
    double loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x = int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0],
           loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x = int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1],
           loc_volume_wrk_x_dbl_val_stat_thirdCoefficient_x = int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2];
    if (!(loc_volume_wrk_x_dbl_val_stat_focalLength_px>0)) {
        double loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px=fmax(loc_volume_wrk_x_dbl_val_stat_imageWidth_px,loc_volume_wrk_x_dbl_val_stat_imageHeight_px);
        double loc_volume_wrk_x_dbl_val_stat_regularizer_x =
            (loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                    loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                    loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                    loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                    loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) /
            (loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px * loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px * loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px);
        double loc_volume_wrk_x_dbl_val_stat_squareDifference_x=loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x*loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x-loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x*loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x,loc_volume_wrk_x_dbl_val_stat_doubleProduct_x=2*loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x*loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x;
        double loc_volume_wrk_x_dbl_val_stat_squaredFocalLength_squarePixel =
            (loc_volume_wrk_x_dbl_val_stat_regularizer_x * loc_volume_wrk_x_dbl_val_stat_regularizer_x *
                    loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px * loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px -
                loc_volume_wrk_x_dbl_val_stat_squareDifference_x *
                    (loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                        loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                        loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                        loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) -
                loc_volume_wrk_x_dbl_val_stat_doubleProduct_x * 2 *
                    (loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                        loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)) /
            (loc_volume_wrk_x_dbl_val_stat_regularizer_x * loc_volume_wrk_x_dbl_val_stat_regularizer_x +
                loc_volume_wrk_x_dbl_val_stat_squareDifference_x * loc_volume_wrk_x_dbl_val_stat_squareDifference_x +
                loc_volume_wrk_x_dbl_val_stat_doubleProduct_x * loc_volume_wrk_x_dbl_val_stat_doubleProduct_x);
        loc_volume_wrk_x_dbl_val_stat_focalLength_px=loc_volume_wrk_x_dbl_val_stat_squaredFocalLength_squarePixel>0?sqrt(loc_volume_wrk_x_dbl_val_stat_squaredFocalLength_squarePixel):loc_volume_wrk_x_dbl_val_stat_priorFocalLength_px;
    }
    loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x*=loc_volume_wrk_x_dbl_val_stat_focalLength_px; loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x*=loc_volume_wrk_x_dbl_val_stat_focalLength_px; loc_volume_wrk_x_dbl_val_stat_thirdCoefficient_x*=loc_volume_wrk_x_dbl_val_stat_focalLength_px;
    double loc_volume_wrk_x_dbl_val_stat_horizontalSquare_x =
               loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
               loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
               loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x * loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x,
           loc_volume_wrk_x_dbl_val_stat_verticalSquare_x =
               loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
               loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
               loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x * loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x;
    double loc_volume_wrk_x_dbl_val_stat_axisProduct_x =
        loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
        loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
            loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
        loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x * loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x;
    double loc_volume_wrk_x_dbl_val_stat_horizontalTranslationProduct_x =
               loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_translation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
               loc_volume_wrk_x_point_val_stat_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_translation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
               loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x * loc_volume_wrk_x_dbl_val_stat_thirdCoefficient_x,
           loc_volume_wrk_x_dbl_val_stat_verticalTranslationProduct_x =
               loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_translation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
               loc_volume_wrk_x_point_val_stat_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                   loc_volume_wrk_x_point_val_stat_translation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
               loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x * loc_volume_wrk_x_dbl_val_stat_thirdCoefficient_x;
    double loc_volume_wrk_x_dbl_val_stat_determinant_x=loc_volume_wrk_x_dbl_val_stat_horizontalSquare_x*loc_volume_wrk_x_dbl_val_stat_verticalSquare_x-loc_volume_wrk_x_dbl_val_stat_axisProduct_x*loc_volume_wrk_x_dbl_val_stat_axisProduct_x;
    if (!(loc_volume_wrk_x_dbl_val_stat_determinant_x>0)) return;
    int_volume_wrk_x_point_val_stat_camera_mm=(file_vision_any_x_recPoint_val_als_point_x){(loc_volume_wrk_x_dbl_val_stat_axisProduct_x*loc_volume_wrk_x_dbl_val_stat_verticalTranslationProduct_x-loc_volume_wrk_x_dbl_val_stat_verticalSquare_x*loc_volume_wrk_x_dbl_val_stat_horizontalTranslationProduct_x)/loc_volume_wrk_x_dbl_val_stat_determinant_x,(loc_volume_wrk_x_dbl_val_stat_axisProduct_x*loc_volume_wrk_x_dbl_val_stat_horizontalTranslationProduct_x-loc_volume_wrk_x_dbl_val_stat_horizontalSquare_x*loc_volume_wrk_x_dbl_val_stat_verticalTranslationProduct_x)/loc_volume_wrk_x_dbl_val_stat_determinant_x};
    double loc_volume_wrk_x_dbl_val_stat_cameraHeight_mm=fabs(int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_volume_wrk_x_point_val_stat_horizontalAxis_x,loc_volume_wrk_x_point_val_stat_verticalAxis_x)*loc_volume_wrk_x_dbl_val_stat_thirdCoefficient_x+int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_volume_wrk_x_point_val_stat_verticalAxis_x,loc_volume_wrk_x_point_val_stat_translation_x)*loc_volume_wrk_x_dbl_val_stat_firstCoefficient_x+int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_volume_wrk_x_point_val_stat_translation_x,loc_volume_wrk_x_point_val_stat_horizontalAxis_x)*loc_volume_wrk_x_dbl_val_stat_secondCoefficient_x)/sqrt(loc_volume_wrk_x_dbl_val_stat_determinant_x*(loc_volume_wrk_x_dbl_val_stat_horizontalSquare_x+loc_volume_wrk_x_dbl_val_stat_verticalSquare_x)*.5);
    if (loc_volume_wrk_x_dbl_val_stat_cameraHeight_mm>10 && isfinite(loc_volume_wrk_x_dbl_val_stat_cameraHeight_mm)) int_volume_wrk_x_dbl_val_stat_ratio_x=10/loc_volume_wrk_x_dbl_val_stat_cameraHeight_mm;
}

/* Extremal projected offsets of the two faces, in reference-plane mm. */
static void int_volume_wrk_get_extent_x_x_void_x(double prm_volume_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,double prm_volume_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,double *prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm,double *prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm) {
    int_volume_wrk_calculate_pose_x_x_void_x(prm_volume_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,prm_volume_wrk_x_dbl_val_in_centerVerticalCoordinate_mm);
    if (int_volume_wrk_x_dbl_val_stat_ratio_x>0) {
        /* Preserve decoding context for a full symbol centred on a face
           boundary. The 14 mm labels on the receiver molds span at most
           14 * sqrt(2) mm even when rotated. Other molds fall back to
           the narrowest opening.
           This padding never participates in the ray test. */
        double loc_volume_wrk_x_dbl_val_stat_span_mm=fmin(*prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm,*prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm);
        if (int_tray_wrk_x_int_val_cnt_faceSlot_elem)
            loc_volume_wrk_x_dbl_val_stat_span_mm=20.;
        else for (int loc_volume_wrk_x_int_val_idx_layout_elem=3;loc_volume_wrk_x_int_val_idx_layout_elem<103;loc_volume_wrk_x_int_val_idx_layout_elem+=4)
            if (int_volume_wrk_own_dbl_arr103_stat_layout_x[loc_volume_wrk_x_int_val_idx_layout_elem+2]>0 && int_volume_wrk_own_dbl_arr103_stat_layout_x[loc_volume_wrk_x_int_val_idx_layout_elem+3]>0)
                loc_volume_wrk_x_dbl_val_stat_span_mm=fmin(loc_volume_wrk_x_dbl_val_stat_span_mm,fmin(int_volume_wrk_own_dbl_arr103_stat_layout_x[loc_volume_wrk_x_int_val_idx_layout_elem+2],int_volume_wrk_own_dbl_arr103_stat_layout_x[loc_volume_wrk_x_int_val_idx_layout_elem+3]));
        /* At the 8/12/16 pixel-per-mm scales, padding each side by
           whole quarter millimetres keeps every original sample in phase. */
        double loc_volume_wrk_x_dbl_val_stat_extra_x=(int_volume_wrk_x_dbl_val_stat_ratio_x/(1-int_volume_wrk_x_dbl_val_stat_ratio_x));
        *prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm=1.15*(*prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm)+.5*ceil(2*fmax(0,loc_volume_wrk_x_dbl_val_stat_extra_x*(2*fabs(prm_volume_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm-int_volume_wrk_x_point_val_stat_camera_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x)+*prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm)+loc_volume_wrk_x_dbl_val_stat_span_mm-.15*(*prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm)));
        *prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm=1.15*(*prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm)+.5*ceil(2*fmax(0,loc_volume_wrk_x_dbl_val_stat_extra_x*(2*fabs(prm_volume_wrk_x_dbl_val_in_centerVerticalCoordinate_mm-int_volume_wrk_x_point_val_stat_camera_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)+*prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm)+loc_volume_wrk_x_dbl_val_stat_span_mm-.15*(*prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm)));
    } else {
        *prm_volume_wrk_bor_dbl_ptr_io_regionWidth_mm*=1.15;
        *prm_volume_wrk_bor_dbl_ptr_io_regionHeight_mm*=1.15;
    }
}

static int int_volume_wrk_clip_extent_x_x_int_x(double prm_volume_wrk_x_dbl_val_in_offset_x,double prm_volume_wrk_x_dbl_val_in_direction_x,double prm_volume_wrk_x_dbl_val_in_halfExtent_x,double *prm_volume_wrk_bor_dbl_ptr_io_lowerRatio_x,double *prm_volume_wrk_bor_dbl_ptr_io_upperRatio_x) {
    if (prm_volume_wrk_x_dbl_val_in_direction_x==0) return fabs(prm_volume_wrk_x_dbl_val_in_offset_x)<prm_volume_wrk_x_dbl_val_in_halfExtent_x;
    *prm_volume_wrk_bor_dbl_ptr_io_lowerRatio_x=fmax(*prm_volume_wrk_bor_dbl_ptr_io_lowerRatio_x,(-prm_volume_wrk_x_dbl_val_in_halfExtent_x-copysign(1.,prm_volume_wrk_x_dbl_val_in_direction_x)*prm_volume_wrk_x_dbl_val_in_offset_x)/fabs(prm_volume_wrk_x_dbl_val_in_direction_x));
    *prm_volume_wrk_bor_dbl_ptr_io_upperRatio_x=fmin(*prm_volume_wrk_bor_dbl_ptr_io_upperRatio_x,(prm_volume_wrk_x_dbl_val_in_halfExtent_x-copysign(1.,prm_volume_wrk_x_dbl_val_in_direction_x)*prm_volume_wrk_x_dbl_val_in_offset_x)/fabs(prm_volume_wrk_x_dbl_val_in_direction_x));
    return *prm_volume_wrk_bor_dbl_ptr_io_lowerRatio_x<*prm_volume_wrk_bor_dbl_ptr_io_upperRatio_x;
}
static int int_volume_wrk_is_insideVolume_x_x_int_x(file_vision_any_x_recPoint_val_als_point_x prm_volume_wrk_x_point_val_in_offset_x,
    double prm_volume_wrk_x_dbl_val_in_halfWidth_x,
    double prm_volume_wrk_x_dbl_val_in_halfHeight_x,
    file_vision_any_x_recPoint_val_als_point_x prm_volume_wrk_x_point_val_in_delta_x) {
    double loc_volume_wrk_x_dbl_val_stat_lowerRatio_x=-int_volume_wrk_x_dbl_val_stat_ratio_x,loc_volume_wrk_x_dbl_val_stat_upperRatio_x=int_volume_wrk_x_dbl_val_stat_ratio_x;
    return int_volume_wrk_clip_extent_x_x_int_x(prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,prm_volume_wrk_x_point_val_in_delta_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,prm_volume_wrk_x_dbl_val_in_halfWidth_x,&loc_volume_wrk_x_dbl_val_stat_lowerRatio_x,&loc_volume_wrk_x_dbl_val_stat_upperRatio_x) &&
           int_volume_wrk_clip_extent_x_x_int_x(prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,prm_volume_wrk_x_point_val_in_delta_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,prm_volume_wrk_x_dbl_val_in_halfHeight_x,&loc_volume_wrk_x_dbl_val_stat_lowerRatio_x,&loc_volume_wrk_x_dbl_val_stat_upperRatio_x);
}
static int int_volume_wrk_is_uniquePoint_x_x_int_x(file_vision_any_x_recPoint_val_als_point_x prm_volume_wrk_x_point_val_in_offset_x,double prm_volume_wrk_x_dbl_val_in_halfWidth_x,double prm_volume_wrk_x_dbl_val_in_halfHeight_x) {
    if (int_tray_wrk_x_int_val_flag_isCloseUp_x || !int_volume_wrk_x_dbl_val_stat_ratio_x)
        return fabs(prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) <
                   prm_volume_wrk_x_dbl_val_in_halfWidth_x &&
               fabs(prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) <
                   prm_volume_wrk_x_dbl_val_in_halfHeight_x;
    file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_absolute_mm = {
        int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
            prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
        int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
            prm_volume_wrk_x_point_val_in_offset_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x};
    file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_direction_mm =
        int_vision_wrk_subtract_point_x_x_point_x(int_volume_wrk_x_point_val_stat_camera_mm, loc_volume_wrk_x_point_val_stat_absolute_mm);
    if (!int_volume_wrk_is_insideVolume_x_x_int_x(prm_volume_wrk_x_point_val_in_offset_x,prm_volume_wrk_x_dbl_val_in_halfWidth_x,prm_volume_wrk_x_dbl_val_in_halfHeight_x,loc_volume_wrk_x_point_val_stat_direction_mm)) return 0;
    for (int loc_volume_wrk_x_int_val_idx_layout_elem=3;loc_volume_wrk_x_int_val_idx_layout_elem<103;loc_volume_wrk_x_int_val_idx_layout_elem+=4) {
        const double *loc_volume_wrk_bor_dbl_ptrC_stat_row_x=int_volume_wrk_own_dbl_arr103_stat_layout_x+loc_volume_wrk_x_int_val_idx_layout_elem;
        if (loc_volume_wrk_bor_dbl_ptrC_stat_row_x[0] ==
                int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x &&
            loc_volume_wrk_bor_dbl_ptrC_stat_row_x[1] ==
                int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)
            continue;
        file_vision_any_x_recPoint_val_als_point_x loc_volume_wrk_x_point_val_stat_other_mm = {
            loc_volume_wrk_x_point_val_stat_absolute_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                loc_volume_wrk_bor_dbl_ptrC_stat_row_x[0],
            loc_volume_wrk_x_point_val_stat_absolute_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                loc_volume_wrk_bor_dbl_ptrC_stat_row_x[1]};
        if (int_volume_wrk_is_insideVolume_x_x_int_x(loc_volume_wrk_x_point_val_stat_other_mm,loc_volume_wrk_bor_dbl_ptrC_stat_row_x[2]*.5,loc_volume_wrk_bor_dbl_ptrC_stat_row_x[3]*.5,loc_volume_wrk_x_point_val_stat_direction_mm)) return 0;
    }
    return 1;
}
