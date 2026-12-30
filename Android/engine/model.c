#include "binding.h"
#include "quirc.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define JSMN_STRICT
#include "jsmn.h"

#define mac_pairing_any_x_int_val_cap_payload_byte (QUIRC_MAX_PAYLOAD+1)
typedef struct {
    char fld_pairing_call_own_char_arr8897_stat_raw_byte[mac_pairing_any_x_int_val_cap_payload_byte],
        id[mac_pairing_any_x_int_val_cap_payload_byte];
    int type, fld_pairing_call_x_int_val_stat_confirmedDeviceType_x, fld_pairing_call_x_int_val_flag_isValid_x,
        fld_pairing_call_x_int_val_flag_hasMultipleCode_x;
    int fld_pairing_call_x_int_val_idx_reference_elem;
} file_pairing_any_x_recDevice_val_als_device_x;
static file_pairing_any_x_recDevice_val_als_device_x int_pairing_call_own_device_arr19_stat_deviceList_x[19];
static int int_pairing_call_own_int_arr19_stat_target_x[19];
static char int_pairing_call_own_char_arr8897_stat_incoming_byte[mac_pairing_any_x_int_val_cap_payload_byte],
    int_pairing_call_own_char_arr8897_stat_temporary_byte[mac_pairing_any_x_int_val_cap_payload_byte];
static const char *int_pairing_call_bor_char_arr6PtrC_stat_deviceTypeList_x[]={"","S1","S2","S3","S4","GW"};
static int int_pairing_call_is_insideSlotRange_x_x_int_x(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return (unsigned)prm_pairing_call_x_int_val_idx_slotIndex_elem < 19;
}
char *input(void) {return int_pairing_call_own_char_arr8897_stat_incoming_byte;}
int input_size(void) {return mac_pairing_any_x_int_val_cap_payload_byte;}

