#ifndef pixel_isHeaderIncluded
#define pixel_isHeaderIncluded

#include "binding.h"
#include <stdint.h>
#include <string.h>

#ifdef __wasm_simd128__
#include <wasm_simd128.h>

/* Separate the even and odd RGBA bytes into RB and GA pairs. Each
   weighted sum fits in one unsigned lane, including the rounding bias. */
static inline v128_t pixel_calculate_luminance8(const uint8_t *bor_source_px) {
    v128_t firstPixelGroup=wasm_v128_load(bor_source_px), secondPixelGroup=wasm_v128_load(bor_source_px+16);
    v128_t redBluePair=wasm_i8x16_shuffle(firstPixelGroup,secondPixelGroup,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30);
    v128_t greenAlphaPair=wasm_i8x16_shuffle(firstPixelGroup,secondPixelGroup,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31);
    v128_t lowByteMask=wasm_i16x8_splat(255);
    v128_t red=wasm_i16x8_mul(wasm_v128_and(redBluePair,lowByteMask),wasm_i16x8_splat(77));
    v128_t green=wasm_i16x8_mul(wasm_v128_and(greenAlphaPair,lowByteMask),wasm_i16x8_splat(150));
    v128_t blue=wasm_i16x8_mul(wasm_u16x8_shr(redBluePair,8),wasm_i16x8_splat(29));
    return wasm_i16x8_add(wasm_i16x8_add(red,green),wasm_i16x8_add(blue,wasm_i16x8_splat(128)));
}

static inline v128_t pixel_calculate_binomialSum8(const uint8_t *bor_pixel_px) {
    v128_t middle=wasm_u16x8_load8x8(bor_pixel_px);
    v128_t neighborSum=wasm_i16x8_add(wasm_u16x8_load8x8(bor_pixel_px-1),wasm_u16x8_load8x8(bor_pixel_px+1));
    return wasm_i16x8_add(neighborSum,wasm_i16x8_add(middle,middle));
}
#endif

static inline void pixel_convert_colorToGrayscale(uint8_t *bor_destination_px,const uint8_t *bor_source_px,unsigned pixelCount_elem) {
    unsigned pixelIndex_elem=0;
#ifdef __wasm_simd128__
    for (;pixelIndex_elem+16<=pixelCount_elem;pixelIndex_elem+=16) {
        v128_t firstLuminance=pixel_calculate_luminance8(bor_source_px+4*pixelIndex_elem), secondLuminance=pixel_calculate_luminance8(bor_source_px+4*pixelIndex_elem+32);
        wasm_v128_store(bor_destination_px+pixelIndex_elem,wasm_i8x16_shuffle(firstLuminance,secondLuminance,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31));
    }
#endif
    for (;pixelIndex_elem<pixelCount_elem;pixelIndex_elem++) {
        const uint8_t *bor_sourcePixel_px=bor_source_px+4*pixelIndex_elem;
        bor_destination_px[pixelIndex_elem]=(77*bor_sourcePixel_px[0]+150*bor_sourcePixel_px[1]+29*bor_sourcePixel_px[2]+128)>>8;
    }
}

