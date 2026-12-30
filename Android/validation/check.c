#include "../engine/binding.h"
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
uint8_t *photo(unsigned,unsigned);
void release_photo(void);
int push_rows(unsigned), focus(void),locate(void),multiple(void);
int locate_step(unsigned),single_step(unsigned);
const char *read_slot(int,double,double,double,double),*single(void);
void mark_multiple(int),begin_pair(void),assign(int,int,int),swap_slots(int,int);
int complete(void),input_size(void),set_target(int,int),expected(int),actual(int),status(int),warn_value(int),alarm_value(int);
char *input(void);
int set_marker(int,double,double),corner_issue(void);
unsigned corner_mask(void);
const char *identity(int),*original(int);

static void int_testPairing_call_assign_code_x_x_void_x(int prm_testPairing_call_x_int_val_idx_slot_elem,
    const char *prm_testPairing_call_bor_char_ptrC_in_rawCode_byte,
    int prm_testPairing_call_x_int_val_in_deviceType_x) {
    assert(strlen(prm_testPairing_call_bor_char_ptrC_in_rawCode_byte)<(unsigned)input_size());
    strcpy(input(), prm_testPairing_call_bor_char_ptrC_in_rawCode_byte);
    assign(prm_testPairing_call_x_int_val_idx_slot_elem, prm_testPairing_call_x_int_val_in_deviceType_x, -1);
}
static void int_testPairing_call_validate_plan_x_x_void_x(void) {
    assert(!ext_binding_call_get_cornerBit_x_x_uint_bit(-1) && !ext_binding_call_get_cornerBit_x_x_uint_bit(4) &&
           ext_binding_call_get_cornerBit_x_x_uint_bit(3) == 8);
    for (int loc_testPairing_call_x_int_val_in_observationMask_bit = 0; loc_testPairing_call_x_int_val_in_observationMask_bit < 16;
        loc_testPairing_call_x_int_val_in_observationMask_bit++)
        assert(!ext_binding_call_is_distinctObservation_x_x_int_x(loc_testPairing_call_x_int_val_in_observationMask_bit & 1,
                   loc_testPairing_call_x_int_val_in_observationMask_bit & 2,
                   loc_testPairing_call_x_int_val_in_observationMask_bit & 4,
                   loc_testPairing_call_x_int_val_in_observationMask_bit & 8) ==
               (!(loc_testPairing_call_x_int_val_in_observationMask_bit & 1) ||
                   loc_testPairing_call_x_int_val_in_observationMask_bit == 13));
    assert(logical_slot(-1,1)<0 && logical_slot(0,13)<0);
    for (int loc_testPairing_call_x_int_val_idx_trayPass_elem = 0; loc_testPairing_call_x_int_val_idx_trayPass_elem < 2;
        loc_testPairing_call_x_int_val_idx_trayPass_elem++)
        for (int loc_testPairing_call_x_int_val_idx_slot_elem = 1; loc_testPairing_call_x_int_val_idx_slot_elem <= 12;
            loc_testPairing_call_x_int_val_idx_slot_elem++)
            assert(logical_slot(loc_testPairing_call_x_int_val_idx_trayPass_elem, loc_testPairing_call_x_int_val_idx_slot_elem) ==
                   (loc_testPairing_call_x_int_val_idx_trayPass_elem
                           ? (loc_testPairing_call_x_int_val_idx_slot_elem && loc_testPairing_call_x_int_val_idx_slot_elem <= 6
                                     ? loc_testPairing_call_x_int_val_idx_slot_elem + 12
                                     : -1)
                           : loc_testPairing_call_x_int_val_idx_slot_elem));
    for (int loc_testPairing_call_x_int_val_idx_slot_elem = -1; loc_testPairing_call_x_int_val_idx_slot_elem <= 19;
        loc_testPairing_call_x_int_val_idx_slot_elem++)
        for (int loc_testPairing_call_x_int_val_in_deviceType_x = -1; loc_testPairing_call_x_int_val_in_deviceType_x <= 5;
            loc_testPairing_call_x_int_val_in_deviceType_x++)
            assert(ext_binding_call_get_targetType_x_x_int_x(
                       loc_testPairing_call_x_int_val_idx_slot_elem, loc_testPairing_call_x_int_val_in_deviceType_x) ==
                   (!loc_testPairing_call_x_int_val_idx_slot_elem ? 5
                       : loc_testPairing_call_x_int_val_idx_slot_elem > 0 && loc_testPairing_call_x_int_val_idx_slot_elem <= 18 &&
                               loc_testPairing_call_x_int_val_in_deviceType_x > 0 && loc_testPairing_call_x_int_val_in_deviceType_x < 5
                           ? loc_testPairing_call_x_int_val_in_deviceType_x
                           : -1));
    assert(ext_binding_call_is_validRegion_x_x_int_x(2,4096)&&ext_binding_call_is_validRegion_x_x_int_x(4096,2));
    assert(!ext_binding_call_is_validRegion_x_x_int_x(1, 4096) && !ext_binding_call_is_validRegion_x_x_int_x(4096, 1) &&
           !ext_binding_call_is_validRegion_x_x_int_x(4097, 2) && !ext_binding_call_is_validRegion_x_x_int_x(2, 4097));
    assert(!ext_binding_call_is_validStripe_x_x_int_x(1,2,0));
    assert(!*identity(-1)&&!*original(19));
    assert(!actual(19)&&status(19)==file_binding_any_x_int_val_cnst_off_x&&expected(19)==file_binding_any_x_int_val_cnst_off_x);
    begin_pair();
    assert(!complete());
    for (int loc_testPairing_call_x_int_val_idx_slot_elem = 1; loc_testPairing_call_x_int_val_idx_slot_elem <= 6;
        loc_testPairing_call_x_int_val_idx_slot_elem++)
        assert(set_target(loc_testPairing_call_x_int_val_idx_slot_elem, 1));
    for (int loc_testPairing_call_x_int_val_idx_slot_elem = 1; loc_testPairing_call_x_int_val_idx_slot_elem <= 6;
        loc_testPairing_call_x_int_val_idx_slot_elem++)
        assert(
            warn_value(loc_testPairing_call_x_int_val_idx_slot_elem) + 15 == alarm_value(loc_testPairing_call_x_int_val_idx_slot_elem));
    assert(set_target(7,2)&&warn_value(7)==65&&set_target(7,0));
    assert(!set_marker(4,0,0)&&!set_marker(0,0,0));
    strcpy(input(),"GW");
    assert(!set_marker(0,NAN,0)&&!set_marker(0,0,NAN));
    strcpy(input(),"Vendor_007");assign(1,0,1);assert(status(1)==file_binding_any_x_int_val_cnst_accept_x);
    assign(1,0,6);assert(status(1)==file_binding_any_x_int_val_cnst_format_x);
    assign(1,0,0);assert(status(1)==file_binding_any_x_int_val_cnst_unverified_x);
    assign(-1,1,-1);swap_slots(0,19);swap_slots(-1,2);
    assert(!set_target(0,1)&&!set_target(19,2)&&!set_target(1,-1)&&!set_target(1,5));
    assert(set_target(1,4)&&status(0)==file_binding_any_x_int_val_cnst_optional_x);
    assert(ext_binding_call_get_pairingDecision_x_x_int_x(3,-1,1,1,1)==file_binding_any_x_int_val_cnst_off_x);
    int_testPairing_call_assign_code_x_x_void_x(1,"0123456789aBCDeF",0);assert(status(1)==file_binding_any_x_int_val_cnst_unverified_x);
    int_testPairing_call_assign_code_x_x_void_x(1,"0123456789abcdef",4);assert(status(1)==file_binding_any_x_int_val_cnst_accept_x);
    int_testPairing_call_assign_code_x_x_void_x(2, "{\"id\":\"A5678900\",\"type\":\"S1\",\"v\":1}", 0);
    assert(status(2) == file_binding_any_x_int_val_cnst_accept_x);
    int_testPairing_call_assign_code_x_x_void_x(3, "https://a/?foo&sn=b2345678&device_type=S1#part", 0);
    assert(status(3) == file_binding_any_x_int_val_cnst_accept_x);
    int_testPairing_call_assign_code_x_x_void_x(4, "YT|S2|A5678900|ab", 0);
    assert(status(4) == file_binding_any_x_int_val_cnst_duplicate_x && status(2) == file_binding_any_x_int_val_cnst_duplicate_x &&
           !complete());
    assert(set_target(4, 2) && status(4) == file_binding_any_x_int_val_cnst_duplicate_x &&
           status(2) == file_binding_any_x_int_val_cnst_duplicate_x);
    int_testPairing_call_assign_code_x_x_void_x(4, "YT|S1|A5678900", 0);
    assert(set_target(4, 1) && status(4) == file_binding_any_x_int_val_cnst_duplicate_x &&
           status(2) == file_binding_any_x_int_val_cnst_duplicate_x);
    swap_slots(2,4);assert(!strcmp(original(2),"YT|S1|A5678900")&&!strcmp(identity(4),"A5678900"));
    int_testPairing_call_assign_code_x_x_void_x(0,"YT|GW|20260088|3A",0);assert(status(0)==file_binding_any_x_int_val_cnst_accept_x);
    int_testPairing_call_assign_code_x_x_void_x(0,"",0);assert(status(0)==file_binding_any_x_int_val_cnst_optional_x);
    mark_multiple(0);assert(status(0)==file_binding_any_x_int_val_cnst_multiple_x && !complete());mark_multiple(22);
    int_testPairing_call_assign_code_x_x_void_x(0,"",0);assert(status(0)==file_binding_any_x_int_val_cnst_optional_x);
    int_testPairing_call_assign_code_x_x_void_x(1,"https://a?id=ABCDEFG%48&type=S4",0); assert(!strcmp(identity(1),"ABCDEFGH"));
    int_testPairing_call_assign_code_x_x_void_x(1,"{ \"id\": 12345 , \"type\": \"S4\" }",0);assert(!strcmp(identity(1),"12345"));
    int_testPairing_call_assign_code_x_x_void_x(2,"YT|S1|AB720",0);assert(!strcmp(original(2),"YT|S1|AB720"));
    int_testPairing_call_assign_code_x_x_void_x(5,"{\"device_id\":\"2\",\"device_type\":\"S1\"}",0);
    int_testPairing_call_assign_code_x_x_void_x(6,"https://e?type=s1&id=555",0);
    assert(complete()==6);
    const char *loc_testPairing_call_own_char_arr34PtrC_in_invalidCode_byte[] = {"{\"id\":false}",
        "{\"id\":null}",
        "{\"id\":01}",
        "{\"id\":\"x\" \"type\":\"S1\"}",
        "{\"id\":\"A\\u00aF\"}",
        "{\"id\":\"A\\u0g\"}",
        "{\"id\":\"A\\q\"}",
        "http://e?id=hello%00",
        "http://e?id=X%AZ",
        "http://e?id=X%0Z",
        "http://e?id=0+1",
        "http://e?sn=X%7CY",
        "1",
        "|S1|X",
        "YT|S1",
        "YT||X",
        "YT|S1||7F",
        "YT|S1|X|",
        "YT|S1|X|1|2",
        "MOLD|12P_V1|TL",
        "YT|SA|A",
        "1234X6789",
        "YT|S1|X B",
        "YT|S1|A\nB",
        "YT|S1|A\\B",
        "{",
        "{\"id\":\"X\"",
        "{\"id\":\"X\",\"id\":\"Y\"}",
        "{\"id\":[]}",
        "https://abc",
        "https://a?sn=&type=GW",
        "https://a?type=",
        "https://a?type=S1&type=GW",
        "http://a?type=T&id=1"};
    for (unsigned loc_testPairing_call_x_uint_val_idx_invalidCode_elem = 0;
        loc_testPairing_call_x_uint_val_idx_invalidCode_elem < sizeof loc_testPairing_call_own_char_arr34PtrC_in_invalidCode_byte /
                                                                   sizeof *loc_testPairing_call_own_char_arr34PtrC_in_invalidCode_byte;
        loc_testPairing_call_x_uint_val_idx_invalidCode_elem++) {
        int_testPairing_call_assign_code_x_x_void_x(
            1, loc_testPairing_call_own_char_arr34PtrC_in_invalidCode_byte[loc_testPairing_call_x_uint_val_idx_invalidCode_elem], 0);
        assert(status(1) == file_binding_any_x_int_val_cnst_format_x);
    }
}
static const char *int_testPairing_call_read_region_x_bor_charPtrC_byte(int prm_testPairing_call_x_int_val_idx_slot_elem){
    return read_slot(prm_testPairing_call_x_int_val_idx_slot_elem,
        73 + 142 * ((prm_testPairing_call_x_int_val_idx_slot_elem - 1) % 3),
        85 + 114 * ((prm_testPairing_call_x_int_val_idx_slot_elem - 1) / 3),
        122,
        94);
}
static void int_testPairing_call_set_marker_x_x_void_x(void){
    const char *loc_testPairing_call_own_char_arr4PtrC_in_cornerName_byte[]={"TL","TR","BR","BL"};
    for (int loc_testPairing_call_x_int_val_idx_corner_elem = 0; loc_testPairing_call_x_int_val_idx_corner_elem < 4;
        loc_testPairing_call_x_int_val_idx_corner_elem++) {
        sprintf(input(),
            "MOLD|12P_V1|%s",
            loc_testPairing_call_own_char_arr4PtrC_in_cornerName_byte[loc_testPairing_call_x_int_val_idx_corner_elem]);
        assert(set_marker(loc_testPairing_call_x_int_val_idx_corner_elem,
            loc_testPairing_call_x_int_val_idx_corner_elem == 0 || loc_testPairing_call_x_int_val_idx_corner_elem == 3 ? 21 : 409,
            loc_testPairing_call_x_int_val_idx_corner_elem < 2 ? 21 : 491));
    }
}
int main(int prm_testPairing_call_x_int_val_cnt_argument_elem,char **prm_testPairing_call_bor_char_ptrPtr_in_argument_byte) {
    int_testPairing_call_validate_plan_x_x_void_x();int_testPairing_call_set_marker_x_x_void_x();
    assert(!photo(0,100)&&!photo(100,0)&&!photo(0xffffffff,3)&&!photo(99999999,1));
    assert(!single()&&!int_testPairing_call_read_region_x_bor_charPtrC_byte(1)&&locate()<0&&!focus()&&!push_rows(0));
    assert(photo(1,1)&&!push_rows(129)&&!push_rows(2)&&!focus()&&!single()&&locate()<0);
    assert(push_rows(1)&&!focus()&&!single()&&locate()<0);
    assert(single_step(3)<0 && locate_step(14)<0);
    release_photo();
    for (int loc_testPairing_call_x_int_val_idx_argument_elem = 1;
        loc_testPairing_call_x_int_val_idx_argument_elem < prm_testPairing_call_x_int_val_cnt_argument_elem;
        loc_testPairing_call_x_int_val_idx_argument_elem++) {
        FILE *loc_testPairing_call_own_file_ptr_hdl_imageFile_x =
            fopen(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem], "rb");
        assert(loc_testPairing_call_own_file_ptr_hdl_imageFile_x);
        unsigned loc_testPairing_call_x_uint_val_dim_width_px, loc_testPairing_call_x_uint_val_dim_height_px;
        assert(fread(&loc_testPairing_call_x_uint_val_dim_width_px, 4, 1, loc_testPairing_call_own_file_ptr_hdl_imageFile_x) &&
               fread(&loc_testPairing_call_x_uint_val_dim_height_px, 4, 1, loc_testPairing_call_own_file_ptr_hdl_imageFile_x));
        uint8_t *loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte =
            photo(loc_testPairing_call_x_uint_val_dim_width_px, loc_testPairing_call_x_uint_val_dim_height_px);
        assert(loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte);
        for (unsigned loc_testPairing_call_x_uint_val_idx_sourceRow_row = 0;
            loc_testPairing_call_x_uint_val_idx_sourceRow_row < loc_testPairing_call_x_uint_val_dim_height_px;
            loc_testPairing_call_x_uint_val_idx_sourceRow_row += 128) {
            unsigned loc_testPairing_call_x_uint_val_cnt_loadedRow_row =
                loc_testPairing_call_x_uint_val_dim_height_px - loc_testPairing_call_x_uint_val_idx_sourceRow_row > 128
                    ? 128
                    : loc_testPairing_call_x_uint_val_dim_height_px - loc_testPairing_call_x_uint_val_idx_sourceRow_row;
            assert(fread(loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte,
                       1,
                       loc_testPairing_call_x_uint_val_cnt_loadedRow_row * loc_testPairing_call_x_uint_val_dim_width_px,
                       loc_testPairing_call_own_file_ptr_hdl_imageFile_x) ==
                   loc_testPairing_call_x_uint_val_dim_width_px * loc_testPairing_call_x_uint_val_cnt_loadedRow_row);
            for (unsigned loc_testPairing_call_x_uint_val_idx_pixel_px =
                     loc_testPairing_call_x_uint_val_cnt_loadedRow_row * loc_testPairing_call_x_uint_val_dim_width_px;
                loc_testPairing_call_x_uint_val_idx_pixel_px--;) {
                loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte[4 * loc_testPairing_call_x_uint_val_idx_pixel_px + 2] =
                    loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte[4 * loc_testPairing_call_x_uint_val_idx_pixel_px + 1] =
                        loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte[4 * loc_testPairing_call_x_uint_val_idx_pixel_px] =
                            loc_testPairing_call_bor_u8_ptr_out_pixelBuffer_byte[loc_testPairing_call_x_uint_val_idx_pixel_px];
            }
            assert(push_rows(loc_testPairing_call_x_uint_val_cnt_loadedRow_row));
        }
        fclose(loc_testPairing_call_own_file_ptr_hdl_imageFile_x);
        int loc_testPairing_call_x_int_val_res_sharpness_x=focus();
        if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                "tagonly.gray"))
            assert(!*single());
        else if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "two.gray") ||
                 strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "low-one.gray") ||
                 strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "normal-one.gray"))
            assert(!*single() && multiple());
        else if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "one.gray"))
            assert(*single() && !multiple());
        else if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "url.gray")) {
            begin_pair();assert(set_target(1,1));int_testPairing_call_assign_code_x_x_void_x(1,single(),0);
            assert(!multiple()&&status(1)==file_binding_any_x_int_val_cnst_accept_x&&!strcmp(identity(1),"ABCDEF2600123456789"));
        } else if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                       "extra_corner.gray") ||
                   strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                       "bad.gray") ||
                   strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                       "blank.gray") ||
                   strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                       "mirror.gray"))
            assert(locate() < 0);
        else {
            assert(loc_testPairing_call_x_int_val_res_sharpness_x > 0 && locate() == 1 &&
                   corner_mask() ==
                       (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                            "clipped.gray")
                               ? 14u
                               : 15u) &&
                   corner_issue() == -1);
            begin_pair();
            for (int loc_testPairing_call_x_int_val_idx_slot_elem = 1; loc_testPairing_call_x_int_val_idx_slot_elem <= 12;
                loc_testPairing_call_x_int_val_idx_slot_elem++)
                assert(set_target(loc_testPairing_call_x_int_val_idx_slot_elem,
                    loc_testPairing_call_x_int_val_idx_slot_elem <= 6   ? 1
                    : loc_testPairing_call_x_int_val_idx_slot_elem <= 9 ? 2
                                                                        : 3));
            assert(
                !int_testPairing_call_read_region_x_bor_charPtrC_byte(-1) && !int_testPairing_call_read_region_x_bor_charPtrC_byte(13));
            assert(!read_slot(1,73,85,0,45)&&!read_slot(1,73,85,66,0));
            assert(!read_slot(1,73,85,INFINITY,45)&&!read_slot(1,73,85,66,INFINITY));
            assert(!read_slot(1,73,85,1.79e308,45));
            for (int loc_testPairing_call_x_int_val_idx_slot_elem = 1; loc_testPairing_call_x_int_val_idx_slot_elem <= 12;
                loc_testPairing_call_x_int_val_idx_slot_elem++) {
                int_testPairing_call_assign_code_x_x_void_x(loc_testPairing_call_x_int_val_idx_slot_elem,
                    int_testPairing_call_read_region_x_bor_charPtrC_byte(loc_testPairing_call_x_int_val_idx_slot_elem),
                    0);
                if(multiple())mark_multiple(loc_testPairing_call_x_int_val_idx_slot_elem);
            }
            /* Imported geometry can extend beyond a cropped photo or use a different
               mold version. Never borrow an edge pixel or silently accept the tag. */
            if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "base.gray")) {
                assert(!read_slot(1,73,85,0.01,45));
                assert(!*read_slot(1,-20,-30,10,10));
                assert(!*read_slot(1,460,540,10,10));
                assert(!*read_slot(1,130,-30,10,10));
                assert(!*read_slot(1,215,540,10,10));
                strcpy(input(),"MOLD|12P_V2|TL");
                assert(set_marker(0,21,21)&&locate()==-2&&corner_issue()==-2);
                strcpy(input(),"MOLD|12P_V1|TL");
                assert(set_marker(0,409,21)&&locate()==-2&&corner_issue()==-3);
                int_testPairing_call_set_marker_x_x_void_x();
            }
            if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "double.gray"))
                assert(status(1) == file_binding_any_x_int_val_cnst_multiple_x);
            if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "outside.gray"))
                assert(status(1) == file_binding_any_x_int_val_cnst_missing_x);
            if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "two_scale.gray") ||
                strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "mixed.gray") ||
                strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "low.gray"))
                assert(status(1) == file_binding_any_x_int_val_cnst_multiple_x);
            if (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                    "mixed.gray"))
                assert(status(2) == file_binding_any_x_int_val_cnst_multiple_x);
            assert(
                complete() ==
                (strstr(prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                     "gap.gray") ||
                            strstr(
                                prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                                "double.gray") ||
                            strstr(
                                prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                                "outside.gray") ||
                            strstr(
                                prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                                "two_scale.gray") ||
                            strstr(
                                prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                                "mixed.gray") ||
                            strstr(
                                prm_testPairing_call_bor_char_ptrPtr_in_argument_byte[loc_testPairing_call_x_int_val_idx_argument_elem],
                                "low.gray")
                        ? 0
                        : 12));
        }
        release_photo();
    }
    return 0;
}