static int int_pairing_call_matches_string_x_x_int_x(
    const char *prm_pairing_call_bor_char_ptrC_in_firstString_byte, const char *prm_pairing_call_bor_char_ptrC_in_secondString_byte) {
    while (*prm_pairing_call_bor_char_ptrC_in_firstString_byte &&
           toupper((unsigned char)*prm_pairing_call_bor_char_ptrC_in_firstString_byte) ==
               toupper((unsigned char)*prm_pairing_call_bor_char_ptrC_in_secondString_byte)) {
        prm_pairing_call_bor_char_ptrC_in_firstString_byte++;
        prm_pairing_call_bor_char_ptrC_in_secondString_byte++;
    }
    return *prm_pairing_call_bor_char_ptrC_in_firstString_byte==*prm_pairing_call_bor_char_ptrC_in_secondString_byte;
}
static int int_pairing_call_get_deviceType_x_x_int_x(const char *prm_pairing_call_bor_char_ptrC_in_deviceType_byte) {
    for (int loc_pairing_call_x_int_val_idx_typeIndex_elem = 0; loc_pairing_call_x_int_val_idx_typeIndex_elem < 6;
        loc_pairing_call_x_int_val_idx_typeIndex_elem++)
        if (int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_deviceType_byte,
                int_pairing_call_bor_char_arr6PtrC_stat_deviceTypeList_x[loc_pairing_call_x_int_val_idx_typeIndex_elem]))
            return loc_pairing_call_x_int_val_idx_typeIndex_elem;
    return -1;
}
static int int_pairing_call_set_deviceField_x_x_int_x(
    file_pairing_any_x_recDevice_val_als_device_x *prm_pairing_call_bor_device_ptr_io_device_x,
    const char *prm_pairing_call_bor_char_ptrC_in_key_byte,
    const char *prm_pairing_call_bor_char_ptrC_in_value_byte) {
    if (int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_key_byte, "type") ||
        int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_key_byte, "device_type")) {
        if (prm_pairing_call_bor_device_ptr_io_device_x->type || !*prm_pairing_call_bor_char_ptrC_in_value_byte) return 0;
        prm_pairing_call_bor_device_ptr_io_device_x->type =
            int_pairing_call_get_deviceType_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_value_byte);
    } else if (int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_key_byte, "id") ||
               int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_key_byte, "sn") ||
               int_pairing_call_matches_string_x_x_int_x(prm_pairing_call_bor_char_ptrC_in_key_byte, "device_id")) {
        if (*prm_pairing_call_bor_device_ptr_io_device_x->id || !*prm_pairing_call_bor_char_ptrC_in_value_byte) return 0;
        strcpy(prm_pairing_call_bor_device_ptr_io_device_x->id,prm_pairing_call_bor_char_ptrC_in_value_byte);
    }
    return 1;
}
static int int_pairing_call_matches_literal_x_x_int_x(const char *prm_pairing_call_bor_char_ptrC_in_string_byte,
    int prm_pairing_call_x_int_val_off_begin_byte,
    int prm_pairing_call_x_int_val_off_end_byte,
    int prm_pairing_call_x_int_val_in_separator_x) {
    while (prm_pairing_call_x_int_val_off_begin_byte < prm_pairing_call_x_int_val_off_end_byte &&
           isspace((unsigned char)prm_pairing_call_bor_char_ptrC_in_string_byte[prm_pairing_call_x_int_val_off_begin_byte]))
        prm_pairing_call_x_int_val_off_begin_byte++;
    if (prm_pairing_call_x_int_val_in_separator_x &&
        (prm_pairing_call_x_int_val_off_begin_byte == prm_pairing_call_x_int_val_off_end_byte ||
            prm_pairing_call_bor_char_ptrC_in_string_byte[prm_pairing_call_x_int_val_off_begin_byte++] !=
                prm_pairing_call_x_int_val_in_separator_x))
        return 0;
    while (prm_pairing_call_x_int_val_off_begin_byte < prm_pairing_call_x_int_val_off_end_byte &&
           isspace((unsigned char)prm_pairing_call_bor_char_ptrC_in_string_byte[prm_pairing_call_x_int_val_off_begin_byte]))
        prm_pairing_call_x_int_val_off_begin_byte++;
    return prm_pairing_call_x_int_val_off_begin_byte==prm_pairing_call_x_int_val_off_end_byte;
}
static int int_pairing_call_parse_javascriptObjectNotationField_x_x_int_x(
    file_pairing_any_x_recDevice_val_als_device_x *prm_pairing_call_bor_device_ptr_io_device_x,
    char *prm_pairing_call_bor_char_ptr_io_string_byte) {
    jsmn_parser loc_pairing_call_x_jsmnParser_val_stat_parser_x;
    jsmn_init(&loc_pairing_call_x_jsmnParser_val_stat_parser_x);
    int loc_pairing_call_x_int_val_cnt_tokenCount_elem = jsmn_parse(&loc_pairing_call_x_jsmnParser_val_stat_parser_x,
        prm_pairing_call_bor_char_ptr_io_string_byte,
        strlen(prm_pairing_call_bor_char_ptr_io_string_byte),
        NULL,
        0);
    if (loc_pairing_call_x_int_val_cnt_tokenCount_elem<3 || loc_pairing_call_x_int_val_cnt_tokenCount_elem%2!=1) return 0;
    jsmntok_t *loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x =
        calloc(loc_pairing_call_x_int_val_cnt_tokenCount_elem, sizeof(*loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x));
    if (!loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x) return 0;
    jsmn_init(&loc_pairing_call_x_jsmnParser_val_stat_parser_x);
    int loc_pairing_call_x_int_val_flag_isValid_x =
        jsmn_parse(&loc_pairing_call_x_jsmnParser_val_stat_parser_x,
            prm_pairing_call_bor_char_ptr_io_string_byte,
            strlen(prm_pairing_call_bor_char_ptr_io_string_byte),
            loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x,
            loc_pairing_call_x_int_val_cnt_tokenCount_elem) == loc_pairing_call_x_int_val_cnt_tokenCount_elem &&
        loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x[0].end == (int)strlen(prm_pairing_call_bor_char_ptr_io_string_byte);
    int loc_pairing_call_x_int_val_off_position_byte=1;
    for (int loc_pairing_call_x_int_val_idx_tokenIndex_elem = 1;
        loc_pairing_call_x_int_val_idx_tokenIndex_elem < loc_pairing_call_x_int_val_cnt_tokenCount_elem &&
        loc_pairing_call_x_int_val_flag_isValid_x;
        loc_pairing_call_x_int_val_idx_tokenIndex_elem += 2) {
        jsmntok_t loc_pairing_call_x_jsmntokT_val_stat_keyToken_x =
                      loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x[loc_pairing_call_x_int_val_idx_tokenIndex_elem],
                  loc_pairing_call_x_jsmntokT_val_stat_valueToken_x =
                      loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x[loc_pairing_call_x_int_val_idx_tokenIndex_elem + 1];
        int loc_pairing_call_x_int_val_flag_isQuoted_x=loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.type==JSMN_STRING;
        loc_pairing_call_x_int_val_flag_isValid_x =
            loc_pairing_call_x_jsmntokT_val_stat_keyToken_x.type == JSMN_STRING &&
            (loc_pairing_call_x_int_val_flag_isQuoted_x || loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.type == JSMN_PRIMITIVE) &&
            int_pairing_call_matches_literal_x_x_int_x(prm_pairing_call_bor_char_ptr_io_string_byte,
                loc_pairing_call_x_int_val_off_position_byte,
                loc_pairing_call_x_jsmntokT_val_stat_keyToken_x.start - 1,
                loc_pairing_call_x_int_val_idx_tokenIndex_elem == 1 ? 0 : ',') &&
            int_pairing_call_matches_literal_x_x_int_x(prm_pairing_call_bor_char_ptr_io_string_byte,
                loc_pairing_call_x_jsmntokT_val_stat_keyToken_x.end + 1,
                loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.start - loc_pairing_call_x_int_val_flag_isQuoted_x,
                ':');
        if(!loc_pairing_call_x_int_val_flag_isValid_x) break;
        loc_pairing_call_x_int_val_off_position_byte =
            loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end + loc_pairing_call_x_int_val_flag_isQuoted_x;
        if(!loc_pairing_call_x_int_val_flag_isQuoted_x){
            for (int loc_pairing_call_x_int_val_idx_characterIndex_elem = loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.start;
                loc_pairing_call_x_int_val_idx_characterIndex_elem < loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end;
                loc_pairing_call_x_int_val_idx_characterIndex_elem++)
                if (!isdigit((
                        unsigned char)prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_int_val_idx_characterIndex_elem]))
                    loc_pairing_call_x_int_val_flag_isValid_x = 0;
            if (loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end - loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.start > 1 &&
                prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.start] == '0')
                loc_pairing_call_x_int_val_flag_isValid_x = 0;
        }
        if(loc_pairing_call_x_int_val_flag_isValid_x) {
            char loc_pairing_call_x_char_val_stat_trailingText_x =
                prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end];
            prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_jsmntokT_val_stat_keyToken_x.end] =
                prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end] = 0;
            loc_pairing_call_x_int_val_flag_isValid_x =
                int_pairing_call_set_deviceField_x_x_int_x(prm_pairing_call_bor_device_ptr_io_device_x,
                    prm_pairing_call_bor_char_ptr_io_string_byte + loc_pairing_call_x_jsmntokT_val_stat_keyToken_x.start,
                    prm_pairing_call_bor_char_ptr_io_string_byte + loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.start);
            prm_pairing_call_bor_char_ptr_io_string_byte[loc_pairing_call_x_jsmntokT_val_stat_valueToken_x.end] =
                loc_pairing_call_x_char_val_stat_trailingText_x;
        }
    }
    if (loc_pairing_call_x_int_val_flag_isValid_x)
        loc_pairing_call_x_int_val_flag_isValid_x =
            int_pairing_call_matches_literal_x_x_int_x(prm_pairing_call_bor_char_ptr_io_string_byte,
                loc_pairing_call_x_int_val_off_position_byte,
                loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x[0].end - 1,
                0);
    free(loc_pairing_call_own_jsmntokT_ptr_stat_tokenList_x);
    return loc_pairing_call_x_int_val_flag_isValid_x;
}
static int int_pairing_call_decode_escapedString_x_x_int_x(char *prm_pairing_call_bor_char_ptr_io_string_byte) {
    char *loc_pairing_call_bor_char_ptr_out_output_x=prm_pairing_call_bor_char_ptr_io_string_byte;
    while (*prm_pairing_call_bor_char_ptr_io_string_byte) {
        if(*prm_pairing_call_bor_char_ptr_io_string_byte=='%'){
            if (!isxdigit((unsigned char)prm_pairing_call_bor_char_ptr_io_string_byte[1]) ||
                !isxdigit((unsigned char)prm_pairing_call_bor_char_ptr_io_string_byte[2]))
                return 0;
            char loc_pairing_call_own_char_arr3_stat_hexadecimalDigit_x[3] = {
                prm_pairing_call_bor_char_ptr_io_string_byte[1], prm_pairing_call_bor_char_ptr_io_string_byte[2], 0};
            *loc_pairing_call_bor_char_ptr_out_output_x=(char)strtol(loc_pairing_call_own_char_arr3_stat_hexadecimalDigit_x,NULL,16);
            if(!*loc_pairing_call_bor_char_ptr_out_output_x) return 0;
            prm_pairing_call_bor_char_ptr_io_string_byte+=3;
        } else {
            *loc_pairing_call_bor_char_ptr_out_output_x =
                (*prm_pairing_call_bor_char_ptr_io_string_byte == '+') ? ' ' : *prm_pairing_call_bor_char_ptr_io_string_byte;
            prm_pairing_call_bor_char_ptr_io_string_byte++;
        }
        loc_pairing_call_bor_char_ptr_out_output_x++;
    }
    *loc_pairing_call_bor_char_ptr_out_output_x=0;
    return 1;
}
static int int_pairing_call_parse_resourceLocatorField_x_x_int_x(
    file_pairing_any_x_recDevice_val_als_device_x *prm_pairing_call_bor_device_ptr_io_device_x,
    char *prm_pairing_call_bor_char_ptr_io_string_byte) {
    char *loc_pairing_call_bor_char_ptr_stat_tail_x=strchr(prm_pairing_call_bor_char_ptr_io_string_byte,'?');
    if (!loc_pairing_call_bor_char_ptr_stat_tail_x) return 0;
    loc_pairing_call_bor_char_ptr_stat_tail_x++;
    loc_pairing_call_bor_char_ptr_stat_tail_x[strcspn(loc_pairing_call_bor_char_ptr_stat_tail_x,"#")]=0;
    for (char *loc_pairing_call_bor_char_ptr_stat_pair_x = strtok(loc_pairing_call_bor_char_ptr_stat_tail_x, "&");
        loc_pairing_call_bor_char_ptr_stat_pair_x;
        loc_pairing_call_bor_char_ptr_stat_pair_x = strtok(NULL, "&")) {
        char *loc_pairing_call_bor_char_ptr_stat_equalsSign_x=strchr(loc_pairing_call_bor_char_ptr_stat_pair_x,'=');
        if (loc_pairing_call_bor_char_ptr_stat_equalsSign_x) {
            *loc_pairing_call_bor_char_ptr_stat_equalsSign_x++=0;
            if (!int_pairing_call_decode_escapedString_x_x_int_x(loc_pairing_call_bor_char_ptr_stat_pair_x) ||
                !int_pairing_call_decode_escapedString_x_x_int_x(loc_pairing_call_bor_char_ptr_stat_equalsSign_x) ||
                !int_pairing_call_set_deviceField_x_x_int_x(prm_pairing_call_bor_device_ptr_io_device_x,
                    loc_pairing_call_bor_char_ptr_stat_pair_x,
                    loc_pairing_call_bor_char_ptr_stat_equalsSign_x))
                return 0;
        }
    }
    return 1;
}
static int int_pairing_call_parse_device_x_x_int_x(
    file_pairing_any_x_recDevice_val_als_device_x *prm_pairing_call_bor_device_ptr_io_device_x,
    int prm_pairing_call_x_int_val_in_parsedDeviceType_x) {
    char *loc_pairing_call_bor_char_ptr_stat_string_byte = strcpy(int_pairing_call_own_char_arr8897_stat_temporary_byte,
        prm_pairing_call_bor_device_ptr_io_device_x->fld_pairing_call_own_char_arr8897_stat_raw_byte);
    if (prm_pairing_call_x_int_val_in_parsedDeviceType_x>=0) {
        if (prm_pairing_call_x_int_val_in_parsedDeviceType_x>5) return 0;
        prm_pairing_call_bor_device_ptr_io_device_x->type=prm_pairing_call_x_int_val_in_parsedDeviceType_x;
        strcpy(prm_pairing_call_bor_device_ptr_io_device_x->id,loc_pairing_call_bor_char_ptr_stat_string_byte);
    } else if (*loc_pairing_call_bor_char_ptr_stat_string_byte=='{') {
        if (!int_pairing_call_parse_javascriptObjectNotationField_x_x_int_x(
                prm_pairing_call_bor_device_ptr_io_device_x, loc_pairing_call_bor_char_ptr_stat_string_byte))
            return 0;
    } else if (!strncmp(loc_pairing_call_bor_char_ptr_stat_string_byte, "https://", 8) ||
               !strncmp(loc_pairing_call_bor_char_ptr_stat_string_byte, "http://", 7)) {
        if (!int_pairing_call_parse_resourceLocatorField_x_x_int_x(
                prm_pairing_call_bor_device_ptr_io_device_x, loc_pairing_call_bor_char_ptr_stat_string_byte))
            return 0;
    } else if (strchr(loc_pairing_call_bor_char_ptr_stat_string_byte, '|')) {
        char *loc_pairing_call_bor_char_ptr_stat_typeField_byte=strchr(loc_pairing_call_bor_char_ptr_stat_string_byte,'|');
        *loc_pairing_call_bor_char_ptr_stat_typeField_byte++=0;
        if (!*loc_pairing_call_bor_char_ptr_stat_string_byte ||
            int_pairing_call_matches_string_x_x_int_x(loc_pairing_call_bor_char_ptr_stat_string_byte, "MOLD"))
            return 0;
        char *loc_pairing_call_bor_char_ptr_stat_identifierField_byte=strchr(loc_pairing_call_bor_char_ptr_stat_typeField_byte,'|');
        if (!loc_pairing_call_bor_char_ptr_stat_identifierField_byte) return 0;
        *loc_pairing_call_bor_char_ptr_stat_identifierField_byte++=0;
        char *loc_pairing_call_bor_char_ptr_stat_end_x=strchr(loc_pairing_call_bor_char_ptr_stat_identifierField_byte,'|');
        if (loc_pairing_call_bor_char_ptr_stat_end_x) {
            *loc_pairing_call_bor_char_ptr_stat_end_x++=0;
            if (!*loc_pairing_call_bor_char_ptr_stat_end_x || strchr(loc_pairing_call_bor_char_ptr_stat_end_x,'|')) return 0;
        }
        prm_pairing_call_bor_device_ptr_io_device_x->type =
            int_pairing_call_get_deviceType_x_x_int_x(loc_pairing_call_bor_char_ptr_stat_typeField_byte);
        if (prm_pairing_call_bor_device_ptr_io_device_x->type<=0) return 0;
        strcpy(prm_pairing_call_bor_device_ptr_io_device_x->id,loc_pairing_call_bor_char_ptr_stat_identifierField_byte);
    } else {
        if (strlen(loc_pairing_call_bor_char_ptr_stat_string_byte) < 8 ||
            strspn(loc_pairing_call_bor_char_ptr_stat_string_byte, "0123456789abcdefABCDEF") !=
                strlen(loc_pairing_call_bor_char_ptr_stat_string_byte))
            return 0;
        strcpy(prm_pairing_call_bor_device_ptr_io_device_x->id,loc_pairing_call_bor_char_ptr_stat_string_byte);
    }
    if (!*prm_pairing_call_bor_device_ptr_io_device_x->id || prm_pairing_call_bor_device_ptr_io_device_x->type<0) return 0;
    for (const unsigned char *loc_pairing_call_bor_uChr_ptrC_stat_character_byte =
             (unsigned char *)prm_pairing_call_bor_device_ptr_io_device_x->id;
        *loc_pairing_call_bor_uChr_ptrC_stat_character_byte;
        loc_pairing_call_bor_uChr_ptrC_stat_character_byte++)
        if (iscntrl(*loc_pairing_call_bor_uChr_ptrC_stat_character_byte) ||
            isspace(*loc_pairing_call_bor_uChr_ptrC_stat_character_byte) ||
            *loc_pairing_call_bor_uChr_ptrC_stat_character_byte == '|' || *loc_pairing_call_bor_uChr_ptrC_stat_character_byte == '\\')
            return 0;
    return 1;
}
// Both strings are NUL terminated. Reset the visible state without writing
// two maximum-size QR buffers for each enabled or unused slot.
static void int_pairing_call_clear_device_x_x_void_x(file_pairing_any_x_recDevice_val_als_device_x *prm_pairing_call_bor_device_ptr_out_device_x) {
    prm_pairing_call_bor_device_ptr_out_device_x->fld_pairing_call_own_char_arr8897_stat_raw_byte[0]=0;
    prm_pairing_call_bor_device_ptr_out_device_x->id[0]=0;
    prm_pairing_call_bor_device_ptr_out_device_x->type=0;
    prm_pairing_call_bor_device_ptr_out_device_x->fld_pairing_call_x_int_val_stat_confirmedDeviceType_x=0;
    prm_pairing_call_bor_device_ptr_out_device_x->fld_pairing_call_x_int_val_flag_isValid_x=0;
    prm_pairing_call_bor_device_ptr_out_device_x->fld_pairing_call_x_int_val_flag_hasMultipleCode_x=0;
    prm_pairing_call_bor_device_ptr_out_device_x->fld_pairing_call_x_int_val_idx_reference_elem=0;
}
void begin_pair(void) {
    for (int loc_pairing_call_x_int_val_idx_slotIndex_elem = 0; loc_pairing_call_x_int_val_idx_slotIndex_elem < 19;
        loc_pairing_call_x_int_val_idx_slotIndex_elem++) {
        int_pairing_call_clear_device_x_x_void_x(
            int_pairing_call_own_device_arr19_stat_deviceList_x + loc_pairing_call_x_int_val_idx_slotIndex_elem);
        int_pairing_call_own_int_arr19_stat_target_x[loc_pairing_call_x_int_val_idx_slotIndex_elem] =
            ext_binding_call_get_targetType_x_x_int_x(loc_pairing_call_x_int_val_idx_slotIndex_elem, 0);
    }
}
int set_target(int prm_pairing_call_x_int_val_idx_slotIndex_elem,int prm_pairing_call_x_int_val_in_deviceType_x) {
    if (prm_pairing_call_x_int_val_idx_slotIndex_elem < 1 || prm_pairing_call_x_int_val_idx_slotIndex_elem > 18 ||
        prm_pairing_call_x_int_val_in_deviceType_x < 0 || prm_pairing_call_x_int_val_in_deviceType_x > 4)
        return 0;
    int_pairing_call_own_int_arr19_stat_target_x[prm_pairing_call_x_int_val_idx_slotIndex_elem] =
        ext_binding_call_get_targetType_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem, prm_pairing_call_x_int_val_in_deviceType_x);
    return 1;
}
int expected(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)
               ? int_pairing_call_own_int_arr19_stat_target_x[prm_pairing_call_x_int_val_idx_slotIndex_elem]
               : -1;
}
void assign(int prm_pairing_call_x_int_val_idx_slotIndex_elem,
    int prm_pairing_call_x_int_val_in_explicitDeviceType_x,
    int prm_pairing_call_x_int_val_in_parsedDeviceType_x) {
    if (!int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)) return;
    file_pairing_any_x_recDevice_val_als_device_x *loc_pairing_call_bor_device_ptr_stat_device_x =
        int_pairing_call_own_device_arr19_stat_deviceList_x + prm_pairing_call_x_int_val_idx_slotIndex_elem;
    int_pairing_call_clear_device_x_x_void_x(loc_pairing_call_bor_device_ptr_stat_device_x);
    strcpy(loc_pairing_call_bor_device_ptr_stat_device_x->fld_pairing_call_own_char_arr8897_stat_raw_byte,
        int_pairing_call_own_char_arr8897_stat_incoming_byte);
    loc_pairing_call_bor_device_ptr_stat_device_x->fld_pairing_call_x_int_val_flag_isValid_x = int_pairing_call_parse_device_x_x_int_x(
        loc_pairing_call_bor_device_ptr_stat_device_x, prm_pairing_call_x_int_val_in_parsedDeviceType_x);
    if (!loc_pairing_call_bor_device_ptr_stat_device_x->fld_pairing_call_x_int_val_flag_isValid_x) {
        loc_pairing_call_bor_device_ptr_stat_device_x->id[0] = 0;
        loc_pairing_call_bor_device_ptr_stat_device_x->type = 0;
    } else if (!loc_pairing_call_bor_device_ptr_stat_device_x->type && prm_pairing_call_x_int_val_in_explicitDeviceType_x > 0 &&
               prm_pairing_call_x_int_val_in_explicitDeviceType_x <= 5)
        loc_pairing_call_bor_device_ptr_stat_device_x->fld_pairing_call_x_int_val_stat_confirmedDeviceType_x =
            prm_pairing_call_x_int_val_in_explicitDeviceType_x;
}
void swap_slots(int prm_pairing_call_x_int_val_idx_firstSlot_elem,int prm_pairing_call_x_int_val_idx_secondSlot_elem) {
    if (int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_firstSlot_elem) &&
        int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_secondSlot_elem)) {
        file_pairing_any_x_recDevice_val_als_device_x loc_pairing_call_x_device_val_stat_temporaryDevice_x =
            int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_firstSlot_elem];
        int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_firstSlot_elem] =
            int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_secondSlot_elem];
        int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_secondSlot_elem] =
            loc_pairing_call_x_device_val_stat_temporaryDevice_x;
    }
}
const char *identity(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)
               ? int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_slotIndex_elem].id
               : "";
}
const char *original(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)
               ? int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_slotIndex_elem]
                     .fld_pairing_call_own_char_arr8897_stat_raw_byte
               : "";
}
int actual(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    if (!int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)) return 0;
    file_pairing_any_x_recDevice_val_als_device_x *loc_pairing_call_bor_device_ptr_stat_device_x =
        int_pairing_call_own_device_arr19_stat_deviceList_x + prm_pairing_call_x_int_val_idx_slotIndex_elem;
    return loc_pairing_call_bor_device_ptr_stat_device_x->type
               ? loc_pairing_call_bor_device_ptr_stat_device_x->type
               : loc_pairing_call_bor_device_ptr_stat_device_x->fld_pairing_call_x_int_val_stat_confirmedDeviceType_x;
}
void mark_multiple(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    if (int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_slotIndex_elem))
        int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_slotIndex_elem]
            .fld_pairing_call_x_int_val_flag_hasMultipleCode_x = 1;
}
/* The worker can classify a candidate without writing a pairing slot. */
int external_pairing_callerThread_x_int_function_result_isDevice_x(int prm_pairing_call_x_int_val_in_parsedDeviceType_x) {
    file_pairing_any_x_recDevice_val_als_device_x loc_pairing_call_x_device_val_stat_candidate_x;
    int_pairing_call_clear_device_x_x_void_x(&loc_pairing_call_x_device_val_stat_candidate_x);
    strcpy(loc_pairing_call_x_device_val_stat_candidate_x.fld_pairing_call_own_char_arr8897_stat_raw_byte,
        int_pairing_call_own_char_arr8897_stat_incoming_byte);
    return int_pairing_call_parse_device_x_x_int_x(&loc_pairing_call_x_device_val_stat_candidate_x,prm_pairing_call_x_int_val_in_parsedDeviceType_x) && loc_pairing_call_x_device_val_stat_candidate_x.type>0;
}