/* Preserve the border. Compute both [1 2 1] passes before rounding. */
static inline void pixel_smooth_neighborhood3(uint8_t *bor_destination_px,const uint8_t *bor_source_px,int width_px,int height_px) {
    memcpy(bor_destination_px,bor_source_px,width_px);
    memcpy(bor_destination_px+(height_px-1)*width_px,bor_source_px+(height_px-1)*width_px,width_px);
    for (int verticalCoordinate_px=1;verticalCoordinate_px<height_px-1;verticalCoordinate_px++) {
        const uint8_t *bor_sourceRow_px=bor_source_px+verticalCoordinate_px*width_px;
        uint8_t *bor_destinationRow_px=bor_destination_px+verticalCoordinate_px*width_px;
        bor_destinationRow_px[0]=bor_sourceRow_px[0]; bor_destinationRow_px[width_px-1]=bor_sourceRow_px[width_px-1];
        int horizontalCoordinate_px=1;
#ifdef __wasm_simd128__
        for (;horizontalCoordinate_px+8<=width_px-1;horizontalCoordinate_px+=8) {
            const uint8_t *bor_pixel_px=bor_sourceRow_px+horizontalCoordinate_px;
            v128_t middle=pixel_calculate_binomialSum8(bor_pixel_px);
            v128_t neighborSum=wasm_i16x8_add(pixel_calculate_binomialSum8(bor_pixel_px-width_px),pixel_calculate_binomialSum8(bor_pixel_px+width_px));
            v128_t sum=wasm_i16x8_add(neighborSum,wasm_i16x8_add(middle,middle));
            v128_t intensity=wasm_u16x8_shr(wasm_i16x8_add(sum,wasm_i16x8_splat(8)),4);
            wasm_v128_store64_lane(bor_destinationRow_px+horizontalCoordinate_px,wasm_u8x16_narrow_i16x8(intensity,intensity),0);
        }
#endif
        for (;horizontalCoordinate_px<width_px-1;horizontalCoordinate_px++) {
            const uint8_t *bor_pixel_px=bor_sourceRow_px+horizontalCoordinate_px;
            int above=bor_pixel_px[-width_px-1]+2*bor_pixel_px[-width_px]+bor_pixel_px[-width_px+1];
            int currentRowSum=bor_pixel_px[-1]+2*bor_pixel_px[0]+bor_pixel_px[1];
            int below=bor_pixel_px[width_px-1]+2*bor_pixel_px[width_px]+bor_pixel_px[width_px+1];
            bor_destinationRow_px[horizontalCoordinate_px]=(above+2*currentRowSum+below+8)>>4;
        }
    }
}

enum pixel_filter { pixel_original, pixel_localThreshold, pixel_filtered, pixel_lowContrast, pixel_sharpen, pixel_unbiased, pixel_hybridThreshold };

static inline uint8_t pixel_sharpen_pixel(int value,int mean) {
    int level=3*value-2*mean;
    return level<0?0:level>255?255:(uint8_t)level;
}

/* Even before the outgoing row is removed, a column has at most
   (2 * 20 + 2) * 255 = 10710 units. Widen before summing a window. */
static inline void pixel_update_columnSum(uint16_t *bor_columnSum,const uint8_t *bor_sourceRow_px,int width_px,int shouldAdd) {
    int horizontalCoordinate_px=0;
#ifdef __wasm_simd128__
    for (;horizontalCoordinate_px+8<=width_px;horizontalCoordinate_px+=8) {
        v128_t pixel=wasm_u16x8_load8x8(bor_sourceRow_px+horizontalCoordinate_px);
        v128_t accumulator=wasm_v128_load(bor_columnSum+horizontalCoordinate_px);
        wasm_v128_store(bor_columnSum+horizontalCoordinate_px,shouldAdd?wasm_i16x8_add(accumulator,pixel):wasm_i16x8_sub(accumulator,pixel));
    }
#endif
    for (;horizontalCoordinate_px<width_px;horizontalCoordinate_px++) bor_columnSum[horizontalCoordinate_px]+=shouldAdd?bor_sourceRow_px[horizontalCoordinate_px]:-bor_sourceRow_px[horizontalCoordinate_px];
}

#ifdef __wasm_simd128__
/* Four successive window sums from the inclusive prefix of the deltas. */
static inline v128_t pixel_calculate_windowSum4(const uint16_t *bor_enteringColumn,const uint16_t *bor_leavingColumn,int sum) {
    v128_t difference=wasm_i32x4_sub(wasm_u32x4_load16x4(bor_enteringColumn),wasm_u32x4_load16x4(bor_leavingColumn));
    v128_t zero=wasm_i32x4_splat(0);
    difference=wasm_i32x4_add(difference,wasm_i32x4_shuffle(zero,difference,3,4,5,6));
    difference=wasm_i32x4_add(difference,wasm_i32x4_shuffle(zero,difference,2,3,4,5));
    return wasm_i32x4_add(difference,wasm_i32x4_splat(sum));
}

