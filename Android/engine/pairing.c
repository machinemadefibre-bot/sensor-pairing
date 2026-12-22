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
static unsigned char *internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte;
static uint32_t internal_pairing_callerThread_x_uint32T_value_capacity_payload_byte;

unsigned char *external_pairing_callerThread_borrowed_unsignedChar_functionPtr_result_reservePayload_byte(
    uint32_t parameter_pairing_callerThread_x_uint32T_value_input_length_byte) {
    if (parameter_pairing_callerThread_x_uint32T_value_input_length_byte >
        internal_pairing_callerThread_x_uint32T_value_capacity_payload_byte) {
        unsigned char *local_pairing_callerThread_owned_unsignedChar_ptr_state_replacement_byte =
            realloc(internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte,
                    parameter_pairing_callerThread_x_uint32T_value_input_length_byte);
        if (!local_pairing_callerThread_owned_unsignedChar_ptr_state_replacement_byte)
            return NULL;
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte =
            local_pairing_callerThread_owned_unsignedChar_ptr_state_replacement_byte;
        internal_pairing_callerThread_x_uint32T_value_capacity_payload_byte =
            parameter_pairing_callerThread_x_uint32T_value_input_length_byte;
    }
    return internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte;
}

// 0 is bare text, -1 is an invalid reserved prefix. A single scan accepts
// either version followed by a corner in {TL, TR, BR, BL}.
int external_pairing_callerThread_x_int_function_result_markerVersion_x(
    uint32_t parameter_pairing_callerThread_x_uint32T_value_input_length_byte) {
    if (parameter_pairing_callerThread_x_uint32T_value_input_length_byte >
            internal_pairing_callerThread_x_uint32T_value_capacity_payload_byte ||
        parameter_pairing_callerThread_x_uint32T_value_input_length_byte < 3 ||
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[0] != 'V')
        return 0;
    uint32_t local_pairing_callerThread_x_uint32T_value_index_cursor_byte = 1;
    while (local_pairing_callerThread_x_uint32T_value_index_cursor_byte <
               parameter_pairing_callerThread_x_uint32T_value_input_length_byte &&
           internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                   [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] >= '0' &&
           internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                   [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] <= '9')
        ++local_pairing_callerThread_x_uint32T_value_index_cursor_byte;
    if (local_pairing_callerThread_x_uint32T_value_index_cursor_byte == 1 ||
        local_pairing_callerThread_x_uint32T_value_index_cursor_byte ==
            parameter_pairing_callerThread_x_uint32T_value_input_length_byte ||
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] != ':')
        return 0;
    if (local_pairing_callerThread_x_uint32T_value_index_cursor_byte != 2 ||
        parameter_pairing_callerThread_x_uint32T_value_input_length_byte < 6 ||
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[5] != ':' ||
        (internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[1] != '1' &&
         internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[1] != '2') ||
        (internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[3] != 'T' &&
         internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[3] != 'B') ||
        (internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[4] != 'L' &&
         internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[4] != 'R'))
        return -1;
    return internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[1] - '0';
}

// V2 length is in bytes. Both the number and extension may contain colons.
// Return the first extension byte, or zero on invalid input. The host supplies
// UTF-8 from its encoder, so a non-continuation byte starts a character.
uint32_t external_pairing_callerThread_x_uint32T_function_result_extensionOffset_byte(
    uint32_t parameter_pairing_callerThread_x_uint32T_value_input_length_byte) {
    if (parameter_pairing_callerThread_x_uint32T_value_input_length_byte >
            internal_pairing_callerThread_x_uint32T_value_capacity_payload_byte ||
        !parameter_pairing_callerThread_x_uint32T_value_input_length_byte ||
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte[0] == '0')
        return 0;
    uint32_t local_pairing_callerThread_x_uint32T_value_index_cursor_byte = 0;
    uint32_t local_pairing_callerThread_x_uint32T_value_count_count_x = 0;
    while (local_pairing_callerThread_x_uint32T_value_index_cursor_byte <
               parameter_pairing_callerThread_x_uint32T_value_input_length_byte &&
           internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                   [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] >= '0' &&
           internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                   [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] <= '9') {
        uint32_t local_pairing_callerThread_x_uint32T_value_state_digit_x =
            internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                [local_pairing_callerThread_x_uint32T_value_index_cursor_byte] -
            '0';
        if (local_pairing_callerThread_x_uint32T_value_count_count_x >
            (UINT32_MAX - local_pairing_callerThread_x_uint32T_value_state_digit_x) / 10)
            return 0;
        local_pairing_callerThread_x_uint32T_value_count_count_x =
            10 * local_pairing_callerThread_x_uint32T_value_count_count_x +
            local_pairing_callerThread_x_uint32T_value_state_digit_x;
        ++local_pairing_callerThread_x_uint32T_value_index_cursor_byte;
    }
    if (!local_pairing_callerThread_x_uint32T_value_count_count_x ||
        local_pairing_callerThread_x_uint32T_value_index_cursor_byte ==
            parameter_pairing_callerThread_x_uint32T_value_input_length_byte ||
        internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                [local_pairing_callerThread_x_uint32T_value_index_cursor_byte++] != ':' ||
        local_pairing_callerThread_x_uint32T_value_count_count_x >=
            parameter_pairing_callerThread_x_uint32T_value_input_length_byte -
                local_pairing_callerThread_x_uint32T_value_index_cursor_byte)
        return 0;
    return (internal_pairing_callerThread_owned_unsignedChar_ptr_state_payload_byte
                [local_pairing_callerThread_x_uint32T_value_index_cursor_byte +
                 local_pairing_callerThread_x_uint32T_value_count_count_x] &
            192) == 128
               ? 0
               : local_pairing_callerThread_x_uint32T_value_index_cursor_byte +
                     local_pairing_callerThread_x_uint32T_value_count_count_x;
}

