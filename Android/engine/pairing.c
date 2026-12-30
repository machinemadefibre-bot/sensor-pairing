#include "binding.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

extern int expected(int);
extern int status(int);
extern int complete(void);
extern int set_target(int, int);
extern void assign(int, int, int);
extern void mark_multiple(int);

// UTF-8 scratch belongs to this instance. The host writes exactly the requested
// byte count before parsing. A new reservation invalidates the previous view.
// Failure leaves the old allocation intact. No decoded slice escapes the call.
static unsigned char *int_pairing_call_own_uChr_ptr_stat_payload_byte;
static uint32_t int_pairing_call_x_u32_val_cap_payload_byte;

unsigned char *external_pairing_callerThread_borrowed_unsignedChar_functionPtr_result_reservePayload_byte(
    uint32_t prm_pairing_call_x_u32_val_in_length_byte) {
    if (prm_pairing_call_x_u32_val_in_length_byte >
        int_pairing_call_x_u32_val_cap_payload_byte) {
        unsigned char *loc_pairing_call_own_uChr_ptr_stat_replacement_byte =
            realloc(int_pairing_call_own_uChr_ptr_stat_payload_byte,
                    prm_pairing_call_x_u32_val_in_length_byte);
        if (!loc_pairing_call_own_uChr_ptr_stat_replacement_byte)
            return NULL;
        int_pairing_call_own_uChr_ptr_stat_payload_byte =
            loc_pairing_call_own_uChr_ptr_stat_replacement_byte;
        int_pairing_call_x_u32_val_cap_payload_byte =
            prm_pairing_call_x_u32_val_in_length_byte;
    }
    return int_pairing_call_own_uChr_ptr_stat_payload_byte;
}

// 0 is bare text, -1 is an invalid reserved prefix. A single scan accepts
// either version followed by a corner in {TL, TR, BR, BL}.
int external_pairing_callerThread_x_int_function_result_markerVersion_x(
    uint32_t prm_pairing_call_x_u32_val_in_length_byte) {
    if (prm_pairing_call_x_u32_val_in_length_byte >
            int_pairing_call_x_u32_val_cap_payload_byte ||
        prm_pairing_call_x_u32_val_in_length_byte < 3 ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte[0] != 'V')
        return 0;
    uint32_t loc_pairing_call_x_u32_val_idx_cursor_byte = 1;
    while (loc_pairing_call_x_u32_val_idx_cursor_byte <
               prm_pairing_call_x_u32_val_in_length_byte &&
           int_pairing_call_own_uChr_ptr_stat_payload_byte
                   [loc_pairing_call_x_u32_val_idx_cursor_byte] >= '0' &&
           int_pairing_call_own_uChr_ptr_stat_payload_byte
                   [loc_pairing_call_x_u32_val_idx_cursor_byte] <= '9')
        ++loc_pairing_call_x_u32_val_idx_cursor_byte;
    if (loc_pairing_call_x_u32_val_idx_cursor_byte == 1 ||
        loc_pairing_call_x_u32_val_idx_cursor_byte ==
            prm_pairing_call_x_u32_val_in_length_byte ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte
                [loc_pairing_call_x_u32_val_idx_cursor_byte] != ':')
        return 0;
    if (loc_pairing_call_x_u32_val_idx_cursor_byte != 2 ||
        prm_pairing_call_x_u32_val_in_length_byte < 6 ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte[5] != ':' ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte[1] != '3' ||
        (int_pairing_call_own_uChr_ptr_stat_payload_byte[3] != 'T' &&
         int_pairing_call_own_uChr_ptr_stat_payload_byte[3] != 'B') ||
        (int_pairing_call_own_uChr_ptr_stat_payload_byte[4] != 'L' &&
         int_pairing_call_own_uChr_ptr_stat_payload_byte[4] != 'R'))
        return -1;
    return int_pairing_call_own_uChr_ptr_stat_payload_byte[1] - '0';
}