static inline void pixel_enhance_pixel4(uint8_t *bor_output,const uint8_t *bor_source_px,v128_t sumList,int area,int bias,int shouldSharpen) {
    v128_t intensity=wasm_u32x4_extend_low_u16x8(wasm_u16x8_extend_low_u8x16(wasm_v128_load32_zero(bor_source_px)));
    v128_t result;
    if (shouldSharpen) {
        /* At most 41x41 taps. The numerator is an exact binary32 integer,
           and a noninteger quotient is at least 1/1681 from an integer. */
        v128_t numerator=wasm_i32x4_add(sumList,wasm_i32x4_splat(area/2));
        v128_t quotient=wasm_f32x4_div(wasm_f32x4_convert_i32x4(numerator),wasm_f32x4_splat((float)area));
        v128_t mean=wasm_i32x4_trunc_sat_f32x4(quotient);
        result=wasm_i32x4_add(intensity,wasm_i32x4_shl(wasm_i32x4_sub(intensity,mean),1));
    } else {
        v128_t numerator=wasm_i32x4_add(intensity,wasm_i32x4_splat(bias));
        result=wasm_i32x4_ge(wasm_i32x4_mul(numerator,wasm_i32x4_splat(area)),sumList);
        /* Comparison lanes are all ones or all zeros. */
        v128_t bitPattern=wasm_i8x16_shuffle(result,result,0,4,8,12,0,4,8,12,0,4,8,12,0,4,8,12);
        wasm_v128_store32_lane(bor_output,bitPattern,0);
        return;
    }
    v128_t halfWidthResult=wasm_i16x8_narrow_i32x4(result,result);
    wasm_v128_store32_lane(bor_output,wasm_u8x16_narrow_i16x8(halfWidthResult,halfWidthResult),0);
}
#endif

static inline void pixel_filter_window(uint8_t *bor_output,const uint8_t *bor_source_px,int width_px,int height_px,int radius_px,enum pixel_filter kind) {
    const int bias=kind==pixel_unbiased?0:kind==pixel_lowContrast?2:8;
    uint16_t own_columnSum[binding_maximumSamplingSide_px]={0};
    for (int verticalCoordinate_px=-radius_px;verticalCoordinate_px<height_px;verticalCoordinate_px++) {
        if (verticalCoordinate_px+radius_px<height_px) pixel_update_columnSum(own_columnSum,bor_source_px+(verticalCoordinate_px+radius_px)*width_px,width_px,1);
        if (verticalCoordinate_px>radius_px) pixel_update_columnSum(own_columnSum,bor_source_px+(verticalCoordinate_px-radius_px-1)*width_px,width_px,0);
        if (verticalCoordinate_px<0) continue;
        int windowHeight_px=(verticalCoordinate_px+radius_px<height_px?verticalCoordinate_px+radius_px:height_px-1)-(verticalCoordinate_px>radius_px?verticalCoordinate_px-radius_px:0)+1, sum=0;
        for (int horizontalCoordinate_px=-radius_px;horizontalCoordinate_px<width_px;horizontalCoordinate_px++) {
#ifdef __wasm_simd128__
            if (horizontalCoordinate_px>radius_px && horizontalCoordinate_px+4<=width_px-radius_px) {
                v128_t windowSum=pixel_calculate_windowSum4(own_columnSum+horizontalCoordinate_px+radius_px,own_columnSum+horizontalCoordinate_px-radius_px-1,sum);
                pixel_enhance_pixel4(bor_output+verticalCoordinate_px*width_px+horizontalCoordinate_px,bor_source_px+verticalCoordinate_px*width_px+horizontalCoordinate_px,windowSum,(2*radius_px+1)*windowHeight_px,bias,kind==pixel_sharpen);
                sum=wasm_i32x4_extract_lane(windowSum,3);
                horizontalCoordinate_px+=3;
                continue;
            }
#endif
            if (horizontalCoordinate_px+radius_px<width_px) sum+=own_columnSum[horizontalCoordinate_px+radius_px];
            if (horizontalCoordinate_px>radius_px) sum-=own_columnSum[horizontalCoordinate_px-radius_px-1];
            if (horizontalCoordinate_px<0) continue;
            int windowWidth_px=(horizontalCoordinate_px+radius_px<width_px?horizontalCoordinate_px+radius_px:width_px-1)-(horizontalCoordinate_px>radius_px?horizontalCoordinate_px-radius_px:0)+1;
            int intensity=bor_source_px[verticalCoordinate_px*width_px+horizontalCoordinate_px], area=windowWidth_px*windowHeight_px;
            bor_output[verticalCoordinate_px*width_px+horizontalCoordinate_px]=kind==pixel_sharpen ? pixel_sharpen_pixel(intensity,(sum+area/2)/area) :
                (intensity+bias)*area < sum ? 0 : 255;
        }
    }
}

