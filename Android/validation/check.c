#include "../engine/binding.h"
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
uint8_t *vision_wrk_prepare_photoStripe_bor_px(unsigned, unsigned);
void vision_wrk_release_photo(void);
int vision_wrk_append_photoRow(unsigned), vision_wrk_calculate_focusScore(void),
    vision_wrk_locate_marker(void), vision_wrk_get_ambiguityStatus(void);
int vision_wrk_process_markerPass(unsigned), vision_wrk_process_singleCodePass(unsigned);
const char *vision_wrk_read_slot_bor_byte(int, double, double, double, double),
    *vision_wrk_read_singleCode_bor_byte(void);
void pairing_mark_multipleCode(int), pairing_reset_deviceList(void), pairing_assign_device(int, int, int),
    pairing_swap_slot(int, int);
int pairing_get_pairedDeviceCount_elem(void), pairing_get_inputCapacity_byte(void),
    pairing_set_targetType(int, int), pairing_get_expectedType(int), pairing_get_actualType(int),
    pairing_get_slotStatus(int), pairing_get_warningTemperature_degC(int),
    pairing_get_alarmTemperature_degC(int);
char *pairing_get_inputBuffer_bor_byte(void);
int tray_wrk_set_marker(int, double, double), vision_wrk_get_cornerIssue(void);
unsigned vision_wrk_get_cornerMask_bit(void);
const char *pairing_get_deviceIdentifier_bor_byte(int), *pairing_get_originalCode_bor_byte(int);