// V3 length is in bytes. Both the type and optional extension may contain colons.
// Return the first extension byte, or zero on invalid input. The host supplies
// UTF-8 from its encoder, so a non-continuation byte starts a character.
uint32_t external_pairing_callerThread_x_uint32T_function_result_extensionOffset_byte(
    uint32_t prm_pairing_call_x_u32_val_in_length_byte) {
    if (prm_pairing_call_x_u32_val_in_length_byte >
            int_pairing_call_x_u32_val_cap_payload_byte ||
        !prm_pairing_call_x_u32_val_in_length_byte ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte[0] == '0')
        return 0;
    uint32_t loc_pairing_call_x_u32_val_idx_cursor_byte = 0;
    uint32_t loc_pairing_call_x_u32_val_len_payload_byte = 0;
    while (loc_pairing_call_x_u32_val_idx_cursor_byte <
               prm_pairing_call_x_u32_val_in_length_byte &&
           int_pairing_call_own_uChr_ptr_stat_payload_byte
                   [loc_pairing_call_x_u32_val_idx_cursor_byte] >= '0' &&
           int_pairing_call_own_uChr_ptr_stat_payload_byte
                   [loc_pairing_call_x_u32_val_idx_cursor_byte] <= '9') {
        uint32_t loc_pairing_call_x_u32_val_stat_digit_x =
            int_pairing_call_own_uChr_ptr_stat_payload_byte
                [loc_pairing_call_x_u32_val_idx_cursor_byte] -
            '0';
        if (loc_pairing_call_x_u32_val_len_payload_byte >
            (UINT32_MAX - loc_pairing_call_x_u32_val_stat_digit_x) / 10)
            return 0;
        loc_pairing_call_x_u32_val_len_payload_byte =
            10 * loc_pairing_call_x_u32_val_len_payload_byte +
            loc_pairing_call_x_u32_val_stat_digit_x;
        ++loc_pairing_call_x_u32_val_idx_cursor_byte;
    }
    if (!loc_pairing_call_x_u32_val_len_payload_byte ||
        loc_pairing_call_x_u32_val_idx_cursor_byte ==
            prm_pairing_call_x_u32_val_in_length_byte ||
        int_pairing_call_own_uChr_ptr_stat_payload_byte
                [loc_pairing_call_x_u32_val_idx_cursor_byte++] != ':' ||
        loc_pairing_call_x_u32_val_len_payload_byte >
            prm_pairing_call_x_u32_val_in_length_byte -
                loc_pairing_call_x_u32_val_idx_cursor_byte)
        return 0;
    if (loc_pairing_call_x_u32_val_len_payload_byte ==
        prm_pairing_call_x_u32_val_in_length_byte - loc_pairing_call_x_u32_val_idx_cursor_byte)
        return prm_pairing_call_x_u32_val_in_length_byte;
    return (int_pairing_call_own_uChr_ptr_stat_payload_byte
                [loc_pairing_call_x_u32_val_idx_cursor_byte +
                 loc_pairing_call_x_u32_val_len_payload_byte] &
            192) == 128
               ? 0
               : loc_pairing_call_x_u32_val_idx_cursor_byte +
                     loc_pairing_call_x_u32_val_len_payload_byte;
}

int external_pairing_callerThread_x_int_function_result_matchCabinet_x(
    int prm_pairing_call_x_int_val_flag_matchesNumber_x,
    int prm_pairing_call_x_int_val_flag_hasProject_x,
    int prm_pairing_call_x_int_val_flag_matchesProject_x,
    int prm_pairing_call_x_int_val_flag_hasRoom_x,
    int prm_pairing_call_x_int_val_flag_matchesRoom_x) {
    return prm_pairing_call_x_int_val_flag_matchesNumber_x &&
           (!prm_pairing_call_x_int_val_flag_hasProject_x ||
            prm_pairing_call_x_int_val_flag_matchesProject_x) &&
           (!prm_pairing_call_x_int_val_flag_hasRoom_x ||
            prm_pairing_call_x_int_val_flag_matchesRoom_x);
}

// -1 mismatch, 0 search directory, 1 keep active selection.
int external_pairing_callerThread_x_int_function_result_currentCabinet_x(
    int prm_pairing_call_x_int_val_flag_isSelected_x,
    int prm_pairing_call_x_int_val_flag_isSingleScan_x,
    int prm_pairing_call_x_int_val_cnt_photo_elem,
    int prm_pairing_call_x_int_val_flag_matchesCabinet_x) {
    if (!prm_pairing_call_x_int_val_flag_isSelected_x)
        return 0;
    if (prm_pairing_call_x_int_val_flag_matchesCabinet_x)
        return 1;
    return prm_pairing_call_x_int_val_flag_isSingleScan_x &&
                   !prm_pairing_call_x_int_val_cnt_photo_elem
               ? 0
               : -1;
}

// Directory duplicates in the same room resolve to the last row. A bare
// single scan may register an unknown number in the active room.
int external_pairing_callerThread_x_int_function_result_resolveCabinet_x(
    int prm_pairing_call_x_int_val_flag_isSingleScan_x,
    int prm_pairing_call_x_int_val_flag_isTagged_x,
    int prm_pairing_call_x_int_val_flag_isFound_x,
    int prm_pairing_call_x_int_val_flag_isAmbiguous_x) {
    if (prm_pairing_call_x_int_val_flag_isAmbiguous_x)
        return -2;
    if (prm_pairing_call_x_int_val_flag_isFound_x)
        return 1;
    return prm_pairing_call_x_int_val_flag_isSingleScan_x &&
                   !prm_pairing_call_x_int_val_flag_isTagged_x
               ? 0
               : -1;
}

int external_pairing_callerThread_x_int_function_result_doorConflict_x(
    int prm_pairing_call_x_int_val_cnt_photo_elem,
    int prm_pairing_call_x_int_val_flag_isTagged_x,
    int prm_pairing_call_x_int_val_flag_hasSamePayload_x,
    int prm_pairing_call_x_int_val_flag_hasSameVersion_x) {
    return (prm_pairing_call_x_int_val_cnt_photo_elem ||
            prm_pairing_call_x_int_val_flag_isTagged_x) &&
           !(prm_pairing_call_x_int_val_flag_hasSamePayload_x &&
             prm_pairing_call_x_int_val_flag_hasSameVersion_x);
}