/* Acquisition retains the actual model, even when it differs from the plan.
   Duplicate checks run on the reconstructed draft, never on a partial scan. */
int external_pairing_callerThread_x_int_function_result_scanStatus_x(int prm_pairing_call_x_int_val_idx_position_elem) {
    if (!int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_position_elem))
        return file_binding_any_x_int_val_cnst_off_x;
    if (int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem]
            .fld_pairing_call_x_int_val_flag_hasMultipleCode_x)
        return file_binding_any_x_int_val_cnst_multiple_x;
    return ext_binding_call_get_pairingDecision_x_x_int_x(prm_pairing_call_x_int_val_idx_position_elem,
        int_pairing_call_own_int_arr19_stat_target_x[prm_pairing_call_x_int_val_idx_position_elem],
        *int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem]
            .fld_pairing_call_own_char_arr8897_stat_raw_byte,
        int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem]
            .fld_pairing_call_x_int_val_flag_isValid_x,
        actual(prm_pairing_call_x_int_val_idx_position_elem));
}

static int int_pairing_call_is_sensor_x_x_int_x(int prm_pairing_call_x_int_val_idx_position_elem) {
    return prm_pairing_call_x_int_val_idx_position_elem > 0 &&
           int_pairing_call_is_insideSlotRange_x_x_int_x(prm_pairing_call_x_int_val_idx_position_elem) &&
           int_pairing_call_own_int_arr19_stat_target_x[prm_pairing_call_x_int_val_idx_position_elem] > 0 &&
           !int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem]
                .fld_pairing_call_x_int_val_flag_hasMultipleCode_x &&
           actual(prm_pairing_call_x_int_val_idx_position_elem) > 0 && actual(prm_pairing_call_x_int_val_idx_position_elem) <= 4;
}

