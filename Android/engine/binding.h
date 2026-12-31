#ifndef binding_isHeaderIncluded
#define binding_isHeaderIncluded
enum binding_pairingStatus {
    binding_disabled = -1,
    binding_accepted = 0,
    binding_optional = 1,
    binding_missingCode = 2,
    binding_invalidFormat = 3,
    binding_duplicateCode = 4,
    binding_unverifiedType = 5,
    binding_typeMismatch = 6,
    binding_multipleCode = 7
};
unsigned binding_get_cornerBit_bit(int cornerIndex_elem);
int binding_get_logicalSlot_elem(int passIndex_elem, int physicalSlotIndex_elem);
int binding_get_pairingDecision(int slotIndex_elem, int expectedDeviceType, int isPresent, int isValid,
                                int actualDeviceType);
int binding_get_targetType(int slotIndex_elem, int configuredDeviceType);
int binding_is_distinctObservation(int hasPriorObservation, int isSamePass, int isSameCode,
                                   int isSamePosition);
enum { binding_lineBatch_row = 128, binding_maximumSamplingSide_px = 4096 };
int binding_is_validPhoto(unsigned width_px, unsigned height_px);
int binding_is_validStripe(unsigned height_px, unsigned loadedRowCount_row, unsigned stripeRowCount_row);
int binding_is_validRegion(int width_px, int height_px);
#endif
