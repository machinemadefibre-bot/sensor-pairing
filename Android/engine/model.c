#include "binding.h"
#include "quirc.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define JSMN_STRICT
#include "jsmn.h"

#define pairing_payloadCapacity_byte (QUIRC_MAX_PAYLOAD + 1)
typedef struct {
    char own_rawCode_byte[pairing_payloadCapacity_byte], own_identifier_byte[pairing_payloadCapacity_byte];
    int deviceType, confirmedDeviceType, isValid, hasMultipleCode;
    int referenceIndex_elem;
} deviceRecord;
static deviceRecord own_deviceList[19];
static int own_targetTypeList[19];
static char own_inputBuffer_byte[pairing_payloadCapacity_byte],
    own_temporaryBuffer_byte[pairing_payloadCapacity_byte];
static const char *bor_deviceTypeList[] = {"", "S1", "S2", "S3", "S4", "GW"};
static int is_insideSlotRange(int slotIndex_elem) {
    return (unsigned)slotIndex_elem < 19;
}
char *pairing_get_inputBuffer_bor_byte(void) {
    return own_inputBuffer_byte;
}
int pairing_get_inputCapacity_byte(void) {
    return pairing_payloadCapacity_byte;
}

static int matches_string(const char *bor_firstString_byte, const char *bor_secondString_byte) {
    while (*bor_firstString_byte &&
           toupper((unsigned char)*bor_firstString_byte) == toupper((unsigned char)*bor_secondString_byte)) {
        bor_firstString_byte++;
        bor_secondString_byte++;
    }
    return *bor_firstString_byte == *bor_secondString_byte;
}
static int get_deviceType(const char *bor_deviceType_byte) {
    for (int typeIndex_elem = 0; typeIndex_elem < 6; typeIndex_elem++)
        if (matches_string(bor_deviceType_byte, bor_deviceTypeList[typeIndex_elem]))
            return typeIndex_elem;
    return -1;
}
static int set_deviceField(deviceRecord *bor_device, const char *bor_key_byte, const char *bor_value_byte) {
    if (matches_string(bor_key_byte, "type") || matches_string(bor_key_byte, "device_type")) {
        if (bor_device->deviceType || !*bor_value_byte)
            return 0;
        bor_device->deviceType = get_deviceType(bor_value_byte);
    } else if (matches_string(bor_key_byte, "id") || matches_string(bor_key_byte, "sn") ||
               matches_string(bor_key_byte, "device_id")) {
        if (*bor_device->own_identifier_byte || !*bor_value_byte)
            return 0;
        strcpy(bor_device->own_identifier_byte, bor_value_byte);
    }
    return 1;
}
static int matches_literal(const char *bor_string_byte, int begin_byte, int end_byte, int separator) {
    while (begin_byte < end_byte && isspace((unsigned char)bor_string_byte[begin_byte]))
        begin_byte++;
    if (separator && (begin_byte == end_byte || bor_string_byte[begin_byte++] != separator))
        return 0;
    while (begin_byte < end_byte && isspace((unsigned char)bor_string_byte[begin_byte]))
        begin_byte++;
    return begin_byte == end_byte;
}
static int parse_javaScriptObjectNotationField(deviceRecord *bor_device, char *bor_string_byte) {
    jsmn_parser parser;
    jsmn_init(&parser);
    int tokenCount_elem = jsmn_parse(&parser, bor_string_byte, strlen(bor_string_byte), NULL, 0);
    if (tokenCount_elem < 3 || tokenCount_elem % 2 != 1)
        return 0;
    jsmntok_t *own_tokenList = calloc(tokenCount_elem, sizeof(*own_tokenList));
    if (!own_tokenList)
        return 0;
    jsmn_init(&parser);
    int isValid = jsmn_parse(&parser, bor_string_byte, strlen(bor_string_byte), own_tokenList,
                             tokenCount_elem) == tokenCount_elem &&
                  own_tokenList[0].end == (int)strlen(bor_string_byte);
    int position_byte = 1;
    for (int tokenIndex_elem = 1; tokenIndex_elem < tokenCount_elem && isValid; tokenIndex_elem += 2) {
        jsmntok_t keyToken = own_tokenList[tokenIndex_elem], valueToken = own_tokenList[tokenIndex_elem + 1];
        int isQuoted = valueToken.type == JSMN_STRING;
        isValid = keyToken.type == JSMN_STRING && (isQuoted || valueToken.type == JSMN_PRIMITIVE) &&
                  matches_literal(bor_string_byte, position_byte, keyToken.start - 1,
                                  tokenIndex_elem == 1 ? 0 : ',') &&
                  matches_literal(bor_string_byte, keyToken.end + 1, valueToken.start - isQuoted, ':');
        if (!isValid)
            break;
        position_byte = valueToken.end + isQuoted;
        if (!isQuoted) {
            for (int characterIndex_elem = valueToken.start; characterIndex_elem < valueToken.end;
                 characterIndex_elem++)
                if (!isdigit((unsigned char)bor_string_byte[characterIndex_elem]))
                    isValid = 0;
            if (valueToken.end - valueToken.start > 1 && bor_string_byte[valueToken.start] == '0')
                isValid = 0;
        }
        if (isValid) {
            char trailingText = bor_string_byte[valueToken.end];
            bor_string_byte[keyToken.end] = bor_string_byte[valueToken.end] = 0;
            isValid = set_deviceField(bor_device, bor_string_byte + keyToken.start,
                                      bor_string_byte + valueToken.start);
            bor_string_byte[valueToken.end] = trailingText;
        }
    }
    if (isValid)
        isValid = matches_literal(bor_string_byte, position_byte, own_tokenList[0].end - 1, 0);
    free(own_tokenList);
    return isValid;
}
static int decode_escapedString(char *bor_string_byte) {
    char *bor_output = bor_string_byte;
    while (*bor_string_byte) {
        if (*bor_string_byte == '%') {
            if (!isxdigit((unsigned char)bor_string_byte[1]) || !isxdigit((unsigned char)bor_string_byte[2]))
                return 0;
            char own_hexadecimalDigit[3] = {bor_string_byte[1], bor_string_byte[2], 0};
            *bor_output = (char)strtol(own_hexadecimalDigit, NULL, 16);
            if (!*bor_output)
                return 0;
            bor_string_byte += 3;
        } else {
            *bor_output = (*bor_string_byte == '+') ? ' ' : *bor_string_byte;
            bor_string_byte++;
        }
        bor_output++;
    }
    *bor_output = 0;
    return 1;
}
static int parse_resourceLocatorField(deviceRecord *bor_device, char *bor_string_byte) {
    char *bor_tail = strchr(bor_string_byte, '?');
    if (!bor_tail)
        return 0;
    bor_tail++;
    bor_tail[strcspn(bor_tail, "#")] = 0;
    for (char *bor_pair = strtok(bor_tail, "&"); bor_pair; bor_pair = strtok(NULL, "&")) {
        char *bor_equalsSign = strchr(bor_pair, '=');
        if (bor_equalsSign) {
            *bor_equalsSign++ = 0;
            if (!decode_escapedString(bor_pair) || !decode_escapedString(bor_equalsSign) ||
                !set_deviceField(bor_device, bor_pair, bor_equalsSign))
                return 0;
        }
    }
    return 1;
}
static int parse_device(deviceRecord *bor_device, int parsedDeviceType) {
    char *bor_string_byte = strcpy(own_temporaryBuffer_byte, bor_device->own_rawCode_byte);
    if (parsedDeviceType >= 0) {
        if (parsedDeviceType > 5)
            return 0;
        bor_device->deviceType = parsedDeviceType;
        strcpy(bor_device->own_identifier_byte, bor_string_byte);
    } else if (*bor_string_byte == '{') {
        if (!parse_javaScriptObjectNotationField(bor_device, bor_string_byte))
            return 0;
    } else if (!strncmp(bor_string_byte, "https://", 8) || !strncmp(bor_string_byte, "http://", 7)) {
        if (!parse_resourceLocatorField(bor_device, bor_string_byte))
            return 0;
    } else if (strchr(bor_string_byte, '|')) {
        char *bor_typeField_byte = strchr(bor_string_byte, '|');
        *bor_typeField_byte++ = 0;
        if (!*bor_string_byte || matches_string(bor_string_byte, "MOLD"))
            return 0;
        char *bor_identifierField_byte = strchr(bor_typeField_byte, '|');
        if (!bor_identifierField_byte)
            return 0;
        *bor_identifierField_byte++ = 0;
        char *bor_end = strchr(bor_identifierField_byte, '|');
        if (bor_end) {
            *bor_end++ = 0;
            if (!*bor_end || strchr(bor_end, '|'))
                return 0;
        }
        bor_device->deviceType = get_deviceType(bor_typeField_byte);
        if (bor_device->deviceType <= 0)
            return 0;
        strcpy(bor_device->own_identifier_byte, bor_identifierField_byte);
    } else {
        if (strlen(bor_string_byte) < 8 ||
            strspn(bor_string_byte, "0123456789abcdefABCDEF") != strlen(bor_string_byte))
            return 0;
        strcpy(bor_device->own_identifier_byte, bor_string_byte);
    }
    if (!*bor_device->own_identifier_byte || bor_device->deviceType < 0)
        return 0;
    for (const unsigned char *bor_character_byte = (unsigned char *)bor_device->own_identifier_byte;
         *bor_character_byte; bor_character_byte++)
        if (iscntrl(*bor_character_byte) || isspace(*bor_character_byte) || *bor_character_byte == '|' ||
            *bor_character_byte == '\\')
            return 0;
    return 1;
}
// Both strings are NUL terminated. Reset the visible state without writing
// two maximum-size QR buffers for each enabled or unused slot.
static void clear_device(deviceRecord *bor_device) {
    bor_device->own_rawCode_byte[0] = 0;
    bor_device->own_identifier_byte[0] = 0;
    bor_device->deviceType = 0;
    bor_device->confirmedDeviceType = 0;
    bor_device->isValid = 0;
    bor_device->hasMultipleCode = 0;
    bor_device->referenceIndex_elem = 0;
}
void pairing_reset_deviceList(void) {
    for (int slotIndex_elem = 0; slotIndex_elem < 19; slotIndex_elem++) {
        clear_device(own_deviceList + slotIndex_elem);
        own_targetTypeList[slotIndex_elem] = binding_get_targetType(slotIndex_elem, 0);
    }
}
int pairing_set_targetType(int slotIndex_elem, int deviceType) {
    if (slotIndex_elem < 1 || slotIndex_elem > 18 || deviceType < 0 || deviceType > 4)
        return 0;
    own_targetTypeList[slotIndex_elem] = binding_get_targetType(slotIndex_elem, deviceType);
    return 1;
}
int pairing_get_expectedType(int slotIndex_elem) {
    return is_insideSlotRange(slotIndex_elem) ? own_targetTypeList[slotIndex_elem] : -1;
}
void pairing_assign_device(int slotIndex_elem, int explicitDeviceType, int parsedDeviceType) {
    if (!is_insideSlotRange(slotIndex_elem))
        return;
    deviceRecord *bor_device = own_deviceList + slotIndex_elem;
    clear_device(bor_device);
    strcpy(bor_device->own_rawCode_byte, own_inputBuffer_byte);
    bor_device->isValid = parse_device(bor_device, parsedDeviceType);
    if (!bor_device->isValid) {
        bor_device->own_identifier_byte[0] = 0;
        bor_device->deviceType = 0;
    } else if (!bor_device->deviceType && explicitDeviceType > 0 && explicitDeviceType <= 5)
        bor_device->confirmedDeviceType = explicitDeviceType;
}
void pairing_swap_slot(int firstSlotIndex_elem, int secondSlotIndex_elem) {
    if (is_insideSlotRange(firstSlotIndex_elem) && is_insideSlotRange(secondSlotIndex_elem)) {
        deviceRecord temporaryDevice = own_deviceList[firstSlotIndex_elem];
        own_deviceList[firstSlotIndex_elem] = own_deviceList[secondSlotIndex_elem];
        own_deviceList[secondSlotIndex_elem] = temporaryDevice;
    }
}
const char *pairing_get_deviceIdentifier_bor_byte(int slotIndex_elem) {
    return is_insideSlotRange(slotIndex_elem) ? own_deviceList[slotIndex_elem].own_identifier_byte : "";
}
const char *pairing_get_originalCode_bor_byte(int slotIndex_elem) {
    return is_insideSlotRange(slotIndex_elem) ? own_deviceList[slotIndex_elem].own_rawCode_byte : "";
}
int pairing_get_actualType(int slotIndex_elem) {
    if (!is_insideSlotRange(slotIndex_elem))
        return 0;
    deviceRecord *bor_device = own_deviceList + slotIndex_elem;
    return bor_device->deviceType ? bor_device->deviceType : bor_device->confirmedDeviceType;
}
void pairing_mark_multipleCode(int slotIndex_elem) {
    if (is_insideSlotRange(slotIndex_elem))
        own_deviceList[slotIndex_elem].hasMultipleCode = 1;
}
/* The worker can classify a candidate without writing a pairing slot. */
int pairing_is_device(int parsedDeviceType) {
    deviceRecord candidate;
    clear_device(&candidate);
    strcpy(candidate.own_rawCode_byte, own_inputBuffer_byte);
    return parse_device(&candidate, parsedDeviceType) && candidate.deviceType > 0;
}

