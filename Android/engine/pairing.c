#include "binding.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

extern int pairing_get_expectedType(int);
extern int pairing_get_slotStatus(int);
extern int pairing_get_pairedDeviceCount_elem(void);
extern int pairing_set_targetType(int, int);
extern void pairing_assign_device(int, int, int);
extern void pairing_mark_multipleCode(int);

// UTF-8 scratch belongs to this instance. The host writes exactly the requested
// byte count before parsing. A new reservation invalidates the previous view.
// Failure leaves the old allocation intact. No decoded slice escapes the call.
static unsigned char *own_payload_byte;
static uint32_t payloadCapacity_byte;

unsigned char *pairing_reserve_payload_bor_byte(uint32_t length_byte) {
    if (length_byte > payloadCapacity_byte) {
        unsigned char *own_replacement_byte = realloc(own_payload_byte, length_byte);
        if (!own_replacement_byte)
            return NULL;
        own_payload_byte = own_replacement_byte;
        payloadCapacity_byte = length_byte;
    }
    return own_payload_byte;
}

// 0 is bare text, -1 is an invalid reserved prefix. A single scan accepts
// either version followed by a corner in {TL, TR, BR, BL}.
int pairing_get_markerVersion(uint32_t length_byte) {
    if (length_byte > payloadCapacity_byte || length_byte < 3 || own_payload_byte[0] != 'V')
        return 0;
    uint32_t cursorIndex_byte = 1;
    while (cursorIndex_byte < length_byte && own_payload_byte[cursorIndex_byte] >= '0' &&
           own_payload_byte[cursorIndex_byte] <= '9')
        ++cursorIndex_byte;
    if (cursorIndex_byte == 1 || cursorIndex_byte == length_byte || own_payload_byte[cursorIndex_byte] != ':')
        return 0;
    if (cursorIndex_byte != 2 || length_byte < 6 || own_payload_byte[5] != ':' ||
        own_payload_byte[1] != '3' || (own_payload_byte[3] != 'T' && own_payload_byte[3] != 'B') ||
        (own_payload_byte[4] != 'L' && own_payload_byte[4] != 'R'))
        return -1;
    return own_payload_byte[1] - '0';
}

// V3 length is in bytes. Both the type and optional extension may contain colons.
// Return the first extension byte, or zero on invalid input. The host supplies
// UTF-8 from its encoder, so a non-continuation byte starts a character.
uint32_t pairing_get_extensionOffset_byte(uint32_t length_byte) {
    if (length_byte > payloadCapacity_byte || !length_byte || own_payload_byte[0] == '0')
        return 0;
    uint32_t cursorIndex_byte = 0;
    uint32_t payloadLength_byte = 0;
    while (cursorIndex_byte < length_byte && own_payload_byte[cursorIndex_byte] >= '0' &&
           own_payload_byte[cursorIndex_byte] <= '9') {
        uint32_t digit = own_payload_byte[cursorIndex_byte] - '0';
        if (payloadLength_byte > (UINT32_MAX - digit) / 10)
            return 0;
        payloadLength_byte = 10 * payloadLength_byte + digit;
        ++cursorIndex_byte;
    }
    if (!payloadLength_byte || cursorIndex_byte == length_byte ||
        own_payload_byte[cursorIndex_byte++] != ':' || payloadLength_byte > length_byte - cursorIndex_byte)
        return 0;
    if (payloadLength_byte == length_byte - cursorIndex_byte)
        return length_byte;
    return (own_payload_byte[cursorIndex_byte + payloadLength_byte] & 192) == 128
               ? 0
               : cursorIndex_byte + payloadLength_byte;
}

int pairing_matches_cabinet(int matchesNumber, int hasProject, int matchesProject, int hasRoom,
                            int matchesRoom) {
    return matchesNumber && (!hasProject || matchesProject) && (!hasRoom || matchesRoom);
}

// -1 mismatch, 0 search directory, 1 keep active selection.
int pairing_evaluate_currentCabinet(int isSelected, int isSingleScan, int photoCount_elem,
                                    int matchesCabinet) {
    if (!isSelected)
        return 0;
    if (matchesCabinet)
        return 1;
    return isSingleScan && !photoCount_elem ? 0 : -1;
}