int external_pairing_callerThread_x_int_function_result_matchCabinet_x(
    int parameter_pairing_callerThread_x_int_value_input_numberMatches_x,
    int parameter_pairing_callerThread_x_int_value_input_hasProject_x,
    int parameter_pairing_callerThread_x_int_value_input_projectMatches_x,
    int parameter_pairing_callerThread_x_int_value_input_hasRoom_x,
    int parameter_pairing_callerThread_x_int_value_input_roomMatches_x) {
    return parameter_pairing_callerThread_x_int_value_input_numberMatches_x &&
           (!parameter_pairing_callerThread_x_int_value_input_hasProject_x ||
            parameter_pairing_callerThread_x_int_value_input_projectMatches_x) &&
           (!parameter_pairing_callerThread_x_int_value_input_hasRoom_x ||
            parameter_pairing_callerThread_x_int_value_input_roomMatches_x);
}

// -1 mismatch, 0 search directory, 1 keep active selection.
int external_pairing_callerThread_x_int_function_result_currentCabinet_x(
    int parameter_pairing_callerThread_x_int_value_input_selected_x,
    int parameter_pairing_callerThread_x_int_value_input_single_x,
    int parameter_pairing_callerThread_x_int_value_input_hasPhoto_x,
    int parameter_pairing_callerThread_x_int_value_input_matches_x) {
    if (!parameter_pairing_callerThread_x_int_value_input_selected_x)
        return 0;
    if (parameter_pairing_callerThread_x_int_value_input_matches_x)
        return 1;
    return parameter_pairing_callerThread_x_int_value_input_single_x &&
                   !parameter_pairing_callerThread_x_int_value_input_hasPhoto_x
               ? 0
               : -1;
}

// Directory duplicates in the same room resolve to the last row. A bare
// single scan may register an unknown number in the active room.
int external_pairing_callerThread_x_int_function_result_resolveCabinet_x(
    int parameter_pairing_callerThread_x_int_value_input_single_x,
    int parameter_pairing_callerThread_x_int_value_input_tagged_x,
    int parameter_pairing_callerThread_x_int_value_input_found_x,
    int parameter_pairing_callerThread_x_int_value_input_ambiguous_x) {
    if (parameter_pairing_callerThread_x_int_value_input_ambiguous_x)
        return -2;
    if (parameter_pairing_callerThread_x_int_value_input_found_x)
        return 1;
    return parameter_pairing_callerThread_x_int_value_input_single_x &&
                   !parameter_pairing_callerThread_x_int_value_input_tagged_x
               ? 0
               : -1;
}

int external_pairing_callerThread_x_int_function_result_doorConflict_x(
    int parameter_pairing_callerThread_x_int_value_input_hasPhoto_x,
    int parameter_pairing_callerThread_x_int_value_input_tagged_x,
    int parameter_pairing_callerThread_x_int_value_input_samePayload_x,
    int parameter_pairing_callerThread_x_int_value_input_sameVersion_x) {
    return (parameter_pairing_callerThread_x_int_value_input_hasPhoto_x ||
            parameter_pairing_callerThread_x_int_value_input_tagged_x) &&
           !(parameter_pairing_callerThread_x_int_value_input_samePayload_x &&
             parameter_pairing_callerThread_x_int_value_input_sameVersion_x);
}

// 0 retain, 1 open record, 2 resume draft, 3 create, 4 inherit settings.
int external_pairing_callerThread_x_int_function_result_switchCabinet_x(
    int parameter_pairing_callerThread_x_int_value_input_paired_x,
    int parameter_pairing_callerThread_x_int_value_input_same_x,
    int parameter_pairing_callerThread_x_int_value_input_paused_x,
    int parameter_pairing_callerThread_x_int_value_input_selected_x,
    int parameter_pairing_callerThread_x_int_value_input_sameRoom_x,
    int parameter_pairing_callerThread_x_int_value_input_hasNumber_x,
    int parameter_pairing_callerThread_x_int_value_input_hasInput_x) {
    if (parameter_pairing_callerThread_x_int_value_input_paired_x)
        return 1;
    if (parameter_pairing_callerThread_x_int_value_input_same_x)
        return 0;
    if (parameter_pairing_callerThread_x_int_value_input_paused_x)
        return 2;
    return !parameter_pairing_callerThread_x_int_value_input_selected_x &&
                   (parameter_pairing_callerThread_x_int_value_input_sameRoom_x ||
                    parameter_pairing_callerThread_x_int_value_input_hasNumber_x) &&
                   !parameter_pairing_callerThread_x_int_value_input_hasInput_x
               ? 4
               : 3;
}