/* begin_pair and assign clear old references. The host supplies only active
   sensor identities of other cabinets after loading all current positions. */
void external_pairing_callerThread_x_void_function_result_prior_x(int prm_pairing_call_x_int_val_idx_reference_elem) {
    if (prm_pairing_call_x_int_val_idx_reference_elem<=0 || !*int_pairing_call_own_char_arr8897_stat_incoming_byte) return;
    for (int loc_pairing_call_x_int_val_idx_position_elem=1;loc_pairing_call_x_int_val_idx_position_elem<19;loc_pairing_call_x_int_val_idx_position_elem++)
        if (int_pairing_call_is_sensor_x_x_int_x(loc_pairing_call_x_int_val_idx_position_elem) &&
            int_pairing_call_matches_string_x_x_int_x(int_pairing_call_own_char_arr8897_stat_incoming_byte,
                int_pairing_call_own_device_arr19_stat_deviceList_x[loc_pairing_call_x_int_val_idx_position_elem].id))
            int_pairing_call_own_device_arr19_stat_deviceList_x[loc_pairing_call_x_int_val_idx_position_elem].fld_pairing_call_x_int_val_idx_reference_elem=prm_pairing_call_x_int_val_idx_reference_elem;
}

int external_pairing_callerThread_x_int_function_result_conflict_x(int prm_pairing_call_x_int_val_idx_position_elem) {
    if (!int_pairing_call_is_sensor_x_x_int_x(prm_pairing_call_x_int_val_idx_position_elem)) return 0;
    for (int loc_pairing_call_x_int_val_idx_position_elem=1;loc_pairing_call_x_int_val_idx_position_elem<19;loc_pairing_call_x_int_val_idx_position_elem++)
        if (loc_pairing_call_x_int_val_idx_position_elem != prm_pairing_call_x_int_val_idx_position_elem &&
            int_pairing_call_is_sensor_x_x_int_x(loc_pairing_call_x_int_val_idx_position_elem) &&
            int_pairing_call_matches_string_x_x_int_x(
                int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem].id,
                int_pairing_call_own_device_arr19_stat_deviceList_x[loc_pairing_call_x_int_val_idx_position_elem].id))
            return loc_pairing_call_x_int_val_idx_position_elem;
    return -int_pairing_call_own_device_arr19_stat_deviceList_x[prm_pairing_call_x_int_val_idx_position_elem]
                .fld_pairing_call_x_int_val_idx_reference_elem;
}