// 0 retain, 1 open record, 2 resume draft, 3 create, 4 inherit settings.
int external_pairing_callerThread_x_int_function_result_switchCabinet_x(
    int prm_pairing_call_x_int_val_flag_isPaired_x,
    int prm_pairing_call_x_int_val_flag_isSameCabinet_x,
    int prm_pairing_call_x_int_val_flag_isPaused_x,
    int prm_pairing_call_x_int_val_flag_isSelected_x,
    int prm_pairing_call_x_int_val_flag_isSameRoom_x,
    int prm_pairing_call_x_int_val_flag_hasNumber_x,
    int prm_pairing_call_x_int_val_flag_hasInput_x) {
    if (prm_pairing_call_x_int_val_flag_isPaired_x)
        return 1;
    if (prm_pairing_call_x_int_val_flag_isSameCabinet_x)
        return 0;
    if (prm_pairing_call_x_int_val_flag_isPaused_x)
        return 2;
    return !prm_pairing_call_x_int_val_flag_isSelected_x &&
                   (prm_pairing_call_x_int_val_flag_isSameRoom_x ||
                    prm_pairing_call_x_int_val_flag_hasNumber_x) &&
                   !prm_pairing_call_x_int_val_flag_hasInput_x
               ? 4
               : 3;
}

static int int_pairing_call_is_safeInteger_x_x_int_x(
    double prm_pairing_call_x_dbl_val_in_value_x) {
    return fabs(prm_pairing_call_x_dbl_val_in_value_x) <= 9007199254740991.0 &&
           trunc(prm_pairing_call_x_dbl_val_in_value_x) ==
               prm_pairing_call_x_dbl_val_in_value_x;
}

int external_pairing_callerThread_x_int_function_result_validBoard_x(
    double prm_pairing_call_x_dbl_val_in_width_mm,
    double prm_pairing_call_x_dbl_val_in_height_mm,
    double prm_pairing_call_x_dbl_val_cnt_row_row,
    double prm_pairing_call_x_dbl_val_cnt_column_col) {
    return isfinite(prm_pairing_call_x_dbl_val_in_width_mm) &&
           isfinite(prm_pairing_call_x_dbl_val_in_height_mm) &&
           prm_pairing_call_x_dbl_val_in_width_mm > 0 &&
           prm_pairing_call_x_dbl_val_in_height_mm > 0 &&
           int_pairing_call_is_safeInteger_x_x_int_x(
               prm_pairing_call_x_dbl_val_cnt_row_row) &&
           prm_pairing_call_x_dbl_val_cnt_row_row > 0 &&
           int_pairing_call_is_safeInteger_x_x_int_x(
               prm_pairing_call_x_dbl_val_cnt_column_col) &&
           prm_pairing_call_x_dbl_val_cnt_column_col > 0;
}

int external_pairing_callerThread_x_int_function_result_validCorner_x(
    double prm_pairing_call_x_dbl_val_in_width_mm,
    double prm_pairing_call_x_dbl_val_in_height_mm,
    double prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_nextHorizontalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_nextVerticalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_lastHorizontalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_lastVerticalCoordinate_mm,
    int prm_pairing_call_x_int_val_flag_hasCorrectTag_x) {
    return prm_pairing_call_x_int_val_flag_hasCorrectTag_x &&
           prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm >= 0 &&
           prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm >= 0 &&
           prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm <=
               prm_pairing_call_x_dbl_val_in_width_mm &&
           prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm <=
               prm_pairing_call_x_dbl_val_in_height_mm &&
           (prm_pairing_call_x_dbl_val_in_nextHorizontalCoordinate_mm -
            prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm) *
                   (prm_pairing_call_x_dbl_val_in_lastVerticalCoordinate_mm -
                    prm_pairing_call_x_dbl_val_in_nextVerticalCoordinate_mm) >
               (prm_pairing_call_x_dbl_val_in_nextVerticalCoordinate_mm -
                prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm) *
                   (prm_pairing_call_x_dbl_val_in_lastHorizontalCoordinate_mm -
                    prm_pairing_call_x_dbl_val_in_nextHorizontalCoordinate_mm);
}

int external_pairing_callerThread_x_int_function_result_validRegion_x(
    double prm_pairing_call_x_dbl_val_in_width_mm,
    double prm_pairing_call_x_dbl_val_in_height_mm,
    double prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm,
    double prm_pairing_call_x_dbl_val_in_horizontalSpan_mm,
    double prm_pairing_call_x_dbl_val_in_verticalSpan_mm) {
    return prm_pairing_call_x_dbl_val_in_horizontalSpan_mm > 0 &&
           prm_pairing_call_x_dbl_val_in_verticalSpan_mm > 0 &&
           prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm -
                   prm_pairing_call_x_dbl_val_in_horizontalSpan_mm / 2 >=
               0 &&
           prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm -
                   prm_pairing_call_x_dbl_val_in_verticalSpan_mm / 2 >=
               0 &&
           prm_pairing_call_x_dbl_val_in_horizontalCoordinate_mm +
                   prm_pairing_call_x_dbl_val_in_horizontalSpan_mm / 2 <=
               prm_pairing_call_x_dbl_val_in_width_mm &&
           prm_pairing_call_x_dbl_val_in_verticalCoordinate_mm +
                   prm_pairing_call_x_dbl_val_in_verticalSpan_mm / 2 <=
               prm_pairing_call_x_dbl_val_in_height_mm;
}

