# Audio DSP transforms: FFT, DCT and block decoders in text_801166C8_

# Audio DSP transforms: FFT, DCT and block decoders in text_801166C8_

The unit `src/auto/text_801166C8_.c` holds the game's audio/texture DSP transforms, built on an Ooura-style in-place complex radix-4 FFT.

## Real FFT and DCT entry points

- [fftReal](../src/auto/text_801166C8_.c "[[fftReal]]") dispatches the Ooura in-place real FFT: it sizes the twiddle and cosine tables on demand ([buildTwiddleTable](../src/auto/text_801166C8_.c "[[buildTwiddleTable]]"), [buildFFTTrigTable](../src/auto/text_801166C8_.c "[[buildFFTTrigTable]]")), then runs the forward pass ([fftForwardTransform](../src/auto/text_801166C8_.c "[[fftForwardTransform]]") + [fftRealForwardFold](../src/auto/text_801166C8_.c "[[fftRealForwardFold]]")) or the inverse pass ([fftFinalCombine](../src/auto/text_801166C8_.c "[[fftFinalCombine]]") + [fftInverseRadix4Core](../src/auto/text_801166C8_.c "[[fftInverseRadix4Core]]")) by length, finishing with a two-point combine.
- [fftDct](../src/auto/text_801166C8_.c "[[fftDct]]") is the DCT twin: same table sizing, but sign-selected symmetry passes replace the folds.
- [buildTwiddleTable](../src/auto/text_801166C8_.c "[[buildTwiddleTable]]") fills the multi-stage twiddle table (header `[0]=n, [1]=1`): the base stage stores interleaved cos/sin pairs at angles `(pi/4)*i/half` and `3*(pi/4)*i/half` plus `0.5/cos` correction entries; every later stage copies the previous stage forward.

## Complex radix-4 stages

- [fftForwardTransform](../src/auto/text_801166C8_.c "[[fftForwardTransform]]") and [fftInverseRadix4Core](../src/auto/text_801166C8_.c "[[fftInverseRadix4Core]]") run one twiddled butterfly stage over the whole array, then split into four quarters recursively ([fftSplitRecursive](../src/auto/text_801166C8_.c "[[fftSplitRecursive]]"), [fftSplitRecursiveMirror](../src/auto/text_801166C8_.c "[[fftSplitRecursiveMirror]]")) or by fixed-size kernels below 0x200 floats ([fftSplitCore](../src/auto/text_801166C8_.c "[[fftSplitCore]]"), [fftSplitCoreMirror](../src/auto/text_801166C8_.c "[[fftSplitCoreMirror]]") with kernels [fft32Butterfly](../src/auto/text_801166C8_.c "[[fft32Butterfly]]"), [fftSplitDirectKernel](../src/auto/text_801166C8_.c "[[fftSplitDirectKernel]]"), [fftSplitSwapKernel](../src/auto/text_801166C8_.c "[[fftSplitSwapKernel]]"), [fftSplitMirrorKernel](../src/auto/text_801166C8_.c "[[fftSplitMirrorKernel]]")), and finish with the bit-reversal permutation ([bitReverseConjugateFFT](../src/auto/text_801166C8_.c "[[bitReverseConjugateFFT]]") for the inverse, conjugating).
- The tail stages that fold the first sample pair and sweep the four-wide butterfly groups from the end of the twiddle table are [fftForwardTransformTail](../src/auto/text_801166C8_.c "[[fftForwardTransformTail]]") and its conjugated inverse twin [fftInverseTransformTail](../src/auto/text_801166C8_.c "[[fftInverseTransformTail]]").

## 8x8 IDCT and coefficient decoding

- [idct8x8Block](../src/auto/text_801166C8_.c "[[idct8x8Block]]") decodes one 8x8 block: dequantize s16 coefficients (products `>>11`), row-wise 1D inverse DCT into a temporary, column-wise pass, rounded 8-bit pixels out at a byte stride. [idct8x8BlockAlt](../src/auto/text_801166C8_.c "[[idct8x8BlockAlt]]") is the register-schedule twin; [decodeIdctBlock](../src/auto/text_801166C8_.c "[[decodeIdctBlock]]") selects a 0x100-byte quantization table slice from `lbl_802F6A40` and tail-calls it.
- [decodeCoefficientBlock](../src/auto/text_801166C8_.c "[[decodeCoefficientBlock]]") decodes a block of 64 quantized transform coefficients from a BitReader8011 bit stream (run/escape codes via RDBIT/RDCOEF/RDSIGN macros) and stores them interlaced into the caller's array — part of the compressed-audio block decoders alongside [decodeBandBlock](../src/auto/text_801166C8_.c "[[decodeBandBlock]]") and [decodeHuffmanBandBlock](../src/auto/text_801166C8_.c "[[decodeHuffmanBandBlock]]").

## AXFX sub-buffer registry

- [axfxRegisterSubBuffer](../src/auto/text_801166C8_.c "[[axfxRegisterSubBuffer]]") registers sub-buffer requests (pointer slot + 32-byte-aligned size) in arrays grown by doubling (capacity `gAxfxBufferCapacity`); [axfxAllocBufferBlock](../src/auto/text_801166C8_.c "[[axfxAllocBufferBlock]]") later allocates one block covering the base region plus every registered request and fills in the pointers. [axfxAllocBlock](../src/auto/text_801166C8_.c "[[axfxAllocBlock]]")/[axfxFreeBlock](../src/auto/text_801166C8_.c "[[axfxFreeBlock]]") provide the 32-byte-aligned allocator with an alignment/mode/free-hook header below the returned pointer.