static void assign_code(int slotIndex_elem, const char *bor_rawCode_byte, int deviceType) {
    assert(strlen(bor_rawCode_byte) < (unsigned)pairing_get_inputCapacity_byte());
    strcpy(pairing_get_inputBuffer_bor_byte(), bor_rawCode_byte);
    pairing_assign_device(slotIndex_elem, deviceType, -1);
}
static void validate_plan(void) {
    assert(!binding_get_cornerBit_bit(-1) && !binding_get_cornerBit_bit(4) &&
           binding_get_cornerBit_bit(3) == 8);
    for (int observationMask_bit = 0; observationMask_bit < 16; observationMask_bit++)
        assert(!binding_is_distinctObservation(observationMask_bit & 1, observationMask_bit & 2,
                                               observationMask_bit & 4, observationMask_bit & 8) ==
               (!(observationMask_bit & 1) || observationMask_bit == 13));
    assert(binding_get_logicalSlot_elem(-1, 1) < 0 && binding_get_logicalSlot_elem(0, 13) < 0);
    for (int trayPassIndex_elem = 0; trayPassIndex_elem < 2; trayPassIndex_elem++)
        for (int slotIndex_elem = 1; slotIndex_elem <= 12; slotIndex_elem++)
            assert(binding_get_logicalSlot_elem(trayPassIndex_elem, slotIndex_elem) ==
                   (trayPassIndex_elem ? (slotIndex_elem && slotIndex_elem <= 6 ? slotIndex_elem + 12 : -1)
                                       : slotIndex_elem));
    for (int slotIndex_elem = -1; slotIndex_elem <= 19; slotIndex_elem++)
        for (int deviceType = -1; deviceType <= 5; deviceType++)
            assert(binding_get_targetType(slotIndex_elem, deviceType) ==
                   (!slotIndex_elem ? 5
                    : slotIndex_elem > 0 && slotIndex_elem <= 18 && deviceType > 0 && deviceType < 5
                        ? deviceType
                        : -1));
    assert(binding_is_validRegion(2, 4096) && binding_is_validRegion(4096, 2));
    assert(!binding_is_validRegion(1, 4096) && !binding_is_validRegion(4096, 1) &&
           !binding_is_validRegion(4097, 2) && !binding_is_validRegion(2, 4097));
    assert(!binding_is_validStripe(1, 2, 0));
    assert(!*pairing_get_deviceIdentifier_bor_byte(-1) && !*pairing_get_originalCode_bor_byte(19));
    assert(!pairing_get_actualType(19) && pairing_get_slotStatus(19) == binding_disabled &&
           pairing_get_expectedType(19) == binding_disabled);
    pairing_reset_deviceList();
    assert(!pairing_get_pairedDeviceCount_elem());
    for (int slotIndex_elem = 1; slotIndex_elem <= 6; slotIndex_elem++)
        assert(pairing_set_targetType(slotIndex_elem, 1));
    for (int slotIndex_elem = 1; slotIndex_elem <= 6; slotIndex_elem++)
        assert(pairing_get_warningTemperature_degC(slotIndex_elem) + 15 ==
               pairing_get_alarmTemperature_degC(slotIndex_elem));
    assert(pairing_set_targetType(7, 2) && pairing_get_warningTemperature_degC(7) == 65 &&
           pairing_set_targetType(7, 0));
    assert(!tray_wrk_set_marker(4, 0, 0) && !tray_wrk_set_marker(0, 0, 0));
    strcpy(pairing_get_inputBuffer_bor_byte(), "GW");
    assert(!tray_wrk_set_marker(0, NAN, 0) && !tray_wrk_set_marker(0, 0, NAN));
    strcpy(pairing_get_inputBuffer_bor_byte(), "Vendor_007");
    pairing_assign_device(1, 0, 1);
    assert(pairing_get_slotStatus(1) == binding_accepted);
    pairing_assign_device(1, 0, 6);
    assert(pairing_get_slotStatus(1) == binding_invalidFormat);
    pairing_assign_device(1, 0, 0);
    assert(pairing_get_slotStatus(1) == binding_unverifiedType);
    pairing_assign_device(-1, 1, -1);
    pairing_swap_slot(0, 19);
    pairing_swap_slot(-1, 2);
    assert(!pairing_set_targetType(0, 1) && !pairing_set_targetType(19, 2) &&
           !pairing_set_targetType(1, -1) && !pairing_set_targetType(1, 5));
    assert(pairing_set_targetType(1, 4) && pairing_get_slotStatus(0) == binding_optional);
    assert(binding_get_pairingDecision(3, -1, 1, 1, 1) == binding_disabled);
    assign_code(1, "0123456789aBCDeF", 0);
    assert(pairing_get_slotStatus(1) == binding_unverifiedType);
    assign_code(1, "0123456789abcdef", 4);
    assert(pairing_get_slotStatus(1) == binding_accepted);
    assign_code(2, "{\"id\":\"A5678900\",\"type\":\"S1\",\"v\":1}", 0);
    assert(pairing_get_slotStatus(2) == binding_accepted);
    assign_code(3, "https://a/?foo&sn=b2345678&device_type=S1#part", 0);
    assert(pairing_get_slotStatus(3) == binding_accepted);
    assign_code(4, "YT|S2|A5678900|ab", 0);
    assert(pairing_get_slotStatus(4) == binding_duplicateCode &&
           pairing_get_slotStatus(2) == binding_duplicateCode && !pairing_get_pairedDeviceCount_elem());
    assert(pairing_set_targetType(4, 2) && pairing_get_slotStatus(4) == binding_duplicateCode &&
           pairing_get_slotStatus(2) == binding_duplicateCode);
    assign_code(4, "YT|S1|A5678900", 0);
    assert(pairing_set_targetType(4, 1) && pairing_get_slotStatus(4) == binding_duplicateCode &&
           pairing_get_slotStatus(2) == binding_duplicateCode);
    pairing_swap_slot(2, 4);
    assert(!strcmp(pairing_get_originalCode_bor_byte(2), "YT|S1|A5678900") &&
           !strcmp(pairing_get_deviceIdentifier_bor_byte(4), "A5678900"));
    assign_code(0, "YT|GW|20260088|3A", 0);
    assert(pairing_get_slotStatus(0) == binding_accepted);
    assign_code(0, "", 0);
    assert(pairing_get_slotStatus(0) == binding_optional);
    pairing_mark_multipleCode(0);
    assert(pairing_get_slotStatus(0) == binding_multipleCode && !pairing_get_pairedDeviceCount_elem());
    pairing_mark_multipleCode(22);
    assign_code(0, "", 0);
    assert(pairing_get_slotStatus(0) == binding_optional);
    assign_code(1, "https://a?id=ABCDEFG%48&type=S4", 0);
    assert(!strcmp(pairing_get_deviceIdentifier_bor_byte(1), "ABCDEFGH"));
    assign_code(1, "{ \"id\": 12345 , \"type\": \"S4\" }", 0);
    assert(!strcmp(pairing_get_deviceIdentifier_bor_byte(1), "12345"));
    assign_code(2, "YT|S1|AB720", 0);
    assert(!strcmp(pairing_get_originalCode_bor_byte(2), "YT|S1|AB720"));
    assign_code(5, "{\"device_id\":\"2\",\"device_type\":\"S1\"}", 0);
    assign_code(6, "https://e?type=s1&id=555", 0);
    assert(pairing_get_pairedDeviceCount_elem() == 6);
    const char *own_invalidCode_byte[] = {"{\"id\":false}",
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
    for (unsigned invalidCodeIndex_elem = 0;
         invalidCodeIndex_elem < sizeof own_invalidCode_byte / sizeof *own_invalidCode_byte;
         invalidCodeIndex_elem++) {
        assign_code(1, own_invalidCode_byte[invalidCodeIndex_elem], 0);
        assert(pairing_get_slotStatus(1) == binding_invalidFormat);
    }
}
static const char *read_region_bor_byte(int slotIndex_elem) {
    return vision_wrk_read_slot_bor_byte(slotIndex_elem, 73 + 142 * ((slotIndex_elem - 1) % 3),
                                         85 + 114 * ((slotIndex_elem - 1) / 3), 122, 94);
}
static void set_marker(void) {
    const char *own_cornerName_byte[] = {"TL", "TR", "BR", "BL"};
    for (int cornerIndex_elem = 0; cornerIndex_elem < 4; cornerIndex_elem++) {
        sprintf(pairing_get_inputBuffer_bor_byte(), "MOLD|12P_V1|%s", own_cornerName_byte[cornerIndex_elem]);
        assert(tray_wrk_set_marker(cornerIndex_elem,
                                   cornerIndex_elem == 0 || cornerIndex_elem == 3 ? 21 : 409,
                                   cornerIndex_elem < 2 ? 21 : 491));
    }
}
int main(int argumentCount_elem, char **bor_argument_byte) {
    validate_plan();
    set_marker();
    assert(!vision_wrk_prepare_photoStripe_bor_px(0, 100) && !vision_wrk_prepare_photoStripe_bor_px(100, 0) &&
           !vision_wrk_prepare_photoStripe_bor_px(0xffffffff, 3) &&
           !vision_wrk_prepare_photoStripe_bor_px(99999999, 1));
    assert(!vision_wrk_read_singleCode_bor_byte() && !read_region_bor_byte(1) &&
           vision_wrk_locate_marker() < 0 && !vision_wrk_calculate_focusScore() &&
           !vision_wrk_append_photoRow(0));
    assert(vision_wrk_prepare_photoStripe_bor_px(1, 1) && !vision_wrk_append_photoRow(129) &&
           !vision_wrk_append_photoRow(2) && !vision_wrk_calculate_focusScore() &&
           !vision_wrk_read_singleCode_bor_byte() && vision_wrk_locate_marker() < 0);
    assert(vision_wrk_append_photoRow(1) && !vision_wrk_calculate_focusScore() &&
           !vision_wrk_read_singleCode_bor_byte() && vision_wrk_locate_marker() < 0);
    assert(vision_wrk_process_singleCodePass(3) < 0 && vision_wrk_process_markerPass(14) < 0);
    vision_wrk_release_photo();
    for (int argumentIndex_elem = 1; argumentIndex_elem < argumentCount_elem; argumentIndex_elem++) {
        FILE *own_imageFile = fopen(bor_argument_byte[argumentIndex_elem], "rb");
        assert(own_imageFile);
        unsigned width_px, height_px;
        assert(fread(&width_px, 4, 1, own_imageFile) && fread(&height_px, 4, 1, own_imageFile));
        uint8_t *bor_pixelBuffer_byte = vision_wrk_prepare_photoStripe_bor_px(width_px, height_px);
        assert(bor_pixelBuffer_byte);
        for (unsigned sourceRowIndex_row = 0; sourceRowIndex_row < height_px; sourceRowIndex_row += 128) {
            unsigned loadedRowCount_row =
                height_px - sourceRowIndex_row > 128 ? 128 : height_px - sourceRowIndex_row;
            assert(fread(bor_pixelBuffer_byte, 1, loadedRowCount_row * width_px, own_imageFile) ==
                   width_px * loadedRowCount_row);
            for (unsigned pixelIndex_px = loadedRowCount_row * width_px; pixelIndex_px--;) {
                bor_pixelBuffer_byte[4 * pixelIndex_px + 2] = bor_pixelBuffer_byte[4 * pixelIndex_px + 1] =
                    bor_pixelBuffer_byte[4 * pixelIndex_px] = bor_pixelBuffer_byte[pixelIndex_px];
            }
            assert(vision_wrk_append_photoRow(loadedRowCount_row));
        }
        fclose(own_imageFile);
        int sharpness = vision_wrk_calculate_focusScore();
        if (strstr(bor_argument_byte[argumentIndex_elem], "tagonly.gray"))
            assert(!*vision_wrk_read_singleCode_bor_byte());
        else if (strstr(bor_argument_byte[argumentIndex_elem], "two.gray") ||
                 strstr(bor_argument_byte[argumentIndex_elem], "low-one.gray") ||
                 strstr(bor_argument_byte[argumentIndex_elem], "normal-one.gray"))
            assert(!*vision_wrk_read_singleCode_bor_byte() && vision_wrk_get_ambiguityStatus());
        else if (strstr(bor_argument_byte[argumentIndex_elem], "one.gray"))
            assert(*vision_wrk_read_singleCode_bor_byte() && !vision_wrk_get_ambiguityStatus());
        else if (strstr(bor_argument_byte[argumentIndex_elem], "url.gray")) {
            pairing_reset_deviceList();
            assert(pairing_set_targetType(1, 1));
            assign_code(1, vision_wrk_read_singleCode_bor_byte(), 0);
            assert(!vision_wrk_get_ambiguityStatus() && pairing_get_slotStatus(1) == binding_accepted &&
                   !strcmp(pairing_get_deviceIdentifier_bor_byte(1), "ABCDEF2600123456789"));
        } else if (strstr(bor_argument_byte[argumentIndex_elem], "extra_corner.gray") ||
                   strstr(bor_argument_byte[argumentIndex_elem], "bad.gray") ||
                   strstr(bor_argument_byte[argumentIndex_elem], "blank.gray") ||
                   strstr(bor_argument_byte[argumentIndex_elem], "mirror.gray"))
            assert(vision_wrk_locate_marker() < 0);
        else {
            assert(sharpness > 0 && vision_wrk_locate_marker() == 1 &&
                   vision_wrk_get_cornerMask_bit() ==
                       (strstr(bor_argument_byte[argumentIndex_elem], "clipped.gray") ? 14u : 15u) &&
                   vision_wrk_get_cornerIssue() == -1);
            pairing_reset_deviceList();
            for (int slotIndex_elem = 1; slotIndex_elem <= 12; slotIndex_elem++)
                assert(pairing_set_targetType(slotIndex_elem, slotIndex_elem <= 6   ? 1
                                                              : slotIndex_elem <= 9 ? 2
                                                                                    : 3));
            assert(!read_region_bor_byte(-1) && !read_region_bor_byte(13));
            assert(!vision_wrk_read_slot_bor_byte(1, 73, 85, 0, 45) &&
                   !vision_wrk_read_slot_bor_byte(1, 73, 85, 66, 0));
            assert(!vision_wrk_read_slot_bor_byte(1, 73, 85, INFINITY, 45) &&
                   !vision_wrk_read_slot_bor_byte(1, 73, 85, 66, INFINITY));
            assert(!vision_wrk_read_slot_bor_byte(1, 73, 85, 1.79e308, 45));
            for (int slotIndex_elem = 1; slotIndex_elem <= 12; slotIndex_elem++) {
                assign_code(slotIndex_elem, read_region_bor_byte(slotIndex_elem), 0);
                if (vision_wrk_get_ambiguityStatus())
                    pairing_mark_multipleCode(slotIndex_elem);
            }
            /* Imported geometry can extend beyond a cropped photo or use a different
               mold version. Never borrow an edge pixel or silently accept the tag. */
            if (strstr(bor_argument_byte[argumentIndex_elem], "base.gray")) {
                assert(!vision_wrk_read_slot_bor_byte(1, 73, 85, 0.01, 45));
                assert(!*vision_wrk_read_slot_bor_byte(1, -20, -30, 10, 10));
                assert(!*vision_wrk_read_slot_bor_byte(1, 460, 540, 10, 10));
                assert(!*vision_wrk_read_slot_bor_byte(1, 130, -30, 10, 10));
                assert(!*vision_wrk_read_slot_bor_byte(1, 215, 540, 10, 10));
                strcpy(pairing_get_inputBuffer_bor_byte(), "MOLD|12P_V2|TL");
                assert(tray_wrk_set_marker(0, 21, 21) && vision_wrk_locate_marker() == -2 &&
                       vision_wrk_get_cornerIssue() == -2);
                strcpy(pairing_get_inputBuffer_bor_byte(), "MOLD|12P_V1|TL");
                assert(tray_wrk_set_marker(0, 409, 21) && vision_wrk_locate_marker() == -2 &&
                       vision_wrk_get_cornerIssue() == -3);
                set_marker();
            }
            if (strstr(bor_argument_byte[argumentIndex_elem], "double.gray"))
                assert(pairing_get_slotStatus(1) == binding_multipleCode);
            if (strstr(bor_argument_byte[argumentIndex_elem], "outside.gray"))
                assert(pairing_get_slotStatus(1) == binding_missingCode);
            if (strstr(bor_argument_byte[argumentIndex_elem], "two_scale.gray") ||
                strstr(bor_argument_byte[argumentIndex_elem], "mixed.gray") ||
                strstr(bor_argument_byte[argumentIndex_elem], "low.gray"))
                assert(pairing_get_slotStatus(1) == binding_multipleCode);
            if (strstr(bor_argument_byte[argumentIndex_elem], "mixed.gray"))
                assert(pairing_get_slotStatus(2) == binding_multipleCode);
            assert(pairing_get_pairedDeviceCount_elem() ==
                   (strstr(bor_argument_byte[argumentIndex_elem], "gap.gray") ||
                            strstr(bor_argument_byte[argumentIndex_elem], "double.gray") ||
                            strstr(bor_argument_byte[argumentIndex_elem], "outside.gray") ||
                            strstr(bor_argument_byte[argumentIndex_elem], "two_scale.gray") ||
                            strstr(bor_argument_byte[argumentIndex_elem], "mixed.gray") ||
                            strstr(bor_argument_byte[argumentIndex_elem], "low.gray")
                        ? 0
                        : 12));
        }
        vision_wrk_release_photo();
    }
    return 0;
}