int external_pairing_callerThread_x_int_function_result_validPlan_x(
    int prm_pairing_call_x_int_val_flag_hasMold_x,
    double prm_pairing_call_x_dbl_val_cnt_point_elem,
    double prm_pairing_call_x_dbl_val_cnt_mappedPoint_elem) {
    return prm_pairing_call_x_int_val_flag_hasMold_x &&
           prm_pairing_call_x_dbl_val_cnt_point_elem ==
               prm_pairing_call_x_dbl_val_cnt_mappedPoint_elem &&
           prm_pairing_call_x_dbl_val_cnt_point_elem > 0 &&
           prm_pairing_call_x_dbl_val_cnt_point_elem <= 18;
}

int external_pairing_callerThread_x_int_function_result_validPoint_x(
    int prm_pairing_call_x_int_val_flag_hasArea_x,
    int prm_pairing_call_x_int_val_flag_hasPhase_x,
    int prm_pairing_call_x_int_val_flag_hasLabel_x,
    int prm_pairing_call_x_int_val_in_deviceType_x,
    double prm_pairing_call_x_dbl_val_off_address_x) {
    return prm_pairing_call_x_int_val_flag_hasArea_x &&
           prm_pairing_call_x_int_val_flag_hasPhase_x &&
           prm_pairing_call_x_int_val_flag_hasLabel_x &&
           prm_pairing_call_x_int_val_in_deviceType_x >= 1 &&
           prm_pairing_call_x_int_val_in_deviceType_x <= 4 &&
           int_pairing_call_is_safeInteger_x_x_int_x(
               prm_pairing_call_x_dbl_val_off_address_x);
}

int external_pairing_callerThread_x_int_function_result_validRule_x(
    int prm_pairing_call_x_int_val_flag_isNativeParser_x,
    double prm_pairing_call_x_dbl_val_in_priority_x,
    double prm_pairing_call_x_dbl_val_idx_identityCaptureGroup_elem,
    double prm_pairing_call_x_dbl_val_idx_typeCaptureGroup_elem,
    int prm_pairing_call_x_int_val_flag_hasType_x) {
    return int_pairing_call_is_safeInteger_x_x_int_x(
               prm_pairing_call_x_dbl_val_in_priority_x) &&
           (!prm_pairing_call_x_int_val_flag_hasType_x ||
            (int_pairing_call_is_safeInteger_x_x_int_x(
                 prm_pairing_call_x_dbl_val_idx_typeCaptureGroup_elem) &&
             prm_pairing_call_x_dbl_val_idx_typeCaptureGroup_elem >= 0)) &&
           (prm_pairing_call_x_int_val_flag_isNativeParser_x ||
            (int_pairing_call_is_safeInteger_x_x_int_x(
                 prm_pairing_call_x_dbl_val_idx_identityCaptureGroup_elem) &&
             prm_pairing_call_x_dbl_val_idx_identityCaptureGroup_elem >= 0));
}

// -1 asks model.c for native parsing. 6 is its invalid-type sentinel.
int external_pairing_callerThread_x_int_function_result_deviceType_x(
    int prm_pairing_call_x_int_val_flag_isNativeParser_x,
    int prm_pairing_call_x_int_val_flag_hasIdentity_x,
    int prm_pairing_call_x_int_val_flag_hasSuppliedType_x,
    int prm_pairing_call_x_int_val_in_mappedDeviceType_x,
    int prm_pairing_call_x_int_val_in_prefixDeviceType_x) {
    if (prm_pairing_call_x_int_val_flag_isNativeParser_x)
        return -1;
    if (!prm_pairing_call_x_int_val_flag_hasIdentity_x)
        return 6;
    int loc_pairing_call_x_int_val_stat_deviceType_x =
        prm_pairing_call_x_int_val_flag_hasSuppliedType_x
            ? prm_pairing_call_x_int_val_in_mappedDeviceType_x
            : prm_pairing_call_x_int_val_in_prefixDeviceType_x;
    return loc_pairing_call_x_int_val_stat_deviceType_x < 0 ? 6 : loc_pairing_call_x_int_val_stat_deviceType_x;
}

// The gateway occupies slot zero. Logical slots 13..18 reuse positions 1..6.
int external_pairing_callerThread_x_int_function_result_physicalSlot_x(
    int prm_pairing_call_x_int_val_idx_slot_elem) {
    return prm_pairing_call_x_int_val_idx_slot_elem > 12
               ? prm_pairing_call_x_int_val_idx_slot_elem - 12
               : prm_pairing_call_x_int_val_idx_slot_elem;
}