// Directory duplicates in the same room resolve to the last row. A bare
// single scan may register an unknown number in the active room.
int pairing_resolve_cabinet(int isSingleScan, int isTagged, int isFound, int isAmbiguous) {
    if (isAmbiguous)
        return -2;
    if (isFound)
        return 1;
    return isSingleScan && !isTagged ? 0 : -1;
}

int pairing_has_doorConflict(int photoCount_elem, int isTagged, int hasSamePayload, int hasSameVersion) {
    return (photoCount_elem || isTagged) && !(hasSamePayload && hasSameVersion);
}

// 0 retain, 1 open record, 2 resume draft, 3 create, 4 inherit settings.
int pairing_switch_cabinet(int isPaired, int isSameCabinet, int isPaused, int isSelected, int isSameRoom,
                           int hasNumber, int hasInput) {
    if (isPaired)
        return 1;
    if (isSameCabinet)
        return 0;
    if (isPaused)
        return 2;
    return !isSelected && (isSameRoom || hasNumber) && !hasInput ? 4 : 3;
}

static int is_safeInteger(double value) {
    return fabs(value) <= 9007199254740991.0 && trunc(value) == value;
}

int pairing_is_validBoard(double width_mm, double height_mm, double rowCount_row, double columnCount_col) {
    return isfinite(width_mm) && isfinite(height_mm) && width_mm > 0 && height_mm > 0 &&
           is_safeInteger(rowCount_row) && rowCount_row > 0 && is_safeInteger(columnCount_col) &&
           columnCount_col > 0;
}

int pairing_is_validCorner(double width_mm, double height_mm, double horizontalCoordinate_mm,
                           double verticalCoordinate_mm, double nextHorizontalCoordinate_mm,
                           double nextVerticalCoordinate_mm, double lastHorizontalCoordinate_mm,
                           double lastVerticalCoordinate_mm, int hasCorrectTag) {
    return hasCorrectTag && horizontalCoordinate_mm >= 0 && verticalCoordinate_mm >= 0 &&
           horizontalCoordinate_mm <= width_mm && verticalCoordinate_mm <= height_mm &&
           (nextHorizontalCoordinate_mm - horizontalCoordinate_mm) *
                   (lastVerticalCoordinate_mm - nextVerticalCoordinate_mm) >
               (nextVerticalCoordinate_mm - verticalCoordinate_mm) *
                   (lastHorizontalCoordinate_mm - nextHorizontalCoordinate_mm);
}

int pairing_is_validRegion(double width_mm, double height_mm, double horizontalCoordinate_mm,
                           double verticalCoordinate_mm, double horizontalSpan_mm, double verticalSpan_mm) {
    return horizontalSpan_mm > 0 && verticalSpan_mm > 0 &&
           horizontalCoordinate_mm - horizontalSpan_mm / 2 >= 0 &&
           verticalCoordinate_mm - verticalSpan_mm / 2 >= 0 &&
           horizontalCoordinate_mm + horizontalSpan_mm / 2 <= width_mm &&
           verticalCoordinate_mm + verticalSpan_mm / 2 <= height_mm;
}

int pairing_is_validPlan(int hasMold, double pointCount_elem, double mappedPointCount_elem) {
    return hasMold && pointCount_elem == mappedPointCount_elem && pointCount_elem > 0 &&
           pointCount_elem <= 18;
}

int pairing_is_validPoint(int hasArea, int hasPhase, int hasLabel, int deviceType, double addressOffset) {
    return hasArea && hasPhase && hasLabel && deviceType >= 1 && deviceType <= 4 &&
           is_safeInteger(addressOffset);
}

int pairing_is_validRule(int isNativeParser, double priority, double identityCaptureGroupIndex_elem,
                         double typeCaptureGroupIndex_elem, int hasType) {
    return is_safeInteger(priority) &&
           (!hasType || (is_safeInteger(typeCaptureGroupIndex_elem) && typeCaptureGroupIndex_elem >= 0)) &&
           (isNativeParser ||
            (is_safeInteger(identityCaptureGroupIndex_elem) && identityCaptureGroupIndex_elem >= 0));
}

// -1 asks model.c for native parsing. 6 is its invalid-type sentinel.
int pairing_get_deviceType(int isNativeParser, int hasIdentity, int hasSuppliedType, int mappedDeviceType,
                           int prefixDeviceType) {
    if (isNativeParser)
        return -1;
    if (!hasIdentity)
        return 6;
    int deviceType = hasSuppliedType ? mappedDeviceType : prefixDeviceType;
    return deviceType < 0 ? 6 : deviceType;
}

