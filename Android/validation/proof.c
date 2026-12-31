#include <assert.h>
#include <limits.h>
#include "../engine/binding.h"
void proofPairing_validate_binding(int trayPassIndex_elem, int physicalSlotIndex_elem, int template,
                                   int targetSlotIndex_elem, int expectedType, int isPresent, int isValid,
                                   int actualType, int isSamePosition) {
    unsigned cornerMask_bit = binding_get_cornerBit_bit(physicalSlotIndex_elem);
    assert(cornerMask_bit == (physicalSlotIndex_elem == 0   ? 1u
                              : physicalSlotIndex_elem == 1 ? 2u
                              : physicalSlotIndex_elem == 2 ? 4u
                              : physicalSlotIndex_elem == 3 ? 8u
                                                            : 0u));
    assert((cornerMask_bit & ~15u) == 0 &&
           (!cornerMask_bit || (cornerMask_bit & (cornerMask_bit - 1u)) == 0));
    assert((cornerMask_bit != 0) == (physicalSlotIndex_elem >= 0 && physicalSlotIndex_elem < 4));
    int logicalSlotIndex_elem = binding_get_logicalSlot_elem(trayPassIndex_elem, physicalSlotIndex_elem);
    if (trayPassIndex_elem == 0 && physicalSlotIndex_elem >= 0 && physicalSlotIndex_elem <= 12)
        assert(logicalSlotIndex_elem == physicalSlotIndex_elem);
    else if (trayPassIndex_elem == 1 && physicalSlotIndex_elem >= 1 && physicalSlotIndex_elem <= 6) {
        assert(logicalSlotIndex_elem > 12 && logicalSlotIndex_elem <= 18);
        assert((logicalSlotIndex_elem - 1) % 3 == (physicalSlotIndex_elem - 1) % 3);
        assert((logicalSlotIndex_elem - 1) / 3 == (physicalSlotIndex_elem - 1) / 3 + 4);
    } else
        assert(logicalSlotIndex_elem == -1);
    int targetType = binding_get_targetType(targetSlotIndex_elem, template);
    if (!targetSlotIndex_elem)
        assert(targetType == 5);
    else if (targetSlotIndex_elem < 1 || targetSlotIndex_elem > 18 || template < 1 || template > 4)
        assert(targetType == binding_disabled);
    else
        assert(targetType == template);
    if (binding_is_validRegion(template, targetSlotIndex_elem)) {
        assert(template >= 2 && targetSlotIndex_elem >= 2 && template <= 4096 &&
               targetSlotIndex_elem <= 4096);
        assert(template - 1 < binding_maximumSamplingSide_px &&
               targetSlotIndex_elem - 1 < binding_maximumSamplingSide_px);
    }
    if (binding_is_validStripe((unsigned)actualType, (unsigned)isPresent, (unsigned)isValid)) {
        assert((unsigned)isPresent + (unsigned)isValid <= (unsigned)actualType);
        assert((unsigned)isValid <= binding_lineBatch_row);
    }
    if (binding_is_validPhoto((unsigned)template, (unsigned)targetSlotIndex_elem)) {
        assert((unsigned)template > 0 && (unsigned)targetSlotIndex_elem > 0);
        assert((unsigned)template * 4 * binding_lineBatch_row <= UINT_MAX);
        assert((unsigned)template <= UINT_MAX / (4 * binding_lineBatch_row));
    }
    int isAmbiguous = binding_is_distinctObservation(isPresent, isValid, actualType, isSamePosition);
    assert(!isAmbiguous == (!isPresent || (!isValid && actualType && isSamePosition)));
    if (isPresent && isValid)
        assert(isAmbiguous);
    int pairingDecision =
        binding_get_pairingDecision(targetSlotIndex_elem, expectedType, isPresent, isValid, actualType);
    assert((pairingDecision == binding_accepted) ==
           (expectedType >= 0 && isPresent && isValid && actualType && actualType == expectedType));
    assert((pairingDecision == binding_optional) ==
           (targetSlotIndex_elem == 0 && expectedType >= 0 && !isPresent));
    assert((pairingDecision == binding_disabled) == (expectedType < 0));
    assert((pairingDecision == binding_typeMismatch) ==
           (expectedType >= 0 && isPresent && isValid && actualType && actualType != expectedType));
    assert((pairingDecision == binding_unverifiedType) ==
           (expectedType >= 0 && isPresent && isValid && !actualType));
}
