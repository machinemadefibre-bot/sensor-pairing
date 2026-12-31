#include "draw.h"
#include <zlib.h>
#include <stdlib.h>

static void encode_bigEndianValue(unsigned char *bor_destinationBuffer_byte, uint32_t value) {
    bor_destinationBuffer_byte[0] = (unsigned char)(value >> 24);
    bor_destinationBuffer_byte[1] = (unsigned char)(value >> 16);
    bor_destinationBuffer_byte[2] = (unsigned char)(value >> 8);
    bor_destinationBuffer_byte[3] = (unsigned char)value;
}
static void write_imageChunk(FILE *bor_outputFile, const char *bor_chunkType_byte,
                             unsigned char *bor_buffer_byte, uint32_t length_byte) {
    unsigned char own_encodedValue_byte[4];
    encode_bigEndianValue(own_encodedValue_byte, length_byte);
    fwrite(own_encodedValue_byte, 1, 4, bor_outputFile);
    fwrite(bor_chunkType_byte, 1, 4, bor_outputFile);
    uint32_t cyclicRedundancyCheck = crc32(0, (const unsigned char *)bor_chunkType_byte, 4);
    if (length_byte) {
        cyclicRedundancyCheck = crc32(cyclicRedundancyCheck, bor_buffer_byte, length_byte);
        fwrite(bor_buffer_byte, 1, length_byte, bor_outputFile);
    }
    encode_bigEndianValue(own_encodedValue_byte, cyclicRedundancyCheck);
    fwrite(own_encodedValue_byte, 1, 4, bor_outputFile);
}

unsigned char *rasterImage_compress_pixelBuffer_give_byte(const graphics_page *bor_page,
                                                          bool isPortableNetworkGraphic,
                                                          unsigned long *bor_length_byte) {
    bool hasTransparency = isPortableNetworkGraphic && bor_page->hasTransparency;
    size_t bufferSize_byte =
        ((size_t)(3 + hasTransparency) * bor_page->width_px + isPortableNetworkGraphic) * bor_page->height_px;
    unsigned char *own_rawBuffer_byte = malloc(bufferSize_byte);
    if (!own_rawBuffer_byte)
        return NULL;
    unsigned char *bor_destinationCursor_byte = own_rawBuffer_byte;
    const unsigned char *bor_sourceCursor_byte = bor_page->bor_pixelBuffer_byte;
    for (int rowIndex_row = 0; rowIndex_row < bor_page->height_px; rowIndex_row++) {
        if (isPortableNetworkGraphic)
            *bor_destinationCursor_byte++ = 0;
        for (int columnIndex_col = 0; columnIndex_col < bor_page->width_px;
             columnIndex_col++, bor_sourceCursor_byte += 4) {
            *bor_destinationCursor_byte++ = bor_sourceCursor_byte[2];
            *bor_destinationCursor_byte++ = bor_sourceCursor_byte[1];
            *bor_destinationCursor_byte++ = bor_sourceCursor_byte[0];
            if (hasTransparency)
                *bor_destinationCursor_byte++ = bor_sourceCursor_byte[3];
        }
    }
    *bor_length_byte = compressBound((unsigned long)bufferSize_byte);
    unsigned char *own_outputBuffer_byte = malloc(*bor_length_byte);
    if (own_outputBuffer_byte && compress2(own_outputBuffer_byte, bor_length_byte, own_rawBuffer_byte,
                                           (unsigned long)bufferSize_byte, Z_BEST_SPEED) != Z_OK) {
        free(own_outputBuffer_byte);
        own_outputBuffer_byte = NULL;
    }
    free(own_rawBuffer_byte);
    return own_outputBuffer_byte;
}

bool graphics_write_rasterImage(FILE *bor_outputFile, const job_printJob *bor_job, size_t pageIndex_page) {
    graphics_page page;
    if (!graphics_render_page(&page, bor_job, pageIndex_page,
                              bor_job->configuration.labelMode == job_plateMode ? 10 : 16, false))
        return false;
    unsigned long length_byte;
    unsigned char *own_compressedBuffer_byte =
        rasterImage_compress_pixelBuffer_give_byte(&page, true, &length_byte);
    if (own_compressedBuffer_byte) {
        unsigned char own_imageHeader_byte[13] = {0, 0, 0, 0, 0, 0, 0, 0, 8, page.hasTransparency ? 6 : 2},
                      own_pixelDensity_byte[9];
        encode_bigEndianValue(own_imageHeader_byte, page.width_px);
        encode_bigEndianValue(own_imageHeader_byte + 4, page.height_px);
        encode_bigEndianValue(own_pixelDensity_byte, (uint32_t)(page.scale_pxPerMm * 1000));
        encode_bigEndianValue(own_pixelDensity_byte + 4, (uint32_t)(page.scale_pxPerMm * 1000));
        own_pixelDensity_byte[8] = 1;
        fwrite("\211PNG\r\n\032\n", 1, 8, bor_outputFile);
        write_imageChunk(bor_outputFile, "IHDR", own_imageHeader_byte, 13);
        write_imageChunk(bor_outputFile, "pHYs", own_pixelDensity_byte, 9);
        write_imageChunk(bor_outputFile, "IDAT", own_compressedBuffer_byte, length_byte);
        write_imageChunk(bor_outputFile, "IEND", NULL, 0);
    }
    graphics_release_page(&page);
    bool isSuccessful = own_compressedBuffer_byte && !ferror(bor_outputFile);
    free(own_compressedBuffer_byte);
    return isSuccessful;
}