static inline uint8_t pixel_sample_grayscalePixel(const uint8_t *bor_source_px,unsigned width_px,unsigned height_px,double horizontalCoordinate_px,double verticalCoordinate_px) {
    if (!(horizontalCoordinate_px>=0 && horizontalCoordinate_px<width_px-1 && verticalCoordinate_px>=0 && verticalCoordinate_px<height_px-1)) return 255;
    unsigned columnIndex_elem=(unsigned)horizontalCoordinate_px, rowIndex_elem=(unsigned)verticalCoordinate_px;
    const uint8_t *bor_pixel_px=bor_source_px+rowIndex_elem*width_px+columnIndex_elem;
    horizontalCoordinate_px-=columnIndex_elem; verticalCoordinate_px-=rowIndex_elem;
    double upperIntensity=bor_pixel_px[0]+horizontalCoordinate_px*(bor_pixel_px[1]-bor_pixel_px[0]), lowerIntensity=bor_pixel_px[width_px]+horizontalCoordinate_px*(bor_pixel_px[width_px+1]-bor_pixel_px[width_px]);
    return (uint8_t)(upperIntensity+verticalCoordinate_px*(lowerIntensity-upperIntensity)+0.5);
}

#ifdef __wasm_simd128__
/* Each gather reads just the two horizontal neighbours, even at the
   last possible source column. Interpolate both points in binary64. */
static inline v128_t pixel_interpolate_pixel2(const uint8_t *bor_firstPixel,const uint8_t *bor_secondPixel,v128_t horizontalCoordinate_px) {
    v128_t pairList=wasm_v128_load16_lane(bor_firstPixel,wasm_i32x4_splat(0),0);
    pairList=wasm_v128_load16_lane(bor_secondPixel,pairList,2);
    v128_t left=wasm_f64x2_convert_low_i32x4(wasm_v128_and(pairList,wasm_i32x4_splat(255)));
    v128_t right=wasm_f64x2_convert_low_i32x4(wasm_u32x4_shr(pairList,8));
    return wasm_f64x2_add(left,wasm_f64x2_mul(horizontalCoordinate_px,wasm_f64x2_sub(right,left)));
}

/* For a nonnegative integer < 2^32, adding 2^52 leaves that integer
   exactly in the low word of the binary64 significand. */
static inline v128_t pixel_convert_integerBit(v128_t integral) {
    return wasm_f64x2_add(integral,wasm_f64x2_splat(0x1p52));
}