int external_pairing_callerThread_x_int_function_result_scanTarget_x(
    int prm_pairing_call_x_int_val_idx_pass_elem,
    int prm_pairing_call_x_int_val_idx_physicalSlot_elem) {
    int loc_pairing_call_x_int_val_idx_slot_elem =
        logical_slot(prm_pairing_call_x_int_val_idx_pass_elem,
                     prm_pairing_call_x_int_val_idx_physicalSlot_elem);
    return expected(loc_pairing_call_x_int_val_idx_slot_elem) < 0
               ? -1
               : loc_pairing_call_x_int_val_idx_slot_elem;
}

// Bits 0..1 identify photos needing a retake, 2 indicates two trays, 3
// hides a pending tray, 4 advances to it, and 5 means binding is complete.
int external_pairing_callerThread_x_int_function_result_reviewState_x(
    int prm_pairing_call_x_int_val_flag_isVerifying_x,
    int prm_pairing_call_x_int_val_flag_isCorrecting_x,
    int prm_pairing_call_x_int_val_flag_hasFirstPhoto_x,
    int prm_pairing_call_x_int_val_flag_hasSecondPhoto_x) {
    int loc_pairing_call_x_int_val_mask_reviewState_bit = 0;
    for (int loc_pairing_call_x_int_val_idx_slot_elem = 0;
         loc_pairing_call_x_int_val_idx_slot_elem <= 18;
         ++loc_pairing_call_x_int_val_idx_slot_elem) {
        if (loc_pairing_call_x_int_val_idx_slot_elem > 12 &&
            expected(loc_pairing_call_x_int_val_idx_slot_elem) >= 0)
            loc_pairing_call_x_int_val_mask_reviewState_bit |= 4;
        if (!prm_pairing_call_x_int_val_flag_isCorrecting_x &&
            status(loc_pairing_call_x_int_val_idx_slot_elem) > file_binding_any_x_int_val_cnst_optional_x) {
            if (loc_pairing_call_x_int_val_idx_slot_elem > 12) {
                if (prm_pairing_call_x_int_val_flag_hasSecondPhoto_x)
                    loc_pairing_call_x_int_val_mask_reviewState_bit |= 2;
            } else if (prm_pairing_call_x_int_val_flag_hasFirstPhoto_x)
                loc_pairing_call_x_int_val_mask_reviewState_bit |= 1;
        }
    }
    if ((loc_pairing_call_x_int_val_mask_reviewState_bit & 4) &&
        prm_pairing_call_x_int_val_flag_isVerifying_x &&
        !prm_pairing_call_x_int_val_flag_hasSecondPhoto_x) {
        loc_pairing_call_x_int_val_mask_reviewState_bit |= 8;
        if (!(loc_pairing_call_x_int_val_mask_reviewState_bit & 3))
            loc_pairing_call_x_int_val_mask_reviewState_bit |= 16;
    }
    if (complete() > 0)
        loc_pairing_call_x_int_val_mask_reviewState_bit |= 32;
    return loc_pairing_call_x_int_val_mask_reviewState_bit;
}

int external_pairing_callerThread_x_int_function_result_choosePass_x(
    int prm_pairing_call_x_int_val_idx_requestedPass_elem,
    int prm_pairing_call_x_int_val_idx_currentPass_elem,
    int prm_pairing_call_x_int_val_flag_isReady_x,
    int prm_pairing_call_x_int_val_mask_retake_bit) {
    if (prm_pairing_call_x_int_val_idx_requestedPass_elem >= 0)
        return prm_pairing_call_x_int_val_idx_requestedPass_elem;
    if (prm_pairing_call_x_int_val_flag_isReady_x &&
        prm_pairing_call_x_int_val_mask_retake_bit &&
        !(prm_pairing_call_x_int_val_mask_retake_bit &
          (prm_pairing_call_x_int_val_idx_currentPass_elem ? 2 : 1)))
        return (prm_pairing_call_x_int_val_mask_retake_bit & 1) ? 0 : 1;
    return prm_pairing_call_x_int_val_idx_currentPass_elem;
}

int external_pairing_callerThread_x_int_function_result_validateDraft_x(
    int prm_pairing_call_x_int_val_flag_isScanning_x,
    int prm_pairing_call_x_int_val_flag_hasProject_x,
    int prm_pairing_call_x_int_val_flag_hasRoom_x,
    int prm_pairing_call_x_int_val_flag_hasCabinet_x,
    int prm_pairing_call_x_int_val_flag_isRegistered_x,
    int prm_pairing_call_x_int_val_flag_isEnabled_x,
    int prm_pairing_call_x_int_val_flag_isMultiple_x) {
    if (!prm_pairing_call_x_int_val_flag_isScanning_x &&
        !(prm_pairing_call_x_int_val_flag_hasCabinet_x &&
          prm_pairing_call_x_int_val_flag_hasProject_x &&
          prm_pairing_call_x_int_val_flag_hasRoom_x))
        return 1;
    if (prm_pairing_call_x_int_val_flag_isRegistered_x)
        return 2;
    if (!prm_pairing_call_x_int_val_flag_isEnabled_x &&
        !prm_pairing_call_x_int_val_flag_isMultiple_x)
        return 3;
    return 0;
}