// The gateway occupies slot zero. Logical slots 13..18 reuse positions 1..6.
int pairing_get_physicalSlot_elem(int slotIndex_elem) {
    return slotIndex_elem > 12 ? slotIndex_elem - 12 : slotIndex_elem;
}

int pairing_get_scanTarget_elem(int passIndex_elem, int physicalSlotIndex_elem) {
    int slotIndex_elem = binding_get_logicalSlot_elem(passIndex_elem, physicalSlotIndex_elem);
    return pairing_get_expectedType(slotIndex_elem) < 0 ? -1 : slotIndex_elem;
}

// Bits 0..1 identify photos needing a retake, 2 indicates two trays, 3
// hides a pending tray, 4 advances to it, and 5 means binding is complete.
int pairing_get_reviewState_bit(int isVerifying, int isCorrecting, int hasFirstPhoto, int hasSecondPhoto) {
    int reviewStateMask_bit = 0;
    for (int slotIndex_elem = 0; slotIndex_elem <= 18; ++slotIndex_elem) {
        if (slotIndex_elem > 12 && pairing_get_expectedType(slotIndex_elem) >= 0)
            reviewStateMask_bit |= 4;
        if (!isCorrecting && pairing_get_slotStatus(slotIndex_elem) > binding_optional) {
            if (slotIndex_elem > 12) {
                if (hasSecondPhoto)
                    reviewStateMask_bit |= 2;
            } else if (hasFirstPhoto)
                reviewStateMask_bit |= 1;
        }
    }
    if ((reviewStateMask_bit & 4) && isVerifying && !hasSecondPhoto) {
        reviewStateMask_bit |= 8;
        if (!(reviewStateMask_bit & 3))
            reviewStateMask_bit |= 16;
    }
    if (pairing_get_pairedDeviceCount_elem() > 0)
        reviewStateMask_bit |= 32;
    return reviewStateMask_bit;
}

int pairing_select_pass_elem(int requestedPassIndex_elem, int currentPassIndex_elem, int isReady,
                             int retakeMask_bit) {
    if (requestedPassIndex_elem >= 0)
        return requestedPassIndex_elem;
    if (isReady && retakeMask_bit && !(retakeMask_bit & (currentPassIndex_elem ? 2 : 1)))
        return (retakeMask_bit & 1) ? 0 : 1;
    return currentPassIndex_elem;
}

int pairing_validate_draft(int isScanning, int hasProject, int hasRoom, int hasCabinet, int isRegistered,
                           int isEnabled, int isMultiple) {
    if (!isScanning && !(hasCabinet && hasProject && hasRoom))
        return 1;
    if (isRegistered)
        return 2;
    if (!isEnabled && !isMultiple)
        return 3;
    return 0;
}

// A new validation sequence starts at point ordinal zero. Only successful
// addresses are appended. There are at most 18 active temperature
// points.
static double own_addressList[18];

int pairing_append_address(unsigned pointIndex_elem, double address) {
    if (pointIndex_elem >= 18 || !is_safeInteger(address))
        return 0;
    for (unsigned priorPointIndex_elem = 0; priorPointIndex_elem < pointIndex_elem; ++priorPointIndex_elem)
        if (own_addressList[priorPointIndex_elem] == address)
            return 0;
    own_addressList[pointIndex_elem] = address;
    return 1;
}

int pairing_is_validField(int isPresent, double value) {
    return isPresent && is_safeInteger(value);
}

int pairing_is_validTemperature(int slotIndex_elem, int isPresent, double warningTemperature_degC,
                                double alarmTemperature_degC) {
    return !slotIndex_elem ||
           (isPresent && isfinite(warningTemperature_degC) && isfinite(alarmTemperature_degC));
}

// 0 retain, 1 apply manual type, 2 reset it after an identity edit.
int pairing_edit_point(int hasSameCode, int hasSameType) {
    if (!hasSameCode)
        return 2;
    return hasSameType ? 0 : 1;
}

// 0 keep draft, 1 start second tray, 2 insert, 3 replace revision.
int pairing_advance_draft(int hasNextPoint, int isBindingComplete, int isValid, int isCorrecting) {
    if (hasNextPoint)
        return 1;
    if (!isBindingComplete || !isValid)
        return 0;
    return isCorrecting ? 3 : 2;
}