static int internal_pairing_callerThread_x_int_function_result_safeInteger_x(
    double parameter_pairing_callerThread_x_double_value_input_value_x) {
    return fabs(parameter_pairing_callerThread_x_double_value_input_value_x) <= 9007199254740991.0 &&
           trunc(parameter_pairing_callerThread_x_double_value_input_value_x) ==
               parameter_pairing_callerThread_x_double_value_input_value_x;
}

int external_pairing_callerThread_x_int_function_result_validBoard_x(
    double parameter_pairing_callerThread_x_double_value_input_width_x,
    double parameter_pairing_callerThread_x_double_value_input_height_x,
    double parameter_pairing_callerThread_x_double_value_input_rows_x,
    double parameter_pairing_callerThread_x_double_value_input_columns_x) {
    return isfinite(parameter_pairing_callerThread_x_double_value_input_width_x) &&
           isfinite(parameter_pairing_callerThread_x_double_value_input_height_x) &&
           parameter_pairing_callerThread_x_double_value_input_width_x > 0 &&
           parameter_pairing_callerThread_x_double_value_input_height_x > 0 &&
           internal_pairing_callerThread_x_int_function_result_safeInteger_x(
               parameter_pairing_callerThread_x_double_value_input_rows_x) &&
           parameter_pairing_callerThread_x_double_value_input_rows_x > 0 &&
           internal_pairing_callerThread_x_int_function_result_safeInteger_x(
               parameter_pairing_callerThread_x_double_value_input_columns_x) &&
           parameter_pairing_callerThread_x_double_value_input_columns_x > 0;
}

int external_pairing_callerThread_x_int_function_result_validCorner_x(
    double parameter_pairing_callerThread_x_double_value_input_width_x,
    double parameter_pairing_callerThread_x_double_value_input_height_x,
    double parameter_pairing_callerThread_x_double_value_input_x_x,
    double parameter_pairing_callerThread_x_double_value_input_y_x,
    double parameter_pairing_callerThread_x_double_value_input_nextX_x,
    double parameter_pairing_callerThread_x_double_value_input_nextY_x,
    double parameter_pairing_callerThread_x_double_value_input_lastX_x,
    double parameter_pairing_callerThread_x_double_value_input_lastY_x,
    int parameter_pairing_callerThread_x_int_value_input_correctTag_x) {
    return parameter_pairing_callerThread_x_int_value_input_correctTag_x &&
           parameter_pairing_callerThread_x_double_value_input_x_x >= 0 &&
           parameter_pairing_callerThread_x_double_value_input_y_x >= 0 &&
           parameter_pairing_callerThread_x_double_value_input_x_x <=
               parameter_pairing_callerThread_x_double_value_input_width_x &&
           parameter_pairing_callerThread_x_double_value_input_y_x <=
               parameter_pairing_callerThread_x_double_value_input_height_x &&
           (parameter_pairing_callerThread_x_double_value_input_nextX_x -
            parameter_pairing_callerThread_x_double_value_input_x_x) *
                   (parameter_pairing_callerThread_x_double_value_input_lastY_x -
                    parameter_pairing_callerThread_x_double_value_input_nextY_x) >
               (parameter_pairing_callerThread_x_double_value_input_nextY_x -
                parameter_pairing_callerThread_x_double_value_input_y_x) *
                   (parameter_pairing_callerThread_x_double_value_input_lastX_x -
                    parameter_pairing_callerThread_x_double_value_input_nextX_x);
}

int external_pairing_callerThread_x_int_function_result_validRegion_x(
    double parameter_pairing_callerThread_x_double_value_input_width_x,
    double parameter_pairing_callerThread_x_double_value_input_height_x,
    double parameter_pairing_callerThread_x_double_value_input_x_x,
    double parameter_pairing_callerThread_x_double_value_input_y_x,
    double parameter_pairing_callerThread_x_double_value_input_spanX_x,
    double parameter_pairing_callerThread_x_double_value_input_spanY_x) {
    return parameter_pairing_callerThread_x_double_value_input_spanX_x > 0 &&
           parameter_pairing_callerThread_x_double_value_input_spanY_x > 0 &&
           parameter_pairing_callerThread_x_double_value_input_x_x -
                   parameter_pairing_callerThread_x_double_value_input_spanX_x / 2 >=
               0 &&
           parameter_pairing_callerThread_x_double_value_input_y_x -
                   parameter_pairing_callerThread_x_double_value_input_spanY_x / 2 >=
               0 &&
           parameter_pairing_callerThread_x_double_value_input_x_x +
                   parameter_pairing_callerThread_x_double_value_input_spanX_x / 2 <=
               parameter_pairing_callerThread_x_double_value_input_width_x &&
           parameter_pairing_callerThread_x_double_value_input_y_x +
                   parameter_pairing_callerThread_x_double_value_input_spanY_x / 2 <=
               parameter_pairing_callerThread_x_double_value_input_height_x;
}

