#include "binding.h"

int binding_get_logicalSlot_elem(int passIndex_elem, int physicalSlotIndex_elem) {
    if ((unsigned)physicalSlotIndex_elem > 12 || (unsigned)passIndex_elem > 1)
        return -1;
    if (!passIndex_elem)
        return physicalSlotIndex_elem;
    return physicalSlotIndex_elem >= 1 && physicalSlotIndex_elem <= 6 ? physicalSlotIndex_elem + 12 : -1;
}

int binding_get_pairingDecision(int slotIndex_elem, int expectedDeviceType, int isPresent, int isValid,
                                int actualDeviceType) {
    if (expectedDeviceType < 0)
        return binding_disabled;
    if (!isPresent)
        return slotIndex_elem ? binding_missingCode : binding_optional;
    if (!isValid)
        return binding_invalidFormat;
    if (!actualDeviceType)
        return binding_unverifiedType;
    return actualDeviceType == expectedDeviceType ? binding_accepted : binding_typeMismatch;
}

int binding_get_targetType(int slotIndex_elem, int configuredDeviceType) {
    if (!slotIndex_elem)
        return 5;
    if (slotIndex_elem < 1 || slotIndex_elem > 18 || configuredDeviceType < 1 || configuredDeviceType > 4)
        return binding_disabled;
    return configuredDeviceType;
}

#include <limits.h>

int binding_is_validPhoto(unsigned width_px, unsigned height_px) {
    return width_px && height_px && width_px <= INT_MAX / height_px &&
           width_px <= UINT_MAX / (4 * binding_lineBatch_row);
}
int binding_is_validStripe(unsigned height_px, unsigned loadedRowCount_row, unsigned stripeRowCount_row) {
    return stripeRowCount_row <= binding_lineBatch_row && loadedRowCount_row <= height_px &&
           stripeRowCount_row <= height_px - loadedRowCount_row;
}
int binding_is_validRegion(int width_px, int height_px) {
    return width_px >= 2 && height_px >= 2 && width_px <= binding_maximumSamplingSide_px &&
           height_px <= binding_maximumSamplingSide_px;
}

/* Repeated decoding of one label may agree. A second physical label may not. */
int binding_is_distinctObservation(int hasPriorObservation, int isSamePass, int isSameCode,
                                   int isSamePosition) {
    return hasPriorObservation && (isSamePass || !isSameCode || !isSamePosition);
}

unsigned binding_get_cornerBit_bit(int cornerIndex_elem) {
    return (unsigned)cornerIndex_elem < 4 ? 1u << (unsigned)cornerIndex_elem : 0u;
}