// A new validation sequence starts at point ordinal zero. Only successful
// addresses are appended. There are at most 18 active temperature
// points.
static double int_pairing_call_own_dbl_arr18_stat_address_x[18];

int external_pairing_callerThread_x_int_function_result_appendAddress_x(
    unsigned prm_pairing_call_x_uint_val_idx_point_elem,
    double prm_pairing_call_x_dbl_val_in_address_x) {
    if (prm_pairing_call_x_uint_val_idx_point_elem >= 18 ||
        !int_pairing_call_is_safeInteger_x_x_int_x(
            prm_pairing_call_x_dbl_val_in_address_x))
        return 0;
    for (unsigned loc_pairing_call_x_uint_val_idx_point_elem = 0;
         loc_pairing_call_x_uint_val_idx_point_elem <
         prm_pairing_call_x_uint_val_idx_point_elem;
         ++loc_pairing_call_x_uint_val_idx_point_elem)
        if (int_pairing_call_own_dbl_arr18_stat_address_x
                [loc_pairing_call_x_uint_val_idx_point_elem] ==
            prm_pairing_call_x_dbl_val_in_address_x)
            return 0;
    int_pairing_call_own_dbl_arr18_stat_address_x
        [prm_pairing_call_x_uint_val_idx_point_elem] =
            prm_pairing_call_x_dbl_val_in_address_x;
    return 1;
}

int external_pairing_callerThread_x_int_function_result_validField_x(
    int prm_pairing_call_x_int_val_flag_isPresent_x,
    double prm_pairing_call_x_dbl_val_in_value_x) {
    return prm_pairing_call_x_int_val_flag_isPresent_x &&
           int_pairing_call_is_safeInteger_x_x_int_x(
               prm_pairing_call_x_dbl_val_in_value_x);
}

int external_pairing_callerThread_x_int_function_result_validTemperature_x(
    int prm_pairing_call_x_int_val_idx_slot_elem,
    int prm_pairing_call_x_int_val_flag_isPresent_x,
    double prm_pairing_call_x_dbl_val_in_warningTemperature_degC,
    double prm_pairing_call_x_dbl_val_in_alarmTemperature_degC) {
    return !prm_pairing_call_x_int_val_idx_slot_elem ||
           (prm_pairing_call_x_int_val_flag_isPresent_x &&
            isfinite(prm_pairing_call_x_dbl_val_in_warningTemperature_degC) &&
            isfinite(prm_pairing_call_x_dbl_val_in_alarmTemperature_degC));
}

// 0 retain, 1 apply manual type, 2 reset it after an identity edit.
int external_pairing_callerThread_x_int_function_result_editPoint_x(
    int prm_pairing_call_x_int_val_flag_hasSameCode_x,
    int prm_pairing_call_x_int_val_flag_hasSameType_x) {
    if (!prm_pairing_call_x_int_val_flag_hasSameCode_x)
        return 2;
    return prm_pairing_call_x_int_val_flag_hasSameType_x ? 0 : 1;
}

// 0 keep draft, 1 start second tray, 2 insert, 3 replace revision.
int external_pairing_callerThread_x_int_function_result_advanceDraft_x(
    int prm_pairing_call_x_int_val_flag_hasNextPoint_x,
    int prm_pairing_call_x_int_val_flag_isBindingComplete_x,
    int prm_pairing_call_x_int_val_flag_isValid_x,
    int prm_pairing_call_x_int_val_flag_isCorrecting_x) {
    if (prm_pairing_call_x_int_val_flag_hasNextPoint_x)
        return 1;
    if (!prm_pairing_call_x_int_val_flag_isBindingComplete_x ||
        !prm_pairing_call_x_int_val_flag_isValid_x)
        return 0;
    return prm_pairing_call_x_int_val_flag_isCorrecting_x ? 3 : 2;
}

// Kind 0 unknown, 1 tray, 2 cabinet, 3 close-up. Legacy requests without
// a snapshot may only populate a completely empty tray.
int external_pairing_callerThread_x_int_function_result_sameRequest_x(
    int prm_pairing_call_x_int_val_in_requestKind_x,
    int prm_pairing_call_x_int_val_flag_hasSameDestination_x,
    int prm_pairing_call_x_int_val_flag_hasSnapshot_x,
    int prm_pairing_call_x_int_val_flag_hasSameSnapshot_x,
    int prm_pairing_call_x_int_val_cnt_photo_elem,
    int prm_pairing_call_x_int_val_cnt_point_elem) {
    if (!prm_pairing_call_x_int_val_in_requestKind_x ||
        !prm_pairing_call_x_int_val_flag_hasSameDestination_x)
        return 0;
    if (prm_pairing_call_x_int_val_flag_hasSnapshot_x)
        return prm_pairing_call_x_int_val_flag_hasSameSnapshot_x;
    return prm_pairing_call_x_int_val_in_requestKind_x == 1 &&
           !prm_pairing_call_x_int_val_cnt_photo_elem &&
           !prm_pairing_call_x_int_val_cnt_point_elem;
}