static inline v128_t pixel_blend_pixel2(const uint8_t *bor_firstPixel,const uint8_t *bor_secondPixel,unsigned width_px,v128_t horizontalCoordinate_px,v128_t verticalCoordinate_px) {
    v128_t upperIntensity=pixel_interpolate_pixel2(bor_firstPixel,bor_secondPixel,horizontalCoordinate_px), lowerIntensity=pixel_interpolate_pixel2(bor_firstPixel+width_px,bor_secondPixel+width_px,horizontalCoordinate_px);
    v128_t blendValue=wasm_f64x2_add(upperIntensity,wasm_f64x2_mul(verticalCoordinate_px,wasm_f64x2_sub(lowerIntensity,upperIntensity)));
    return pixel_convert_integerBit(wasm_f64x2_floor(wasm_f64x2_add(blendValue,wasm_f64x2_splat(0.5))));
}

static inline void pixel_sample_pixel2(uint8_t *bor_output,const uint8_t *bor_source_px,unsigned width_px,unsigned height_px,v128_t horizontalCoordinate_px,v128_t verticalCoordinate_px) {
    v128_t zero=wasm_f64x2_splat(0);
    v128_t isHorizontalValid=wasm_v128_and(wasm_f64x2_ge(horizontalCoordinate_px,zero),wasm_f64x2_lt(horizontalCoordinate_px,wasm_f64x2_splat(width_px-1)));
    v128_t isVerticalValid=wasm_v128_and(wasm_f64x2_ge(verticalCoordinate_px,zero),wasm_f64x2_lt(verticalCoordinate_px,wasm_f64x2_splat(height_px-1)));
    v128_t validMask_bit=wasm_v128_and(isHorizontalValid,isVerticalValid);
    if (!wasm_v128_any_true(validMask_bit)) {
        bor_output[0]=bor_output[1]=255;
        return;
    }
    /* A valid lane guarantees at least 2x2 source pixels. Mask the
       other lane to (0,0) before loading and then whiten its result. */
    horizontalCoordinate_px=wasm_v128_and(horizontalCoordinate_px,validMask_bit); verticalCoordinate_px=wasm_v128_and(verticalCoordinate_px,validMask_bit);
    v128_t columnIndex_elem=wasm_f64x2_floor(horizontalCoordinate_px), rowIndex_elem=wasm_f64x2_floor(verticalCoordinate_px);
    v128_t offsetList=wasm_i32x4_add(pixel_convert_integerBit(columnIndex_elem),wasm_i32x4_mul(pixel_convert_integerBit(rowIndex_elem),wasm_i32x4_splat(width_px)));
    const uint8_t *bor_firstPixel=bor_source_px+wasm_i32x4_extract_lane(offsetList,0);
    const uint8_t *bor_secondPixel=bor_source_px+wasm_i32x4_extract_lane(offsetList,2);
    horizontalCoordinate_px=wasm_f64x2_sub(horizontalCoordinate_px,columnIndex_elem); verticalCoordinate_px=wasm_f64x2_sub(verticalCoordinate_px,rowIndex_elem);
    v128_t result=wasm_v128_or(pixel_blend_pixel2(bor_firstPixel,bor_secondPixel,width_px,horizontalCoordinate_px,verticalCoordinate_px),wasm_v128_not(validMask_bit));
    bor_output[0]=wasm_u8x16_extract_lane(result,0);
    bor_output[1]=wasm_u8x16_extract_lane(result,8);
}

static inline v128_t pixel_apply_affineTransform2(const double *bor_coefficient,v128_t horizontalCoordinate_mm,double verticalCoordinate_mm) {
    v128_t horizontalProduct=wasm_f64x2_mul(horizontalCoordinate_mm,wasm_f64x2_splat(bor_coefficient[0]));
    return wasm_f64x2_add(wasm_f64x2_add(horizontalProduct,wasm_f64x2_splat(verticalCoordinate_mm*bor_coefficient[1])),wasm_f64x2_splat(bor_coefficient[2]));
}
#endif

#endif