int external_pairing_callerThread_x_int_function_result_validPlan_x(
    int parameter_pairing_callerThread_x_int_value_input_hasMold_x,
    double parameter_pairing_callerThread_x_double_value_input_count_x,
    double parameter_pairing_callerThread_x_double_value_input_mapped_x) {
    return parameter_pairing_callerThread_x_int_value_input_hasMold_x &&
           parameter_pairing_callerThread_x_double_value_input_count_x ==
               parameter_pairing_callerThread_x_double_value_input_mapped_x &&
           parameter_pairing_callerThread_x_double_value_input_count_x > 0 &&
           parameter_pairing_callerThread_x_double_value_input_count_x <= 18;
}

int external_pairing_callerThread_x_int_function_result_validPoint_x(
    int parameter_pairing_callerThread_x_int_value_input_area_x,
    int parameter_pairing_callerThread_x_int_value_input_phase_x,
    int parameter_pairing_callerThread_x_int_value_input_label_x,
    int parameter_pairing_callerThread_x_int_value_input_type_x,
    double parameter_pairing_callerThread_x_double_value_input_offset_x) {
    return parameter_pairing_callerThread_x_int_value_input_area_x &&
           parameter_pairing_callerThread_x_int_value_input_phase_x &&
           parameter_pairing_callerThread_x_int_value_input_label_x &&
           parameter_pairing_callerThread_x_int_value_input_type_x >= 1 &&
           parameter_pairing_callerThread_x_int_value_input_type_x <= 4 &&
           internal_pairing_callerThread_x_int_function_result_safeInteger_x(
               parameter_pairing_callerThread_x_double_value_input_offset_x);
}

int external_pairing_callerThread_x_int_function_result_validRule_x(
    int parameter_pairing_callerThread_x_int_value_input_nativeParser_x,
    double parameter_pairing_callerThread_x_double_value_input_priority_x,
    double parameter_pairing_callerThread_x_double_value_input_identityGroup_x,
    double parameter_pairing_callerThread_x_double_value_input_typeGroup_x,
    int parameter_pairing_callerThread_x_int_value_input_hasType_x) {
    return internal_pairing_callerThread_x_int_function_result_safeInteger_x(
               parameter_pairing_callerThread_x_double_value_input_priority_x) &&
           (!parameter_pairing_callerThread_x_int_value_input_hasType_x ||
            (internal_pairing_callerThread_x_int_function_result_safeInteger_x(
                 parameter_pairing_callerThread_x_double_value_input_typeGroup_x) &&
             parameter_pairing_callerThread_x_double_value_input_typeGroup_x >= 0)) &&
           (parameter_pairing_callerThread_x_int_value_input_nativeParser_x ||
            (internal_pairing_callerThread_x_int_function_result_safeInteger_x(
                 parameter_pairing_callerThread_x_double_value_input_identityGroup_x) &&
             parameter_pairing_callerThread_x_double_value_input_identityGroup_x >= 0));
}

// -1 asks model.c for native parsing. 6 is its invalid-type sentinel.
int external_pairing_callerThread_x_int_function_result_deviceType_x(
    int parameter_pairing_callerThread_x_int_value_input_nativeParser_x,
    int parameter_pairing_callerThread_x_int_value_input_hasIdentity_x,
    int parameter_pairing_callerThread_x_int_value_input_supplied_x,
    int parameter_pairing_callerThread_x_int_value_input_mapped_x,
    int parameter_pairing_callerThread_x_int_value_input_prefix_x) {
    if (parameter_pairing_callerThread_x_int_value_input_nativeParser_x)
        return -1;
    if (!parameter_pairing_callerThread_x_int_value_input_hasIdentity_x)
        return 6;
    int local_pairing_callerThread_x_int_value_state_type_x =
        parameter_pairing_callerThread_x_int_value_input_supplied_x
            ? parameter_pairing_callerThread_x_int_value_input_mapped_x
            : parameter_pairing_callerThread_x_int_value_input_prefix_x;
    return local_pairing_callerThread_x_int_value_state_type_x < 0 ? 6 : local_pairing_callerThread_x_int_value_state_type_x;
}

// The gateway occupies slot zero. Logical slots 13..18 reuse positions 1..6.
int external_pairing_callerThread_x_int_function_result_physicalSlot_x(
    int parameter_pairing_callerThread_x_int_value_input_index_x) {
    return parameter_pairing_callerThread_x_int_value_input_index_x > 12
               ? parameter_pairing_callerThread_x_int_value_input_index_x - 12
               : parameter_pairing_callerThread_x_int_value_input_index_x;
}

