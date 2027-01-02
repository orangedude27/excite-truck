# MSL printf float conversion: the %e/%f/%g pipeline

# MSL printf float conversion: the %e/%f/%g pipeline

The game's `sprintf`/`snprintf` family is Metrowerks Standard Library (MSL) code
compiled into the ROM. [\_\_pformatter\_800269DC](../src/auto/text_800269DC.c "[[__pformatter_800269DC]]") is its core: it scans the format
string, parses each `print_format` (fields from `include/MSL/print_format.h`) and
dispatches to the integer or float converters, emitting through a WriteProc
callback. The float converters live in `src/auto/text_8002620C.c` and friends;
this page describes the `%e`/`%E`/`%f`/`%F`/`%g`/`%G` path. (The game's own HUD
number formatting is a separate system — see
[[locale-and-on-screen-text-formatting-languages-message-table|Locale and on-screen text formatting]].)

## Buffer contract

`__pformatter` gives each conversion a 512-byte field and passes the converter the
address one past its end (`buff + 512`); `float2str_8002620C` (0x8002620C) builds
the text **backwards** from that end and returns the first character written, or 0
when the result cannot fit. `MAX_FLOAT_PRECISION` (509) caps the digit count; a
precision larger than that returns 0 immediately. The radix character comes from
the locale's `lconv.decimal_point` byte (`__lconv`).

## Digit generation: __num2dec / __num2dec_internal

`float2str` asks for 32 significant digits (`form.digits = 0x20`, style
`decform_style_normal`) and calls `__num2dec` (0x8002387C), which delegates to
`__num2dec_internal` (0x80023718): a NaN/inf/zero value is marked in the first
digit byte instead of a value (`0x4E` = 'N', `0x49` = 'I', 0 = zero), otherwise
the double is split with `frexp`/`ldexp` into an exact 53-bit integer, converted
by `__ull2dec`, and scaled by a power-of-two `decimal` built with `__two_exp` and
`__timesdec`, yielding up to `SIGDIGLEN` (36) exact decimal digits. `__num2dec`
then rounds the digit string to the requested precision — the digit past the last
kept one decides: >5 up, <5 down, an exact 5 with only zeros after it rounds
**half-to-even** — pads to the precision, converts the digits to ASCII and leaves
`dec.exp` counting from the most significant digit (value = 0.`digits` × 10^(exp+1),
`decimal` in `include/MSL/ansi_fp.h`).

## float2str_8002620C

Trailing zeros are trimmed first (each trim bumps `exp`). A leading 'I' prints
`inf`/`INF` (and `-inf`/`-INF` when negative), a leading 'N' prints
`nan`/`NAN`; upper case follows the case of the format character via the locale
`isupper` table. Then:

- **%g/%G** — if more significant digits than `precision`, `round_decimal` trims
  them. If `exp < -4` or `exp >= precision` the number is re-rendered as %e/%E
  (with `#`, precision is one less for the radix digit); otherwise as %f/%F with
  precision = digits after the point (clamped at 0, or `precision - exp - 1` with
  `#`).
- **%e/%E** — scientific: at least two exponent digits with an explicit sign, the
  conversion character as the exponent marker, fraction zero-padded to
  `precision`.
- **%f/%F** — fixed point: `int_digits = exp + 1` (min 0), fraction digits
  derived from `exp` and `sig.length`; if the exact fraction is longer than
  `precision`, `round_decimal` rounds it. Both parts are zero-padded; a value
  with no integer digits prints a single `0`.

The radix character is emitted only when a fraction is shown (`precision != 0`
or `#`). Sign: `-` when negative, `+` with `sign_always`, a space with
`space_holder`. Digit-count overflow beyond `MAX_FLOAT_PRECISION` returns 0.

## round_decimal (0x800260E4)

Shared rounding helper: shortens `dec.sig` to `new_length` digits, rounding the
last kept digit up when the first dropped one is >5, and on an exact 5 only when
the kept digit is odd or a non-zero digit follows (half-to-even); carries ripple
through 9s, a carry out of the top leaves `1` with `exp` bumped, rounding
everything away leaves `0`, and newly exposed trailing zeros are trimmed.

## Related

`%a`/`%A` (hex float) goes to `double2hex` (0x80025D1C), which uses the same
`__num2dec` front end. The wide-character twin in MSL (`wprintf`) is not linked
into this game's text paths beyond what MSL pulls in.