int status(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return external_pairing_callerThread_x_int_function_result_conflict_x(prm_pairing_call_x_int_val_idx_slotIndex_elem)
               ? file_binding_any_x_int_val_cnst_duplicate_x
               : external_pairing_callerThread_x_int_function_result_scanStatus_x(prm_pairing_call_x_int_val_idx_slotIndex_elem);
}
int complete(void) {
    int loc_pairing_call_x_int_val_cnt_deviceCount_elem=0;
    for (int loc_pairing_call_x_int_val_idx_slotIndex_elem = 0; loc_pairing_call_x_int_val_idx_slotIndex_elem < 19;
        loc_pairing_call_x_int_val_idx_slotIndex_elem++) {
        int loc_pairing_call_x_int_val_stat_decision_x=status(loc_pairing_call_x_int_val_idx_slotIndex_elem);
        if (loc_pairing_call_x_int_val_stat_decision_x>file_binding_any_x_int_val_cnst_optional_x) return 0;
        if (loc_pairing_call_x_int_val_idx_slotIndex_elem &&
            loc_pairing_call_x_int_val_stat_decision_x == file_binding_any_x_int_val_cnst_accept_x)
            loc_pairing_call_x_int_val_cnt_deviceCount_elem++;
    }
    return loc_pairing_call_x_int_val_cnt_deviceCount_elem;
}
int warn_value(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return expected(prm_pairing_call_x_int_val_idx_slotIndex_elem) == 2 ? 65 : 70;
}
int alarm_value(int prm_pairing_call_x_int_val_idx_slotIndex_elem) {
    return warn_value(prm_pairing_call_x_int_val_idx_slotIndex_elem) + 15;
}