/* Acquisition retains the actual model, even when it differs from the plan.
   Duplicate checks run on the reconstructed draft, never on a partial scan. */
int pairing_get_scanStatus(int positionIndex_elem) {
    if (!is_insideSlotRange(positionIndex_elem))
        return binding_disabled;
    if (own_deviceList[positionIndex_elem].hasMultipleCode)
        return binding_multipleCode;
    return binding_get_pairingDecision(positionIndex_elem, own_targetTypeList[positionIndex_elem],
                                       *own_deviceList[positionIndex_elem].own_rawCode_byte,
                                       own_deviceList[positionIndex_elem].isValid,
                                       pairing_get_actualType(positionIndex_elem));
}

static int is_sensor(int positionIndex_elem) {
    return positionIndex_elem > 0 && is_insideSlotRange(positionIndex_elem) &&
           own_targetTypeList[positionIndex_elem] > 0 &&
           !own_deviceList[positionIndex_elem].hasMultipleCode &&
           pairing_get_actualType(positionIndex_elem) > 0 && pairing_get_actualType(positionIndex_elem) <= 4;
}

/* Resetting or assigning devices clears old references. The host supplies only active
   sensor identities of other cabinets after loading all current positions. */
void pairing_set_priorReference(int referenceIndex_elem) {
    if (referenceIndex_elem <= 0 || !*own_inputBuffer_byte)
        return;
    for (int candidatePositionIndex_elem = 1; candidatePositionIndex_elem < 19; candidatePositionIndex_elem++)
        if (is_sensor(candidatePositionIndex_elem) &&
            matches_string(own_inputBuffer_byte,
                           own_deviceList[candidatePositionIndex_elem].own_identifier_byte))
            own_deviceList[candidatePositionIndex_elem].referenceIndex_elem = referenceIndex_elem;
}