int external_pairing_callerThread_x_int_function_result_scanTarget_x(
    int parameter_pairing_callerThread_x_int_value_input_pass_x,
    int parameter_pairing_callerThread_x_int_value_input_physical_x) {
    int local_pairing_callerThread_x_int_value_index_index_x =
        logical_slot(parameter_pairing_callerThread_x_int_value_input_pass_x,
                     parameter_pairing_callerThread_x_int_value_input_physical_x);
    return expected(local_pairing_callerThread_x_int_value_index_index_x) < 0
               ? -1
               : local_pairing_callerThread_x_int_value_index_index_x;
}

// Bits 0..1 identify photos needing a retake, 2 indicates two trays, 3
// hides a pending tray, 4 advances to it, and 5 means binding is complete.
int external_pairing_callerThread_x_int_function_result_reviewState_x(
    int parameter_pairing_callerThread_x_int_value_input_verifying_x,
    int parameter_pairing_callerThread_x_int_value_input_correcting_x,
    int parameter_pairing_callerThread_x_int_value_input_firstPhoto_x,
    int parameter_pairing_callerThread_x_int_value_input_secondPhoto_x) {
    int local_pairing_callerThread_x_int_value_state_flags_x = 0;
    for (int local_pairing_callerThread_x_int_value_index_index_x = 0;
         local_pairing_callerThread_x_int_value_index_index_x <= 18;
         ++local_pairing_callerThread_x_int_value_index_index_x) {
        if (local_pairing_callerThread_x_int_value_index_index_x > 12 &&
            expected(local_pairing_callerThread_x_int_value_index_index_x) >= 0)
            local_pairing_callerThread_x_int_value_state_flags_x |= 4;
        if (!parameter_pairing_callerThread_x_int_value_input_correcting_x &&
            status(local_pairing_callerThread_x_int_value_index_index_x) > OPTIONAL) {
            if (local_pairing_callerThread_x_int_value_index_index_x > 12) {
                if (parameter_pairing_callerThread_x_int_value_input_secondPhoto_x)
                    local_pairing_callerThread_x_int_value_state_flags_x |= 2;
            } else if (parameter_pairing_callerThread_x_int_value_input_firstPhoto_x)
                local_pairing_callerThread_x_int_value_state_flags_x |= 1;
        }
    }
    if ((local_pairing_callerThread_x_int_value_state_flags_x & 4) &&
        parameter_pairing_callerThread_x_int_value_input_verifying_x &&
        !parameter_pairing_callerThread_x_int_value_input_secondPhoto_x) {
        local_pairing_callerThread_x_int_value_state_flags_x |= 8;
        if (!(local_pairing_callerThread_x_int_value_state_flags_x & 3))
            local_pairing_callerThread_x_int_value_state_flags_x |= 16;
    }
    if (complete() > 0)
        local_pairing_callerThread_x_int_value_state_flags_x |= 32;
    return local_pairing_callerThread_x_int_value_state_flags_x;
}

int external_pairing_callerThread_x_int_function_result_choosePass_x(
    int parameter_pairing_callerThread_x_int_value_input_requested_x,
    int parameter_pairing_callerThread_x_int_value_input_current_x,
    int parameter_pairing_callerThread_x_int_value_input_ready_x,
    int parameter_pairing_callerThread_x_int_value_input_retakes_x) {
    if (parameter_pairing_callerThread_x_int_value_input_requested_x >= 0)
        return parameter_pairing_callerThread_x_int_value_input_requested_x;
    if (parameter_pairing_callerThread_x_int_value_input_ready_x &&
        parameter_pairing_callerThread_x_int_value_input_retakes_x &&
        !(parameter_pairing_callerThread_x_int_value_input_retakes_x &
          (parameter_pairing_callerThread_x_int_value_input_current_x ? 2 : 1)))
        return (parameter_pairing_callerThread_x_int_value_input_retakes_x & 1) ? 0 : 1;
    return parameter_pairing_callerThread_x_int_value_input_current_x;
}

int external_pairing_callerThread_x_int_function_result_validateDraft_x(
    int parameter_pairing_callerThread_x_int_value_input_scanning_x,
    int parameter_pairing_callerThread_x_int_value_input_project_x,
    int parameter_pairing_callerThread_x_int_value_input_room_x,
    int parameter_pairing_callerThread_x_int_value_input_cabinet_x,
    int parameter_pairing_callerThread_x_int_value_input_registered_x,
    int parameter_pairing_callerThread_x_int_value_input_enabled_x,
    int parameter_pairing_callerThread_x_int_value_input_multiple_x) {
    if (!parameter_pairing_callerThread_x_int_value_input_scanning_x &&
        !(parameter_pairing_callerThread_x_int_value_input_cabinet_x &&
          parameter_pairing_callerThread_x_int_value_input_project_x &&
          parameter_pairing_callerThread_x_int_value_input_room_x))
        return 1;
    if (parameter_pairing_callerThread_x_int_value_input_registered_x)
        return 2;
    if (!parameter_pairing_callerThread_x_int_value_input_enabled_x &&
        !parameter_pairing_callerThread_x_int_value_input_multiple_x)
        return 3;
    return 0;
}