// Kind 0 unknown, 1 tray, 2 cabinet, 3 close-up. Legacy requests without
// a snapshot may only populate a completely empty tray.
int pairing_is_sameRequest(int requestKind, int hasSameDestination, int hasSnapshot, int hasSameSnapshot,
                           int photoCount_elem, int pointCount_elem) {
    if (!requestKind || !hasSameDestination)
        return 0;
    if (hasSnapshot)
        return hasSameSnapshot;
    return requestKind == 1 && !photoCount_elem && !pointCount_elem;
}

int pairing_should_retryRequest(int isSameRequest, int isRegistered, int isCloseUp, int isEnabled) {
    return isSameRequest && !isRegistered && (!isCloseUp || isEnabled);
}

// Result codes are mapped to localized captions by the presentation layer.
int pairing_get_scanIssue(int result, unsigned visibleCornerMask_bit, int detectedCornerCount_elem, int issue,
                          int hasCode, int isMultiple) {
    if (result == 1 || result == -1) {
        int visibleCornerCount_elem = 0;
        for (unsigned cornerIndex_elem = 0; cornerIndex_elem < 4; ++cornerIndex_elem)
            visibleCornerCount_elem += (visibleCornerMask_bit >> cornerIndex_elem) & 1;
        return result == 1 && visibleCornerCount_elem >= 3 &&
                       detectedCornerCount_elem == visibleCornerCount_elem
                   ? 0
                   : 1;
    }
    if (result == -2) {
        if (issue >= 0)
            return 2;
        if (issue == -4)
            return 3;
        return issue == -3 ? 4 : 5;
    }
    if (result == -3)
        return 6;
    if (isMultiple)
        return 7;
    return hasCode ? 0 : 8;
}

int pairing_is_readable(int state) {
    return state == binding_accepted || state == binding_typeMismatch;
}

int pairing_get_liveAction(int state, int isRepeated) {
    if (state == binding_unverifiedType)
        return 1;
    return pairing_is_readable(state) && isRepeated ? 2 : 0;
}

// Input overrides belong only to unsnapped, fully identified cabinets.
// 0 leave unchanged, 1 remove redundant overrides, 2 store differences.
int pairing_get_inputAction(int hasProject, int hasRoom, int hasCabinet, int photoCount_elem, int isKnown,
                            int changedFieldCount_elem) {
    if (!hasProject || !hasRoom || !hasCabinet || photoCount_elem)
        return 0;
    return isKnown && !changedFieldCount_elem ? 1 : 2;
}

// A committed room voltage takes precedence over the import. The built-in
// directory supplies defaults only where no imported source supplies one.
int pairing_get_voltageSource(int hasLedgerValue, int hasCabinetImport, int hasRoomImport,
                              int hasDirectoryValue) {
    if (hasLedgerValue)
        return 0;
    if (hasCabinetImport)
        return 1;
    if (hasRoomImport)
        return 2;
    return hasDirectoryValue ? 3 : 4;
}

int pairing_configure_point(int slotIndex_elem, int isCustomized, int configuredDeviceType,
                            int fallbackDeviceType) {
    if (slotIndex_elem > 0)
        pairing_set_targetType(slotIndex_elem, isCustomized ? configuredDeviceType : fallbackDeviceType);
    return pairing_get_expectedType(slotIndex_elem);
}

void pairing_assign_point(int slotIndex_elem, int manualDeviceType, int parsedDeviceType, int isMultiple) {
    pairing_assign_device(slotIndex_elem, manualDeviceType, parsedDeviceType);
    if (isMultiple)
        pairing_mark_multipleCode(slotIndex_elem);
}

int pairing_should_retakeRequest(int isTray, int isSameRequest, int isRegistered, int hasPhoto,
                                 int isUnresolved) {
    return isTray && isSameRequest && !isRegistered && (!hasPhoto || isUnresolved);
}

int pairing_get_scanDestination(int isCloseUp, int hasMarker, int isSingleScan, int hasConflict,
                                int hasPayload, int hasCabinet) {
    if (isCloseUp)
        return hasMarker ? -1 : 1;
    if (isSingleScan)
        return 0;
    if (hasConflict)
        return -2;
    if (!hasPayload)
        return hasCabinet ? 1 : -3;
    return 0;
}

int pairing_get_trayLock(int isRegistered, int isPaused) {
    if (isRegistered)
        return 1;
    return isPaused ? 2 : 0;
}