int external_pairing_callerThread_x_int_function_result_retryRequest_x(
    int prm_pairing_call_x_int_val_flag_isSameRequest_x,
    int prm_pairing_call_x_int_val_flag_isRegistered_x,
    int prm_pairing_call_x_int_val_flag_isCloseUp_x,
    int prm_pairing_call_x_int_val_flag_isEnabled_x) {
    return prm_pairing_call_x_int_val_flag_isSameRequest_x &&
           !prm_pairing_call_x_int_val_flag_isRegistered_x &&
           (!prm_pairing_call_x_int_val_flag_isCloseUp_x ||
            prm_pairing_call_x_int_val_flag_isEnabled_x);
}

// Result codes are mapped to localized captions by the presentation layer.
int external_pairing_callerThread_x_int_function_result_scanIssue_x(
    int prm_pairing_call_x_int_val_in_result_x,
    unsigned prm_pairing_call_x_uint_val_mask_visibleCorner_bit,
    int prm_pairing_call_x_int_val_cnt_detectedCorner_elem,
    int prm_pairing_call_x_int_val_in_issue_x,
    int prm_pairing_call_x_int_val_flag_hasCode_x,
    int prm_pairing_call_x_int_val_flag_isMultiple_x) {
    if (prm_pairing_call_x_int_val_in_result_x == 1 ||
        prm_pairing_call_x_int_val_in_result_x == -1) {
        int loc_pairing_call_x_int_val_cnt_visibleCorner_elem = 0;
        for (unsigned loc_pairing_call_x_uint_val_idx_corner_elem = 0;
             loc_pairing_call_x_uint_val_idx_corner_elem < 4;
             ++loc_pairing_call_x_uint_val_idx_corner_elem)
            loc_pairing_call_x_int_val_cnt_visibleCorner_elem +=
                (prm_pairing_call_x_uint_val_mask_visibleCorner_bit >>
                 loc_pairing_call_x_uint_val_idx_corner_elem) &
                1;
        return prm_pairing_call_x_int_val_in_result_x == 1 &&
                       loc_pairing_call_x_int_val_cnt_visibleCorner_elem >= 3 &&
                       prm_pairing_call_x_int_val_cnt_detectedCorner_elem ==
                           loc_pairing_call_x_int_val_cnt_visibleCorner_elem
                   ? 0
                   : 1;
    }
    if (prm_pairing_call_x_int_val_in_result_x == -2) {
        if (prm_pairing_call_x_int_val_in_issue_x >= 0)
            return 2;
        if (prm_pairing_call_x_int_val_in_issue_x == -4)
            return 3;
        return prm_pairing_call_x_int_val_in_issue_x == -3 ? 4 : 5;
    }
    if (prm_pairing_call_x_int_val_in_result_x == -3)
        return 6;
    if (prm_pairing_call_x_int_val_flag_isMultiple_x)
        return 7;
    return prm_pairing_call_x_int_val_flag_hasCode_x ? 0 : 8;
}

int external_pairing_callerThread_x_int_function_result_readable_x(int prm_pairing_call_x_int_val_in_state_x) {
    return prm_pairing_call_x_int_val_in_state_x == file_binding_any_x_int_val_cnst_accept_x ||
           prm_pairing_call_x_int_val_in_state_x == file_binding_any_x_int_val_cnst_mismatch_x;
}

int external_pairing_callerThread_x_int_function_result_liveAction_x(
    int prm_pairing_call_x_int_val_in_state_x,
    int prm_pairing_call_x_int_val_flag_isRepeated_x) {
    if (prm_pairing_call_x_int_val_in_state_x == file_binding_any_x_int_val_cnst_unverified_x)
        return 1;
    return external_pairing_callerThread_x_int_function_result_readable_x(prm_pairing_call_x_int_val_in_state_x) &&
                   prm_pairing_call_x_int_val_flag_isRepeated_x
               ? 2
               : 0;
}

// Input overrides belong only to unsnapped, fully identified cabinets.
// 0 leave unchanged, 1 remove redundant overrides, 2 store differences.
int external_pairing_callerThread_x_int_function_result_inputAction_x(
    int prm_pairing_call_x_int_val_flag_hasProject_x,
    int prm_pairing_call_x_int_val_flag_hasRoom_x,
    int prm_pairing_call_x_int_val_flag_hasCabinet_x,
    int prm_pairing_call_x_int_val_cnt_photo_elem,
    int prm_pairing_call_x_int_val_flag_isKnown_x,
    int prm_pairing_call_x_int_val_cnt_changedField_elem) {
    if (!prm_pairing_call_x_int_val_flag_hasProject_x ||
        !prm_pairing_call_x_int_val_flag_hasRoom_x ||
        !prm_pairing_call_x_int_val_flag_hasCabinet_x ||
        prm_pairing_call_x_int_val_cnt_photo_elem)
        return 0;
    return prm_pairing_call_x_int_val_flag_isKnown_x &&
                   !prm_pairing_call_x_int_val_cnt_changedField_elem
               ? 1
               : 2;
}