// A new validation sequence starts at point ordinal zero. Only successful
// internal_pairing_callerThread_owned_double_array18_state_address_x are appended. There are at most 18 active temperature
// points.
static double internal_pairing_callerThread_owned_double_array18_state_address_x[18];

int external_pairing_callerThread_x_int_function_result_appendAddress_x(
    unsigned parameter_pairing_callerThread_x_unsignedInt_value_input_ordinal_x,
    double parameter_pairing_callerThread_x_double_value_input_address_x) {
    if (parameter_pairing_callerThread_x_unsignedInt_value_input_ordinal_x >= 18 ||
        !internal_pairing_callerThread_x_int_function_result_safeInteger_x(
            parameter_pairing_callerThread_x_double_value_input_address_x))
        return 0;
    for (unsigned local_pairing_callerThread_x_unsignedInt_value_index_index_x = 0;
         local_pairing_callerThread_x_unsignedInt_value_index_index_x <
         parameter_pairing_callerThread_x_unsignedInt_value_input_ordinal_x;
         ++local_pairing_callerThread_x_unsignedInt_value_index_index_x)
        if (internal_pairing_callerThread_owned_double_array18_state_address_x
                [local_pairing_callerThread_x_unsignedInt_value_index_index_x] ==
            parameter_pairing_callerThread_x_double_value_input_address_x)
            return 0;
    internal_pairing_callerThread_owned_double_array18_state_address_x
        [parameter_pairing_callerThread_x_unsignedInt_value_input_ordinal_x] =
            parameter_pairing_callerThread_x_double_value_input_address_x;
    return 1;
}

int external_pairing_callerThread_x_int_function_result_validField_x(
    int parameter_pairing_callerThread_x_int_value_input_present_x,
    double parameter_pairing_callerThread_x_double_value_input_value_x) {
    return parameter_pairing_callerThread_x_int_value_input_present_x &&
           internal_pairing_callerThread_x_int_function_result_safeInteger_x(
               parameter_pairing_callerThread_x_double_value_input_value_x);
}

int external_pairing_callerThread_x_int_function_result_validTemperature_x(
    int parameter_pairing_callerThread_x_int_value_input_index_x,
    int parameter_pairing_callerThread_x_int_value_input_present_x,
    double parameter_pairing_callerThread_x_double_value_input_warning_x,
    double parameter_pairing_callerThread_x_double_value_input_alarm_x) {
    return !parameter_pairing_callerThread_x_int_value_input_index_x ||
           (parameter_pairing_callerThread_x_int_value_input_present_x &&
            isfinite(parameter_pairing_callerThread_x_double_value_input_warning_x) &&
            isfinite(parameter_pairing_callerThread_x_double_value_input_alarm_x));
}

// 0 retain, 1 apply manual type, 2 reset it after an identity edit.
int external_pairing_callerThread_x_int_function_result_editPoint_x(
    int parameter_pairing_callerThread_x_int_value_input_sameCode_x,
    int parameter_pairing_callerThread_x_int_value_input_sameType_x) {
    if (!parameter_pairing_callerThread_x_int_value_input_sameCode_x)
        return 2;
    return parameter_pairing_callerThread_x_int_value_input_sameType_x ? 0 : 1;
}

// 0 keep draft, 1 start second tray, 2 insert, 3 replace revision.
int external_pairing_callerThread_x_int_function_result_advanceDraft_x(
    int parameter_pairing_callerThread_x_int_value_input_next_x,
    int parameter_pairing_callerThread_x_int_value_input_completeBinding_x,
    int parameter_pairing_callerThread_x_int_value_input_valid_x,
    int parameter_pairing_callerThread_x_int_value_input_correcting_x) {
    if (parameter_pairing_callerThread_x_int_value_input_next_x)
        return 1;
    if (!parameter_pairing_callerThread_x_int_value_input_completeBinding_x ||
        !parameter_pairing_callerThread_x_int_value_input_valid_x)
        return 0;
    return parameter_pairing_callerThread_x_int_value_input_correcting_x ? 3 : 2;
}

// Kind 0 unknown, 1 tray, 2 cabinet, 3 close-up. Legacy requests without
// a snapshot may only populate a completely empty tray.
int external_pairing_callerThread_x_int_function_result_sameRequest_x(
    int parameter_pairing_callerThread_x_int_value_input_kind_x,
    int parameter_pairing_callerThread_x_int_value_input_sameDestination_x,
    int parameter_pairing_callerThread_x_int_value_input_hasSnapshot_x,
    int parameter_pairing_callerThread_x_int_value_input_sameSnapshot_x,
    int parameter_pairing_callerThread_x_int_value_input_photos_x,
    int parameter_pairing_callerThread_x_int_value_input_points_x) {
    if (!parameter_pairing_callerThread_x_int_value_input_kind_x ||
        !parameter_pairing_callerThread_x_int_value_input_sameDestination_x)
        return 0;
    if (parameter_pairing_callerThread_x_int_value_input_hasSnapshot_x)
        return parameter_pairing_callerThread_x_int_value_input_sameSnapshot_x;
    return parameter_pairing_callerThread_x_int_value_input_kind_x == 1 &&
           !parameter_pairing_callerThread_x_int_value_input_photos_x &&
           !parameter_pairing_callerThread_x_int_value_input_points_x;
}

