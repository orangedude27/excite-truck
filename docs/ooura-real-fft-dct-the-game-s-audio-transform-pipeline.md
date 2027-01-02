# Ooura real FFT/DCT: the game's audio transform pipeline

The game carries its own copy of Ooura's in-place real-sequence FFT/DCT in
`src/auto/text_801166C8_.c`, used to decode its packed-bandwidth audio codec.
Two entry points share the same table machinery:

- [fftDct](../src/auto/text_801166C8_.c "[[fftDct]]") (`sign >= 0` forward, `sign < 0` inverse, DCT symmetry): a two-point
  pre/post pass applies the DCT even/odd symmetry, then the complex core runs
  ([fftForwardTransform](../src/auto/text_801166C8_.c "[[fftForwardTransform]]") / [fftInverseRadix4Core](../src/auto/text_801166C8_.c "[[fftInverseRadix4Core]]")), and the real-FFT folds
  ([fftRealForwardFold](../src/auto/text_801166C8_.c "[[fftRealForwardFold]]"), [fftFinalCombine](../src/auto/text_801166C8_.c "[[fftFinalCombine]]"), [fftRealPairFold](../src/auto/text_801166C8_.c "[[fftRealPairFold]]")) pack the
  half-size complex result into a full real spectrum (or unpack it in reverse).
- [fftReal](../src/auto/text_801166C8_.c "[[fftReal]]") (direction `>= 0` forward, `< 0` inverse): the plain real FFT,
  same stages with slightly different two-point scaling (the inverse first pair
  goes through the constant `lbl_80561210`).

Both take an `info` block (the `params` argument): `info[0]` is the twiddle-table
length in words, `info[1]` the cosine-table length, and `info + 8` the bit-reversal
map passed to the complex stages. The `tables`/`work` argument is a float buffer
holding the twiddle table first, then the cosine table after it. Tables are rebuilt
lazily when too small: [buildTwiddleTable](../src/auto/text_801166C8_.c "[[buildTwiddleTable]]") builds the twiddle table (also writing the
size back into `info[0]`), and [buildFFTTrigTable](../src/auto/text_801166C8_.c "[[buildFFTTrigTable]]") builds the sine/cosine table
(`header[1] = n`, `table[0] = cos(pi/4)`, `table[half] = 0.5*cos(pi/4)`, then
`0.5*cos(angle*i)` entries).

The fold passes are the real-FFT trick: for each sample `j` they pair it with its
mirror `n-j`, rotate the difference by the twiddle `(0.5 - cos[m-kk], cos[kk])`
([fftFinalCombine](../src/auto/text_801166C8_.c "[[fftFinalCombine]]"), [fftRealForwardFold](../src/auto/text_801166C8_.c "[[fftRealForwardFold]]")), and [fftRealPairFold](../src/auto/text_801166C8_.c "[[fftRealPairFold]]") does the
final DCT-style combine with `wk1 = c[k]-c[n-k]`, `wk2 = c[k]+c[n-k]`, scaling the
Nyquist bin by `c[0]`. [fftRadix2Butterfly](../src/auto/text_801166C8_.c "[[fftRadix2Butterfly]]") is the n==4 base case.

The consumer is the codec frame decoder `fn_8011B2AC`: it reads per-channel packed
floats ([decodePackedFloat](../src/auto/text_801166C8_.c "[[decodePackedFloat]]")), band factors and run-length coefficients, fills a
4096-float buffer, then calls `fftDct(size, 1, ...)` when `flags & 1` or
`fftReal(size, -1, ...)` otherwise, before mixing the buffer to output.
