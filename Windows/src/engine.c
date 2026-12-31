/* No file or network imports. The interpreter loads only the built-in module. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include "wasm3.h"
#include "job.h"

extern IMAGE_DOS_HEADER __ImageBase;
static IM3Environment own_environment;
static IM3Runtime own_runtime;
static IM3Function bor_encoder;
static uint32_t inputOffset_byte;

void encoding_deinitialize_encoder(void) {
    if (own_runtime)
        m3_FreeRuntime(own_runtime);
    if (own_environment)
        m3_FreeEnvironment(own_environment);
    own_runtime = NULL;
    own_environment = NULL;
}

int encoding_initialize_encoder(void) {
    HMODULE bor_executableModule = (HMODULE)&__ImageBase;
    HRSRC bor_moduleResource =
        FindResourceW(bor_executableModule, MAKEINTRESOURCEW(101), MAKEINTRESOURCEW(10));
    HGLOBAL bor_resourceMemory = LoadResource(bor_executableModule, bor_moduleResource);
    const uint8_t *bor_moduleBytecode_byte = LockResource(bor_resourceMemory);
    if (!bor_moduleBytecode_byte)
        return 1;
    own_environment = m3_NewEnvironment();
    if (!own_environment)
        return 2;
    own_runtime = m3_NewRuntime(own_environment, 256 * 1024, NULL);
    if (!own_runtime)
        return 3;
    IM3Module own_module;
    if (m3_ParseModule(own_environment, &own_module, bor_moduleBytecode_byte,
                       SizeofResource(bor_executableModule, bor_moduleResource)))
        return 4;
    if (m3_LoadModule(own_runtime, own_module)) {
        m3_FreeModule(own_module);
        return 5;
    }
    IM3Function bor_inputFunction;
    if (m3_FindFunction(&bor_inputFunction, own_runtime, "encoding_get_inputBuffer_bor_byte") ||
        m3_FindFunction(&bor_encoder, own_runtime, "encoding_encode_symbol_bor_byte") ||
        m3_CallV(bor_inputFunction) || m3_GetResultsV(bor_inputFunction, &inputOffset_byte))
        return 6;
    return 0;
}

bool encoding_encode_matrixCode(unsigned char *bor_destinationBuffer_byte, const char *bor_codeText_byte,
                                bool hasEnhancedCorrection, unsigned markerMode) {
    size_t length_byte = strlen(bor_codeText_byte);
    uint32_t memoryCapacity_byte, resultOffset_byte;
    uint8_t *bor_linearMemory_byte = m3_GetMemory(own_runtime, &memoryCapacity_byte, 0);
    if (!bor_linearMemory_byte || length_byte > job_maximumCodeLength_byte ||
        memoryCapacity_byte < inputOffset_byte || length_byte > memoryCapacity_byte - inputOffset_byte)
        return false;
    memcpy(bor_linearMemory_byte + inputOffset_byte, bor_codeText_byte, length_byte);
    if (m3_CallV(bor_encoder, (uint32_t)length_byte, (uint32_t)hasEnhancedCorrection + 2u * markerMode) ||
        m3_GetResultsV(bor_encoder, &resultOffset_byte) || !resultOffset_byte)
        return false;
    bor_linearMemory_byte = m3_GetMemory(own_runtime, &memoryCapacity_byte, 0);
    if (memoryCapacity_byte < resultOffset_byte ||
        memoryCapacity_byte - resultOffset_byte < job_maximumCodeLength_byte)
        return false;
    memcpy(bor_destinationBuffer_byte, bor_linearMemory_byte + resultOffset_byte, job_maximumCodeLength_byte);
    return true;
}