int external_pairing_callerThread_x_int_function_result_retryRequest_x(
    int parameter_pairing_callerThread_x_int_value_input_same_x,
    int parameter_pairing_callerThread_x_int_value_input_registered_x,
    int parameter_pairing_callerThread_x_int_value_input_closeUp_x,
    int parameter_pairing_callerThread_x_int_value_input_enabled_x) {
    return parameter_pairing_callerThread_x_int_value_input_same_x &&
           !parameter_pairing_callerThread_x_int_value_input_registered_x &&
           (!parameter_pairing_callerThread_x_int_value_input_closeUp_x ||
            parameter_pairing_callerThread_x_int_value_input_enabled_x);
}

// Result codes are mapped to localized captions by the presentation layer.
int external_pairing_callerThread_x_int_function_result_scanIssue_x(
    int parameter_pairing_callerThread_x_int_value_input_result_x,
    unsigned parameter_pairing_callerThread_x_unsignedInt_value_input_mask_x,
    int parameter_pairing_callerThread_x_int_value_input_corners_x,
    int parameter_pairing_callerThread_x_int_value_input_issue_x,
    int parameter_pairing_callerThread_x_int_value_input_code_x,
    int parameter_pairing_callerThread_x_int_value_input_multiple_x) {
    if (parameter_pairing_callerThread_x_int_value_input_result_x == 1 ||
        parameter_pairing_callerThread_x_int_value_input_result_x == -1) {
        int local_pairing_callerThread_x_int_value_count_count_x = 0;
        for (unsigned local_pairing_callerThread_x_unsignedInt_value_index_index_x = 0;
             local_pairing_callerThread_x_unsignedInt_value_index_index_x < 4;
             ++local_pairing_callerThread_x_unsignedInt_value_index_index_x)
            local_pairing_callerThread_x_int_value_count_count_x +=
                (parameter_pairing_callerThread_x_unsignedInt_value_input_mask_x >>
                 local_pairing_callerThread_x_unsignedInt_value_index_index_x) &
                1;
        return parameter_pairing_callerThread_x_int_value_input_result_x == 1 &&
                       local_pairing_callerThread_x_int_value_count_count_x >= 3 &&
                       parameter_pairing_callerThread_x_int_value_input_corners_x ==
                           local_pairing_callerThread_x_int_value_count_count_x
                   ? 0
                   : 1;
    }
    if (parameter_pairing_callerThread_x_int_value_input_result_x == -2) {
        if (parameter_pairing_callerThread_x_int_value_input_issue_x >= 0)
            return 2;
        if (parameter_pairing_callerThread_x_int_value_input_issue_x == -4)
            return 3;
        return parameter_pairing_callerThread_x_int_value_input_issue_x == -3 ? 4 : 5;
    }
    if (parameter_pairing_callerThread_x_int_value_input_result_x == -3)
        return 6;
    if (parameter_pairing_callerThread_x_int_value_input_multiple_x)
        return 7;
    return parameter_pairing_callerThread_x_int_value_input_code_x ? 0 : 8;
}

int external_pairing_callerThread_x_int_function_result_liveAction_x(
    int parameter_pairing_callerThread_x_int_value_input_state_x,
    int parameter_pairing_callerThread_x_int_value_input_repeated_x) {
    if (parameter_pairing_callerThread_x_int_value_input_state_x == UNVERIFIED)
        return 1;
    return parameter_pairing_callerThread_x_int_value_input_state_x == ACCEPT &&
                   parameter_pairing_callerThread_x_int_value_input_repeated_x
               ? 2
               : 0;
}

// Input overrides belong only to unsnapped, fully identified cabinets.
// 0 leave unchanged, 1 remove redundant overrides, 2 store differences.
int external_pairing_callerThread_x_int_function_result_inputAction_x(
    int parameter_pairing_callerThread_x_int_value_input_project_x,
    int parameter_pairing_callerThread_x_int_value_input_room_x,
    int parameter_pairing_callerThread_x_int_value_input_cabinet_x,
    int parameter_pairing_callerThread_x_int_value_input_photos_x,
    int parameter_pairing_callerThread_x_int_value_input_known_x,
    int parameter_pairing_callerThread_x_int_value_input_changed_x) {
    if (!parameter_pairing_callerThread_x_int_value_input_project_x ||
        !parameter_pairing_callerThread_x_int_value_input_room_x ||
        !parameter_pairing_callerThread_x_int_value_input_cabinet_x ||
        parameter_pairing_callerThread_x_int_value_input_photos_x)
        return 0;
    return parameter_pairing_callerThread_x_int_value_input_known_x &&
                   !parameter_pairing_callerThread_x_int_value_input_changed_x
               ? 1
               : 2;
}