// A committed room voltage takes precedence over the import. The built-in
// directory supplies defaults only where no imported source supplies one.
int external_pairing_callerThread_x_int_function_result_voltageSource_x(
    int prm_pairing_call_x_int_val_flag_hasLedgerValue_x,
    int prm_pairing_call_x_int_val_flag_hasCabinetImport_x,
    int prm_pairing_call_x_int_val_flag_hasRoomImport_x,
    int prm_pairing_call_x_int_val_flag_hasDirectoryValue_x) {
    if (prm_pairing_call_x_int_val_flag_hasLedgerValue_x)
        return 0;
    if (prm_pairing_call_x_int_val_flag_hasCabinetImport_x)
        return 1;
    if (prm_pairing_call_x_int_val_flag_hasRoomImport_x)
        return 2;
    return prm_pairing_call_x_int_val_flag_hasDirectoryValue_x ? 3 : 4;
}

int external_pairing_callerThread_x_int_function_result_configurePoint_x(
    int prm_pairing_call_x_int_val_idx_slot_elem,
    int prm_pairing_call_x_int_val_flag_isCustomized_x,
    int prm_pairing_call_x_int_val_in_configuredDeviceType_x,
    int prm_pairing_call_x_int_val_in_fallbackDeviceType_x) {
    if (prm_pairing_call_x_int_val_idx_slot_elem > 0)
        set_target(prm_pairing_call_x_int_val_idx_slot_elem,
                   prm_pairing_call_x_int_val_flag_isCustomized_x
                       ? prm_pairing_call_x_int_val_in_configuredDeviceType_x
                       : prm_pairing_call_x_int_val_in_fallbackDeviceType_x);
    return expected(prm_pairing_call_x_int_val_idx_slot_elem);
}

void external_pairing_callerThread_x_void_function_result_assignPoint_x(
    int prm_pairing_call_x_int_val_idx_slot_elem,
    int prm_pairing_call_x_int_val_in_manualDeviceType_x,
    int prm_pairing_call_x_int_val_in_parsedDeviceType_x,
    int prm_pairing_call_x_int_val_flag_isMultiple_x) {
    assign(prm_pairing_call_x_int_val_idx_slot_elem,
           prm_pairing_call_x_int_val_in_manualDeviceType_x,
           prm_pairing_call_x_int_val_in_parsedDeviceType_x);
    if (prm_pairing_call_x_int_val_flag_isMultiple_x)
        mark_multiple(prm_pairing_call_x_int_val_idx_slot_elem);
}

int external_pairing_callerThread_x_int_function_result_retakeRequest_x(
    int prm_pairing_call_x_int_val_flag_isTray_x,
    int prm_pairing_call_x_int_val_flag_isSameRequest_x,
    int prm_pairing_call_x_int_val_flag_isRegistered_x,
    int prm_pairing_call_x_int_val_flag_hasPhoto_x,
    int prm_pairing_call_x_int_val_flag_isUnresolved_x) {
    return prm_pairing_call_x_int_val_flag_isTray_x &&
           prm_pairing_call_x_int_val_flag_isSameRequest_x &&
           !prm_pairing_call_x_int_val_flag_isRegistered_x &&
           (!prm_pairing_call_x_int_val_flag_hasPhoto_x ||
            prm_pairing_call_x_int_val_flag_isUnresolved_x);
}

int external_pairing_callerThread_x_int_function_result_scanDestination_x(
    int prm_pairing_call_x_int_val_flag_isCloseUp_x,
    int prm_pairing_call_x_int_val_flag_hasMarker_x,
    int prm_pairing_call_x_int_val_flag_isSingleScan_x,
    int prm_pairing_call_x_int_val_flag_hasConflict_x,
    int prm_pairing_call_x_int_val_flag_hasPayload_x,
    int prm_pairing_call_x_int_val_flag_hasCabinet_x) {
    if (prm_pairing_call_x_int_val_flag_isCloseUp_x)
        return prm_pairing_call_x_int_val_flag_hasMarker_x ? -1 : 1;
    if (prm_pairing_call_x_int_val_flag_isSingleScan_x)
        return 0;
    if (prm_pairing_call_x_int_val_flag_hasConflict_x)
        return -2;
    if (!prm_pairing_call_x_int_val_flag_hasPayload_x)
        return prm_pairing_call_x_int_val_flag_hasCabinet_x ? 1 : -3;
    return 0;
}

int external_pairing_callerThread_x_int_function_result_trayLock_x(
    int prm_pairing_call_x_int_val_flag_isRegistered_x,
    int prm_pairing_call_x_int_val_flag_isPaused_x) {
    if (prm_pairing_call_x_int_val_flag_isRegistered_x)
        return 1;
    return prm_pairing_call_x_int_val_flag_isPaused_x ? 2 : 0;
}