int pairing_find_conflict_elem(int positionIndex_elem) {
    if (!is_sensor(positionIndex_elem))
        return 0;
    for (int candidatePositionIndex_elem = 1; candidatePositionIndex_elem < 19; candidatePositionIndex_elem++)
        if (candidatePositionIndex_elem != positionIndex_elem && is_sensor(candidatePositionIndex_elem) &&
            matches_string(own_deviceList[positionIndex_elem].own_identifier_byte,
                           own_deviceList[candidatePositionIndex_elem].own_identifier_byte))
            return candidatePositionIndex_elem;
    return -own_deviceList[positionIndex_elem].referenceIndex_elem;
}

int pairing_get_slotStatus(int slotIndex_elem) {
    return pairing_find_conflict_elem(slotIndex_elem) ? binding_duplicateCode
                                                      : pairing_get_scanStatus(slotIndex_elem);
}
int pairing_get_pairedDeviceCount_elem(void) {
    int deviceCount_elem = 0;
    for (int slotIndex_elem = 0; slotIndex_elem < 19; slotIndex_elem++) {
        int decision = pairing_get_slotStatus(slotIndex_elem);
        if (decision > binding_optional)
            return 0;
        if (slotIndex_elem && decision == binding_accepted)
            deviceCount_elem++;
    }
    return deviceCount_elem;
}
int pairing_get_warningTemperature_degC(int slotIndex_elem) {
    return pairing_get_expectedType(slotIndex_elem) == 2 ? 65 : 70;
}
int pairing_get_alarmTemperature_degC(int slotIndex_elem) {
    return pairing_get_warningTemperature_degC(slotIndex_elem) + 15;
}