// A committed room voltage takes precedence over the import. The built-in
// directory supplies defaults only where no imported source supplies one.
int external_pairing_callerThread_x_int_function_result_voltageSource_x(
    int parameter_pairing_callerThread_x_int_value_input_ledger_x,
    int parameter_pairing_callerThread_x_int_value_input_cabinetImport_x,
    int parameter_pairing_callerThread_x_int_value_input_roomImport_x,
    int parameter_pairing_callerThread_x_int_value_input_directory_x) {
    if (parameter_pairing_callerThread_x_int_value_input_ledger_x)
        return 0;
    if (parameter_pairing_callerThread_x_int_value_input_cabinetImport_x)
        return 1;
    if (parameter_pairing_callerThread_x_int_value_input_roomImport_x)
        return 2;
    return parameter_pairing_callerThread_x_int_value_input_directory_x ? 3 : 4;
}

int external_pairing_callerThread_x_int_function_result_configurePoint_x(
    int parameter_pairing_callerThread_x_int_value_input_index_x,
    int parameter_pairing_callerThread_x_int_value_input_customized_x,
    int parameter_pairing_callerThread_x_int_value_input_configured_x,
    int parameter_pairing_callerThread_x_int_value_input_fallback_x) {
    if (parameter_pairing_callerThread_x_int_value_input_index_x > 0)
        set_target(parameter_pairing_callerThread_x_int_value_input_index_x,
                   parameter_pairing_callerThread_x_int_value_input_customized_x
                       ? parameter_pairing_callerThread_x_int_value_input_configured_x
                       : parameter_pairing_callerThread_x_int_value_input_fallback_x);
    return expected(parameter_pairing_callerThread_x_int_value_input_index_x);
}

void external_pairing_callerThread_x_void_function_result_assignPoint_x(
    int parameter_pairing_callerThread_x_int_value_input_index_x,
    int parameter_pairing_callerThread_x_int_value_input_manual_x,
    int parameter_pairing_callerThread_x_int_value_input_parsed_x,
    int parameter_pairing_callerThread_x_int_value_input_multiple_x) {
    assign(parameter_pairing_callerThread_x_int_value_input_index_x,
           parameter_pairing_callerThread_x_int_value_input_manual_x,
           parameter_pairing_callerThread_x_int_value_input_parsed_x);
    if (parameter_pairing_callerThread_x_int_value_input_multiple_x)
        mark_multiple(parameter_pairing_callerThread_x_int_value_input_index_x);
}

int external_pairing_callerThread_x_int_function_result_retakeRequest_x(
    int parameter_pairing_callerThread_x_int_value_input_tray_x,
    int parameter_pairing_callerThread_x_int_value_input_same_x,
    int parameter_pairing_callerThread_x_int_value_input_registered_x,
    int parameter_pairing_callerThread_x_int_value_input_photo_x,
    int parameter_pairing_callerThread_x_int_value_input_unresolved_x) {
    return parameter_pairing_callerThread_x_int_value_input_tray_x &&
           parameter_pairing_callerThread_x_int_value_input_same_x &&
           !parameter_pairing_callerThread_x_int_value_input_registered_x &&
           (!parameter_pairing_callerThread_x_int_value_input_photo_x ||
            parameter_pairing_callerThread_x_int_value_input_unresolved_x);
}

int external_pairing_callerThread_x_int_function_result_scanDestination_x(
    int parameter_pairing_callerThread_x_int_value_input_closeUp_x,
    int parameter_pairing_callerThread_x_int_value_input_marker_x,
    int parameter_pairing_callerThread_x_int_value_input_single_x,
    int parameter_pairing_callerThread_x_int_value_input_conflict_x,
    int parameter_pairing_callerThread_x_int_value_input_payload_x,
    int parameter_pairing_callerThread_x_int_value_input_cabinet_x) {
    if (parameter_pairing_callerThread_x_int_value_input_closeUp_x)
        return parameter_pairing_callerThread_x_int_value_input_marker_x ? -1 : 1;
    if (parameter_pairing_callerThread_x_int_value_input_single_x)
        return 0;
    if (parameter_pairing_callerThread_x_int_value_input_conflict_x)
        return -2;
    if (!parameter_pairing_callerThread_x_int_value_input_payload_x)
        return parameter_pairing_callerThread_x_int_value_input_cabinet_x ? 1 : -3;
    return 0;
}

int external_pairing_callerThread_x_int_function_result_trayLock_x(
    int parameter_pairing_callerThread_x_int_value_input_registered_x,
    int parameter_pairing_callerThread_x_int_value_input_paused_x) {
    if (parameter_pairing_callerThread_x_int_value_input_registered_x)
        return 1;
    return parameter_pairing_callerThread_x_int_value_input_paused_x ? 2 : 0;
}
