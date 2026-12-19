extern double lbl_80560600, lbl_80560608, lbl_80560610, lbl_80560670;
extern double lbl_80560618, lbl_80560620, lbl_80560628, lbl_80560630, lbl_80560638, lbl_80560640;
extern double lbl_80560648, lbl_80560650, lbl_80560658, lbl_80560660, lbl_80560668;
extern double lbl_80560678, lbl_80560680;
extern double lbl_80560688, lbl_80560690, lbl_80560698, lbl_805606A0;
extern double lbl_805606A8, lbl_805606B0, lbl_805606B8, lbl_805606C0, lbl_805606C8, lbl_805606D0;
extern double lbl_805606D8, lbl_805606E0, lbl_805606E8, lbl_805606F0, lbl_805606F8, lbl_80560700, lbl_80560708;
extern int lbl_80558DB0[];
extern double fabs(double);
extern double __fabs(double);
extern double mslSqrt(double);

static const double huge = 1.0e300;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <errno.h>

#define __HI(x) (*(int*)&x)
#define __LO(x) (*(1+(int*)&x))

/* e_pow.c constants (see src/MSL/e_pow.c); unnamed in the game's .sdata2. */
extern double lbl_802EE4D8[];
extern double lbl_805607E8, lbl_805607F0, lbl_805607F8, lbl_80560800, lbl_80560808, lbl_80560810;
extern double lbl_80560818, lbl_80560820, lbl_80560828, lbl_80560830, lbl_80560838, lbl_80560840;
extern double lbl_80560848, lbl_80560850, lbl_80560858, lbl_80560860, lbl_80560868, lbl_80560870;
extern double lbl_80560878, lbl_80560880, lbl_80560888, lbl_80560890, lbl_80560898, lbl_805608A0;
extern double lbl_805608A8, lbl_805608B0, lbl_805608B8, lbl_805608C0, lbl_805608C8, lbl_805608D0;
extern double lbl_805608D8, lbl_805608E0, lbl_805608E8;
extern int lbl_8055D680;
extern double fdlibm_scalbn(int, double);
#define pow_one      lbl_805607E8
#define pow_zero     lbl_805607F0
#define pow_inf      lbl_805607F8 /* huge*huge, folded */
#define pow_half     lbl_80560800
#define pow_third    lbl_80560808
#define pow_quarter  lbl_80560810
#define pow_ivln2_h  lbl_80560818
#define pow_ivln2_l  lbl_80560820
#define pow_ivln2    lbl_80560828
#define pow_two53    lbl_80560830
#define pow_L1       lbl_80560838
#define pow_L2       lbl_80560840
#define pow_L3       lbl_80560848
#define pow_L4       lbl_80560850
#define pow_L5       lbl_80560858
#define pow_L6       lbl_80560860
#define pow_three    lbl_80560868
#define pow_cp_h     lbl_80560870
#define pow_cp_l     lbl_80560878
#define pow_cp       lbl_80560880
#define pow_negone   lbl_80560888
#define pow_huge     lbl_80560890
#define pow_ovt      lbl_80560898
#define pow_tiny     lbl_805608A0
#define pow_lg2_h    lbl_805608A8
#define pow_lg2      lbl_805608B0
#define pow_lg2_l    lbl_805608B8
#define pow_P1       lbl_805608C0
#define pow_P2       lbl_805608C8
#define pow_P3       lbl_805608D0
#define pow_P4       lbl_805608D8
#define pow_P5       lbl_805608E0
#define pow_two      lbl_805608E8
#define pow_bp(k)    pow_tbl[k]
#define pow_dp_h(k)  pow_tbl[2 + (k)]
#define pow_dp_l(k)  pow_tbl[4 + (k)]

static const double
    ln2_hi = 6.93147180369123816490e-01,
    ln2_lo = 1.90821492927058770002e-10,
    two54 = 1.80143985094819840000e+16,
    Lg1 = 6.666666666666735130e-01,
    Lg2 = 3.999999999940941908e-01,
    Lg3 = 2.857142874366239149e-01,
    Lg4 = 2.222219843214978396e-01,
    Lg5 = 1.818357216161805012e-01,
    Lg6 = 1.531383769920937332e-01,
    Lg7 = 1.479819860511658591e-01;

static double zero;


extern double gLog2e;
extern double lbl_80560AD0;
extern double lbl_80560A98;
extern double __kernel_tan(int, double, double);
extern int __ieee754_rem_pio2(double, double *);

/* fdlibm trig argument limits, as the high word of the double (src/MSL/s_sin.c). */
#define trig_pio4_hi 0x3fe921fb /* high word of pi/4; |x| at or below it needs no reduction */
#define trig_inf_hi  0x7ff00000 /* high word of +Inf; |x| at or above it is Inf or NaN */


extern unsigned char __current_locale[];
extern double lbl_805609D8, lbl_805609E0, lbl_805609E8, lbl_805609F0, lbl_805609F8, lbl_80560A00, lbl_80560A08;
/* Map each byte of the NUL-terminated string s in place through the current locale's character table (ASCII 0-127 mapped, high bytes unchanged); used on filenames/paths. */ volatile char mapStringCharTable(unsigned char *s)
{
  unsigned char *locale = __current_locale;
  int c;
  unsigned char *cursor = s;
  unsigned passthrough;
  goto check;
  loop:
  c = (signed char) (*cursor);

  passthrough = 0;
  if ((c < 0) || (c >= 256))
  {
    passthrough = 1;
  }
  *cursor = ((c < 0) || (c >= 256)) ? (c) : (((unsigned char *) (*((unsigned int *) ((*((unsigned int *) (locale + 0x38))) + 0x10))))[c]);
  cursor++;
  check:
  c = (signed char) (*cursor);

  if (c != 0)
  {
    goto loop;
  }
}

int stricmp(unsigned char *str1, unsigned char *str2) {
    /* Compare two strings case-insensitively using the active locale's character mapping table. */
    register int locale;
    register int c1;
    register int c2;
    register signed char sc1;
    register unsigned char skip;
    locale = *(int *)(__current_locale + 0x38);
    for (;;) {
        skip = (c1 = (signed char)*str1, str1++, c1 < 0 || c1 >= 256);
        c1 = (skip != 0) ? c1 : (unsigned char)*(unsigned char *)(*(int *)(locale + 0x10) + c1);
        sc1 = (signed char)c1;
        skip = (c2 = (signed char)*str2, str2++, c2 < 0 || c2 >= 256);
        c2 = (skip != 0) ? c2 : (unsigned char)*(unsigned char *)(*(int *)(locale + 0x10) + c2);
        if (sc1 < (signed char)c2) return -1;
        if (sc1 > (signed char)c2) return 1;
        if (sc1 == 0) return 0;
    }
}

/* strcmp/strncmp thunk: tail-call the locale-aware n-byte string comparator _strcoll. */
void strcollThunk(void) {
    /* Tail-call thunk delegating to _strcoll, a bounded locale-aware case-insensitive string comparison (strnicmp equivalent). */
    _strcoll();
}

extern double mslSqrt(double);

/* MSL e_acos.c constants (see src/MSL/e_acos.c); the game's .sdata2 keeps
 * them unnamed, so alias them to the reference names. */
#define acos_zero      lbl_80560600 /*  0.0: acos(1) */
#define acos_pi        lbl_80560608 /*  pi + 2.0*pio2_lo: acos(-1) */
#define acos_pio2_hi   lbl_80560610 /*  1.57079632679489655800e+00 */
#define acos_pS0       lbl_80560618 /*  1.66666666666666657415e-01 */
#define acos_pS1       lbl_80560620 /* -3.25565818622400915405e-01 */
#define acos_pS2       lbl_80560628 /*  2.01212532134862925881e-01 */
#define acos_pS3       lbl_80560630 /* -4.00555345006794114027e-02 */
#define acos_pS4       lbl_80560638 /*  7.91534994289814532176e-04 */
#define acos_pS5       lbl_80560640 /*  3.47933107596021167570e-05 */
#define acos_one       lbl_80560648 /*  1.0 */
#define acos_qS1       lbl_80560650 /* -2.40339491173441421878e+00 */
#define acos_qS2       lbl_80560658 /*  2.02094576023350569471e+00 */
#define acos_qS3       lbl_80560660 /* -6.88283971605453293030e-01 */
#define acos_qS4       lbl_80560668 /*  7.70381505559019352791e-02 */
#define acos_pio2_lo   lbl_80560670 /*  6.12323399573676603587e-17 */
#define acos_half      lbl_80560678 /*  0.5 */
#define acos_nan       (*(float *)&lbl_80558DB0) /* MSL NAN: a float quiet NaN */
#define acos_sqrt      mslSqrt               /* sqrt(): b __ieee754_sqrt */

/* acos(x), from MSL's e_acos.c: pi/2 - asin(x), evaluated with e_asin.c's
 * rational R(z) = pS(z)/qS(z).  |x| <= 0.5 uses it on x*x directly; past 0.5
 * the argument is folded to z = (1 -+ x)/2 and s = sqrt(z) so the result stays
 * accurate against the endpoints.  |x| > 1 gives NaN, |x| == 1 gives 0 or pi. */
double __ieee754_acos(double x) {
    double z, p, q, r, w, s, c, df;
    int hx, ix;

    hx = __HI(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) { /* |x| >= 1 */
        if (((ix - 0x3ff00000) | __LO(x)) == 0) {
            /* |x|==1 */
            if (hx > 0)
                return acos_zero; /* acos(1) = 0 */
            else
                return acos_pi; /* acos(-1) = pi */
        }
        return acos_nan; /* acos(|x|>1) is NaN */
    }
    if (ix < 0x3fe00000) { /* |x| < 0.5 */
        if (ix <= 0x3c600000)
            return acos_pio2_hi; /* |x| < 2**-57: pi/2 (the + pio2_lo rounds away) */
        z = x * x;
        p = z * (acos_pS0 + z * (acos_pS1 + z * (acos_pS2 + z * (acos_pS3 + z * (acos_pS4 + acos_pS5 * z)))));
        q = acos_one + z * (acos_qS1 + z * (acos_qS2 + z * (acos_qS3 + acos_qS4 * z)));
        r = p / q;
        return acos_pio2_hi - (x - (acos_pio2_lo - x * r));
    } else if (hx < 0) { /* x < -0.5 */
        z = (acos_one + x) * acos_half;
        p = z * (acos_pS0 + z * (acos_pS1 + z * (acos_pS2 + z * (acos_pS3 + z * (acos_pS4 + acos_pS5 * z)))));
        q = acos_one + z * (acos_qS1 + z * (acos_qS2 + z * (acos_qS3 + acos_qS4 * z)));
        s = acos_sqrt(z);
        r = p / q;
        w = r * s - acos_pio2_lo;
        return acos_pi - 2.0 * (s + w);
    } else { /* x > 0.5 */
        z = (acos_one - x) * acos_half;
        s = acos_sqrt(z);
        df = s;
        __LO(df) = 0; /* df = high part of sqrt(z) */
        c = (z - df * df) / (s + df); /* correction so df + c ~ sqrt(z) */
        p = z * (acos_pS0 + z * (acos_pS1 + z * (acos_pS2 + z * (acos_pS3 + z * (acos_pS4 + acos_pS5 * z)))));
        q = acos_one + z * (acos_qS1 + z * (acos_qS2 + z * (acos_qS3 + acos_qS4 * z)));
        r = p / q;
        w = r * s + c;
        return 2.0 * (df + w);
    }
}

/* MSL e_asin.c constants (see src/MSL/e_asin.c); the game's .sdata2 keeps
 * them unnamed, so alias them to the reference names. */
#define asin_pio2_hi lbl_80560688 /*  1.57079632679489655800e+00: pi/2 */
#define asin_pio2_lo lbl_80560690 /*  6.12323399573676603587e-17: pi/2 low bits */
#define asin_huge    lbl_80560698 /*  1.0e+300 */
#define asin_one     lbl_805606A0 /*  1.0 */
#define asin_pS0     lbl_805606A8 /*  1.66666666666666657415e-01 */
#define asin_pS1     lbl_805606B0 /* -3.25565818622400915405e-01 */
#define asin_pS2     lbl_805606B8 /*  2.01212532134862925881e-01 */
#define asin_pS3     lbl_805606C0 /* -4.00555345006794114027e-02 */
#define asin_pS4     lbl_805606C8 /*  7.91534994289814532176e-04 */
#define asin_pS5     lbl_805606D0 /*  3.47933107596021167570e-05 */
#define asin_qS1     lbl_805606D8 /* -2.40339491173441421878e+00 */
#define asin_qS2     lbl_805606E0 /*  2.02094576023350569471e+00 */
#define asin_qS3     lbl_805606E8 /* -6.88283971605453293030e-01 */
#define asin_qS4     lbl_805606F0 /*  7.70381505559019352791e-02 */
#define asin_half    lbl_805606F8 /*  0.5 */
#define asin_pio4_hi lbl_80560708 /*  7.85398163397448278999e-01: pi/4 */
#define asin_nan     (*(float *)&lbl_80558DB0) /* MSL NAN: a float quiet NaN */

/* asin(x), from MSL's e_asin.c: x + x*x^2*R(x^2) with the rational R = pS/qS on
 * [0, 0.5].  Past 0.5 the argument is folded with asin(x) =
 * pi/2 - 2*asin(sqrt((1-x)/2)), evaluated as pio2_hi - (2*(s+s*z*R(z)) - pio2_lo)
 * above 0.975 and through pio4_hi plus the correction c below it.
 * |x| > 1 gives NaN, |x| == 1 gives +-pi/2. */
double __ieee754_asin(x)
double x;
{
    double t, w, p, q, c, r, s;
    int hx, ix;

    hx = __HI(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) { /* |x| >= 1 */
        if (((ix - 0x3ff00000) | __LO(x)) == 0)
            /* asin(1) = +-pi/2 with inexact */
            return asin_pio2_hi * x + asin_pio2_lo * x;
        return asin_nan; /* asin(|x|>1) is NaN */
    } else if (ix < 0x3fe00000) { /* |x| < 0.5 */
        if (ix < 0x3e400000) { /* |x| < 2**-27 */
            if (asin_huge + x > asin_one)
                return x; /* return x with inexact if x != 0 */
        } else
            t = x * x;
        p = t * (asin_pS0 + t * (asin_pS1 + t * (asin_pS2 + t * (asin_pS3 + t * (asin_pS4 + asin_pS5 * t)))));
        q = asin_one + t * (asin_qS1 + t * (asin_qS2 + t * (asin_qS3 + asin_qS4 * t)));
        r = p / q;
        *(volatile double *)&w = r;
        return x + x * r;
    }
    /* 1 > |x| >= 0.5 */
    w = asin_one - __fabs(x);
    t = asin_half * w;
    p = t * (asin_pS0 + t * (asin_pS1 + t * (asin_pS2 + t * (asin_pS3 + t * (asin_pS4 + asin_pS5 * t)))));
    q = asin_one + t * (asin_qS1 + t * (asin_qS2 + t * (asin_qS3 + asin_qS4 * t)));
    s = mslSqrt(t);
    if (ix >= 0x3FEF3333) { /* |x| > 0.975 */
        r = p / q;
        *(volatile double *)&w = r;
        t = asin_pio2_hi - (2.0 * (s + s * r) - asin_pio2_lo);
    } else {
        w = s;
        __LO(w) = 0; /* high part of sqrt(t) */
        c = (t - w * w) / (s + w); /* correction so w + c ~ sqrt(t) */
        r = p / q;
        p = 2.0 * s * r - (asin_pio2_lo - 2.0 * c);
        q = asin_pio4_hi - 2.0 * w;
        t = asin_pio4_hi - (p - q);
    }
    if (hx > 0)
        return t;
    else
        return -t;
}

extern double atan(double);
extern double fabs(double);
extern double __fabs(double);
/* atan2(y, x) - MSL's e_atan2.c (see src/MSL/e_atan2.c for the reference copy
 * with Sun's copyright notice).  The angle of the point (x, y), in radians:
 * the quadrant comes from m = 2*sign(x) + sign(y), the size from atan(|y/x|),
 * and pi/pi_lo are subtracted in two pieces so the result stays accurate near
 * pi.  The special cases follow the C standard:
 *
 *	ATAN2((anything), NaN ) is NaN;
 *	ATAN2(NAN , (anything) ) is NaN;
 *	ATAN2(+-0, +(anything but NaN)) is +-0  ;
 *	ATAN2(+-0, -(anything but NaN)) is +-pi ;
 *	ATAN2(+-(anything but 0 and NaN), 0) is +-pi/2;
 *	ATAN2(+-(anything but INF and NaN), +INF) is +-0 ;
 *	ATAN2(+-(anything but INF and NaN), -INF) is +-pi;
 *	ATAN2(+-INF,+INF ) is +-pi/4 ;
 *	ATAN2(+-INF,-INF ) is +-3pi/4;
 *	ATAN2(+-INF, (anything but,0,NaN, and INF)) is +-pi/2;
 *
 * tiny is added to every exact multiple of pi/4 so that a rounding cannot turn
 * one of those answers into the neighbouring one.  The constants are kept as
 * function-local statics; the compiler pools them in .sdata2. */
double __ieee754_atan2(y, x)
double y, x;
{
    static const double
        tiny = 1.0e-300,
        zero = 0.0,
        pi_o_4 = 7.8539816339744827900E-01, /* 0x3FE921FB, 0x54442D18 */
        pi_o_2 = 1.5707963267948965580E+00, /* 0x3FF921FB, 0x54442D18 */
        pi = 3.1415926535897931160E+00,     /* 0x400921FB, 0x54442D18 */
        pi_lo = 1.2246467991473531772E-16;  /* 0x3CA1A626, 0x33145C07: pi - pi_o_2*2 */

    double z;
    int k, m, hx, hy, ix, iy;
    unsigned lx, ly;

    hx = __HI(x);
    ix = hx & 0x7fffffff;
    lx = __LO(x);
    hy = __HI(y);
    iy = hy & 0x7fffffff;
    ly = __LO(y);
    if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000) ||
        ((iy | ((ly | -ly) >> 31)) > 0x7ff00000)) /* x or y is NaN */
        return x + y;
    if ((hx - 0x3ff00000 | lx) == 0)
        return atan(y);                      /* x=1.0 */
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2*sign(x)+sign(y) */

    /* when y = 0 */
    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1:
            return y; /* atan(+-0,+anything)=+-0 */
        case 2:
            return pi + tiny; /* atan(+0,-anything) = pi */
        case 3:
            return -pi - tiny; /* atan(-0,-anything) =-pi */
        }
    }
    /* when x = 0 */
    if ((ix | lx) == 0)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    /* when x is INF */
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0:
                return pi_o_4 + tiny; /* atan(+INF,+INF) */
            case 1:
                return -pi_o_4 - tiny; /* atan(-INF,+INF) */
            case 2:
                return 3.0 * pi_o_4 + tiny; /*atan(+INF,-INF)*/
            case 3:
                return -3.0 * pi_o_4 - tiny; /*atan(-INF,-INF)*/
            }
        } else {
            switch (m) {
            case 0:
                return zero; /* atan(+...,+INF) */
            case 1:
                return -zero; /* atan(-...,+INF) */
            case 2:
                return pi + tiny; /* atan(+...,-INF) */
            case 3:
                return -pi - tiny; /* atan(-...,-INF) */
            }
        }
    }
    /* when y is INF */
    if (iy == 0x7ff00000)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    /* compute y/x */
    k = (iy - ix) >> 20;
    if (k > 60)
        z = pi_o_2 + 0.5 * pi_lo; /* |y/x| >  2**60 */
    else if (hx < 0 && k < -60)
        z = 0.0; /* |y|/x < -2**60 */
    else
        z = atan(__fabs(y / x)); /* safe to do y/x */
    switch (m) {
    case 0:
        return z; /* atan(+,+) */
    case 1:
        __HI(z) ^= 0x80000000;
        return z; /* atan(-,+) */
    case 2:
        return pi - (z - pi_lo); /* atan(+,-) */
    default:                     /* case 3 */
        return (z - pi_lo) - pi; /* atan(-,-) */
    }
}

// fdlibm's Zero[] = {0.0, -0.0}; Zero[(unsigned)sx >> 31] is sign(x)*0
#define Zero lbl_802EE4C8
extern double Zero[];
/*
 * __ieee754_fmod(x,y)  (fdlibm e_fmod.c)
 * Return x mod y in exact arithmetic: the remainder of x/y with the sign of x,
 * computed on the IEEE-754 bits of x and y as integer words (hx/lx = high/low
 * word of |x|, hy/ly = of |y|, sx = sign bit of x, ix/iy = their exponents).
 * Method: shift and subtract - scale |x| and |y| up to 1.52 fixed point,
 * subtract y from x repeatedly, then renormalise the result.
 */
double __ieee754_fmod(double x, double y) {
    int n, hx, hy, hz, ix, iy, sx, i;
    unsigned int lx, ly, lz;

    hx = __HI(x);   /* high word of x */
    lx = __LO(x);   /* low  word of x */
    hy = __HI(y);   /* high word of y */
    ly = __LO(y);   /* low  word of y */
    sx = hx & 0x80000000; /* sign of x */
    hx ^= sx;       /* |x| */
    hy &= 0x7FFFFFFF; /* |y| */

    /* purge off exception values */
    if (((hy | ly) == 0) ||        /* y = 0, or */
        (hx >= 0x7FF00000) ||      /* x not finite, or */
        ((hy | ((ly | -ly) >> 31)) > 0x7FF00000U)) { /* y is NaN */
        return (x * y) / (x * y);  /* NaN */
    }
    if (hx <= hy) {
        if ((hx < hy) || (lx < ly)) {
            return x;              /* |x| < |y|: return x */
        }
        if (lx == ly) {
            return Zero[(unsigned int)sx >> 31]; /* |x| = |y|: return sign(x)*0 */
        }
    }

    /* determine ix = ilogb(x) */
    if (hx < 0x00100000) { /* subnormal x */
        if (hx == 0) {
            for (ix = -1043, i = lx; i > 0; i <<= 1) {
                ix -= 1;
            }
        } else {
            for (ix = -1022, i = hx << 11; i > 0; i <<= 1) {
                ix -= 1;
            }
        }
    } else {
        ix = (hx >> 20) - 1023;
    }
    /* determine iy = ilogb(y) */
    if (hy < 0x00100000) { /* subnormal y */
        if (hy == 0) {
            for (iy = -1043, i = ly; i > 0; i <<= 1) {
                iy -= 1;
            }
        } else {
            for (iy = -1022, i = hy << 11; i > 0; i <<= 1) {
                iy -= 1;
            }
        }
    } else {
        iy = (hy >> 20) - 1023;
    }

    /* set up {hx,lx}, {hy,ly} and align y to x */
    if (ix >= -1022) {
        hx = 0x00100000 | (0x000FFFFF & hx); /* 1.52 fixed point */
    } else { /* subnormal x, shift x to normal */
        n = -1022 - ix;
        if (n <= 31) {
            hx = (hx << n) | (lx >> (32 - n));
            lx <<= n;
        } else {
            hx = lx << (n - 32);
            lx = 0;
        }
    }
    if (iy >= -1022) {
        hy = 0x00100000 | (0x000FFFFF & hy);
    } else { /* subnormal y, shift y to normal */
        n = -1022 - iy;
        if (n <= 31) {
            hy = (hy << n) | (ly >> (32 - n));
            ly <<= n;
        } else {
            hy = ly << (n - 32);
            ly = 0;
        }
    }

    /* fix point fmod */
    n = ix - iy; /* number of subtract-and-shift steps */
    while (n--) {
        hz = hx - hy; /* x - y, 64 bits */
        lz = lx - ly;
        if (lx < ly) {
            hz -= 1; /* borrow */
        }
        if (hz < 0) { /* x < y: shift x up and try again */
            hx = hx + hx + (lx >> 31);
            lx = lx + lx;
        } else {
            if ((hz | lz) == 0) {
                return Zero[(unsigned int)sx >> 31]; /* exact: sign(x)*0 */
            }
            hx = hz + hz + (lz >> 31); /* x = (x - y) shifted up */
            lx = lz + lz;
        }
    }
    hz = hx - hy;
    lz = lx - ly;
    if (lx < ly) {
        hz -= 1;
    }
    if (hz >= 0) { /* one last subtraction fits */
        hx = hz;
        lx = lz;
    }

    /* convert back to floating value and restore the sign */
    if ((hx | lx) == 0) {
        return Zero[(unsigned int)sx >> 31]; /* sign(x)*0 */
    }
    while (hx < 0x00100000) { /* normalize x */
        hx = hx + hx + (lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }
    if (iy >= -1022) { /* normal output */
        hx = (hx - 0x00100000) | ((iy + 1023) << 20);
        __HI(x) = hx | sx;
        __LO(x) = lx;
    } else { /* subnormal output */
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | ((unsigned int)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            lx = (hx << (32 - n)) | (lx >> n);
            hx = sx;
        } else {
            lx = hx >> (n - 32);
            hx = sx;
        }
        __HI(x) = hx | sx;
        __LO(x) = lx;
    }
    return x; /* exact output */
}
#undef Zero

/*
 * __ieee754_log(x)  (fdlibm e_log.c)
 * Natural logarithm of x.
 * Method:
 *  1. Argument reduction: split the IEEE bits so that x = 2^k * (1+f) with
 *     sqrt(2)/2 <= 1+f < sqrt(2) (hx = high word of x; k is its exponent, and
 *     the mantissa is halved when it is already at or above sqrt(2)).
 *  2. log(1+f) = 2*(s + s^3/3 + s^5/5 + ...) for s = f/(2+f), summed as
 *     R = t1 + t2, a polynomial in z = s*s and w = z*z with the Lg1..Lg7
 *     coefficients; the result is f - s*(f - R), or f - (hfsq - s*(hfsq+R))
 *     with hfsq = f*f/2 when f is large (f outside about [-0.34, 0.29]).
 *  3. k*ln2 is added back as dk*ln2_hi + dk*ln2_lo (split constant) so the
 *     low bits of the exponent term are not lost.
 * Special cases: x = 1 -> 0, x = 0 -> -inf, x < 0 -> NaN with errno = EDOM,
 * subnormals are scaled up by two54 first, and x >= inf returns x+x.
 */
double __ieee754_log(x)
double x;
{
	double hfsq,f,s,z,R,w,t1,t2,dk;
	int k,hx,i,j;
	unsigned lx;

	hx = __HI(x);		/* high word of x */
	lx = __LO(x);		/* low  word of x */

	k=0;
	if (hx < 0x00100000) {			/* x < 2**-1022  */
	    if (((hx&0x7fffffff)|lx)==0)
		return -two54/zero;		/* log(+-0)=-inf */
	    if (hx<0) { errno = EDOM; return (x-x)/zero; }	/* log(-#) = NaN */
	    k -= 54; x *= two54; /* subnormal number, scale up x */
	    hx = __HI(x);		/* high word of x */
	}
	if (hx >= 0x7ff00000) return x+x;	/* NaN or +inf */
	k += (hx>>20)-1023;		/* exponent of x */
	hx &= 0x000fffff;		/* mantissa of x */
	i = (hx+0x95f64)&0x100000;	/* is 1+f >= sqrt(2)/2 ? */
	__HI(x) = hx|(i^0x3ff00000);	/* normalize x or x/2 */
	k += (i>>20);			/* k += 1 if x was halved */
	f = x-1.0;			/* f = (1+f) - 1 */
	if((0x000fffff&(2+hx))<3) {	/* |f| < 2**-20 */
	    if(f==zero) { if(k==0) return zero;  else {dk=(double)k;
				 return dk*ln2_hi+dk*ln2_lo;}
	    }
	    R = f*f*(0.5-0.33333333333333333*f);	/* f tiny: R = f^2/2 - f^3/3 */
	    if(k==0) return f-R; else {dk=(double)k;
	    	     return dk*ln2_hi-((R-dk*ln2_lo)-f);}
	}
 	s = f/(2.0+f);		/* s = f/(2+f); |s| < 1/2 */
	dk = (double)k;
	z = s*s;
	i = hx-0x6147a;		/* check if  f <= -.34 (base) less than 1 */
	w = z*z;
	j = 0x6b851-hx;		/* check if  f >=  .29 (base) more than 1 */
	t1= w*(Lg2+w*(Lg4+w*Lg6));	/* even powers of s */
	t2= z*(Lg1+w*(Lg3+w*(Lg5+w*Lg7)));	/* odd powers of s */
	i |= j;
	R = t2+t1;
	if(i>0) {			/* f large: keep hfsq for accuracy */
	    hfsq=0.5*f*f;
	    if(k==0) return f-(hfsq-s*(hfsq+R)); else
		     return dk*ln2_hi-((hfsq-(s*(hfsq+R)+dk*ln2_lo))-f);
	} else {
	    if(k==0) return f-s*(f-R); else
		     return dk*ln2_hi-((s*(f-R)-dk*ln2_lo)-f);
	}
}

#pragma opt_propagation off
#pragma opt_dead_assignments off
double __ieee754_pow(x, y)
double x, y;
{
    double *pow_tbl = lbl_802EE4D8;
    double z, ax, z_h, z_l, p_h, p_l;
    double y1, t1, t2, r, s, t, u, v, w;
    int i, j, k, yisint, n;
    int hx, hy, ix, iy;
    unsigned lx, ly;

    hx = __HI(x); lx = __LO(x);
    hy = __HI(y); ly = __LO(y);
    ix = hx & 0x7fffffff; iy = hy & 0x7fffffff;

    if ((iy | ly) == 0) return pow_one;

    if (ix > 0x7ff00000 || ((ix == 0x7ff00000) && (lx != 0)) ||
        iy > 0x7ff00000 || ((iy == 0x7ff00000) && (ly != 0)))
        return x + y;

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) yisint = 2;
        else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) yisint = 2 - (j & 1);
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) yisint = 2 - (j & 1);
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0)
                return y - y;
            else if (ix >= 0x3ff00000)
                return (hy >= 0) ? y : pow_zero;
            else
                return (hy < 0) ? -y : pow_zero;
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) return pow_one / x; else return x;
        }
        if (hy == 0x40000000) return x * x;
        if (hy == 0x3fe00000) {
            if (hx >= 0)
                return mslSqrt(x);
        }
    }

    ax = __fabs(x);
    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            if (hy < 0) z = pow_one / (z = ax);
            if (hx < 0) {
                if (((ix - 0x3ff00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                } else if (yisint == 1)
                    z = -z;
            }
            return z;
        }
    }

    if ((((hx >> 31) + 1) | yisint) == 0) {
        lbl_8055D680 = 0x21;
        return *(float *)lbl_80558DB0;
    }

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) return (hy < 0) ? pow_inf : pow_zero;
            if (ix >= 0x3ff00000) return (hy > 0) ? pow_inf : pow_zero;
        }
        if (ix < 0x3fefffff) return (hy < 0) ? pow_inf : pow_zero;
        if (ix > 0x3ff00000) return (hy > 0) ? pow_inf : pow_zero;
        t = x - pow_one;
        w = (t * t) * (pow_half - t * (pow_third - pow_quarter * t));
        u = pow_ivln2_h * t;
        v = pow_ivln2_l * t - pow_ivln2 * w;
        t1 = u + v;
        __LO(t1) = 0;
        t2 = v - (t1 - u);
    } else {
        double ss, s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00100000) { ax *= pow_two53; n -= 53; ix = __HI(ax); }
        n += ((ix) >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988E) k = 0;
        else if (j < 0xBB67A) k = 1;
        else { k = 0; n += 1; ix -= 0x00100000; }
        __HI(ax) = ix;

        u = ax - pow_bp(k);
        v = pow_one / (ax + pow_bp(k));
        ss = u * v;
        s_h = ss;
        __LO(s_h) = 0;
        t_h = pow_zero;
        __HI(t_h) = (0x00080000 + (k << 18)) + (((ix >> 1) | 0x20000000));
        t_l = ax - (t_h - pow_bp(k));
        s_l = v * (t_l * (u - s_h * t_h) - s_h);
        s2 = ss * ss;
        r = s2 * s2 * (pow_L1 + s2 * (pow_L2 + s2 * (pow_L3 + s2 * (pow_L4 + s2 * (pow_L5 + pow_L6 * s2)))));
        r = (s_l * (s_h + ss)) + r;
        s2 = s_h * s_h;
        t_h = pow_three + s2 + r;
        __LO(t_h) = 0;
        t_l = r - ((t_h - pow_three) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * ss;
        p_h = u + v;
        __LO(p_h) = 0;
        p_l = v - (p_h - u);
        z_h = pow_cp_h * p_h;
        z_l = pow_cp_l * p_h + pow_cp * p_l + pow_dp_l(k);
        t = (double)n;
        t1 = (((z_h + z_l) + pow_dp_h(k)) + t);
        __LO(t1) = 0;
        t2 = z_l - (((t1 - t) - pow_dp_h(k)) - z_h);
    }

    s = pow_one;
    if ((((hx >> 31) + 1) | (yisint - 1)) == 0) s = pow_negone;

    y1 = y;
    __LO(y1) = 0;
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    j = __HI(z);
    i = __LO(z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0)
            return pow_huge * (pow_huge * s);
        else {
            if (pow_ovt + p_l > z - p_h) return pow_huge * (pow_huge * s);
        }
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j - 0xc090cc00) | i) != 0)
            return pow_tiny * (pow_tiny * s);
        else {
            if (p_l <= z - p_h) return pow_tiny * (pow_tiny * s);
        }
    }
    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    n = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = pow_zero;
        __HI(t) = (n & ~(0x000fffff >> k));
        n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) n = -n;
        p_h -= t;
    }
    t = p_l + p_h;
    __LO(t) = 0;
    u = pow_lg2_h * t;
    v = pow_lg2 * (p_l - (t - p_h)) + pow_lg2_l * t;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (pow_P1 + t * (pow_P2 + t * (pow_P3 + t * (pow_P4 + pow_P5 * t))));
    r = (z * t1) / (t1 - pow_two) - (w + z * w);
    z = pow_one - (r - z);
    j = __HI(z);
    j += (n << 20);
    if ((j >> 20) <= 0) z = fdlibm_scalbn(n, z);
    else __HI(z) += (n << 20);
    return s * z;
}
#pragma opt_propagation reset
#pragma opt_dead_assignments reset
/* Constants of fdlibm's e_rem_pio2.c (see the reference copy in
 * src/MSL/e_rem_pio2.c); the game keeps them in .sdata2 / .rodata, so they
 * are only reachable through these labels. Aliased with macros -- the game's
 * data symbols cannot be renamed yet -- and #undef'd after the function that
 * uses them so the rest of the file is untouched. */
extern const double lbl_805608F8, lbl_80560900, lbl_80560908, lbl_80560910, lbl_80560918, lbl_80560920, lbl_80560928, lbl_80560930, lbl_80560938, lbl_80560940;
extern const int lbl_802EE508[], lbl_802EE610[];

#define pio2_zero      lbl_805608F8 /*  0.0 */
#define pio2_1         lbl_80560900 /*  0x3FF921FB, 0x54400000: first 33 bits of pi/2 */
#define pio2_1t        lbl_80560908 /*  pi/2 - pio2_1 */
#define pio2_2         lbl_80560910 /*  next 33 bits of pi/2 */
#define pio2_2t        lbl_80560918 /*  pi/2 - (pio2_1+pio2_2) */
#define pio2_half      lbl_80560920 /*  0.5, for rounding t*2/pi to the nearest int */
#define pio2_invpio2   lbl_80560928 /*  53 bits of 2/pi */
#define pio2_3         lbl_80560930 /*  third 33 bits of pi/2 */
#define pio2_3t        lbl_80560938 /*  pi/2 - (pio2_1+pio2_2+pio2_3) */
#define pio2_two24     lbl_80560940 /*  2^24, scales the chunks of x apart */
#define pio2_two_over_pi lbl_802EE508 /* 396 hex digits of 2/pi, 24 bits per int */
#define pio2_npio2_hw  lbl_802EE610 /* high words of n*pi/2, n = 1..32: exact halfway cases */
#pragma push
#pragma opt_common_subs off
/*
 * __ieee754_rem_pio2(x, y) -- fdlibm argument reduction for sin/cos/tan.
 *
 * Reduces x modulo pi/2 and returns the remainder as an unevaluated sum
 * y[0] + y[1]; the return value is the number n of quarter turns, signed like
 * x, with x ~= n*pi/2 + y[0] + y[1].  |x| below pi/4 needs nothing, below
 * 3pi/4 it is one subtraction of pi/2, up to 2^19*pi/2 the 33+33+33-bit
 * pieces of pi/2 are subtracted one round at a time until no bits cancel, and
 * anything larger is split into 24-bit chunks for __kernel_rem_pio2() and the
 * 2/pi table.  See the reference source in src/MSL/e_rem_pio2.c.
 */
int __ieee754_rem_pio2(double x, double *y)
{
	double z,w,t,r,fn;	/* z: x shifted / reduced, r-w: the remainder, fn: n as a double */
	double tx[3];		/* |x| split into three 24-bit chunks for the kernel */
	int e0,i,j,nx,n,hx; register int ix;	/* hx: high word of x, ix: |x| without its sign */

	hx = __HI(x);		/* high word of x */
	ix = hx&0x7fffffff;
	if(ix<=0x3fe921fb)   /* |x| ~<= pi/4 , no need for reduction */
	    {y[0] = x; y[1] = pio2_zero; return 0;}
	if(ix<0x4002d97c) {  /* |x| < 3pi/4, special case with n=+-1 */
	    if(hx>0) { 
		z = x - pio2_1; *(volatile double *)&z = z;	/* keep z rounded to memory */
		if(ix!=0x3ff921fb) { 	/* 33+53 bit pi is good enough */
		    y[0] = z - pio2_1t;
		    y[1] = (z-y[0])-pio2_1t;
		} else {		/* near pi/2, use 33+33+53 bit pi */
		    z -= pio2_2; *(volatile double *)&z = z;
		    y[0] = z - pio2_2t;
		    y[1] = (z-y[0])-pio2_2t;
		}
		return 1;
	    } else {	/* negative x */
		z = pio2_1 + x; *(volatile double *)&z = z;
		if(ix!=0x3ff921fb) { 	/* 33+53 bit pi is good enough */
		    y[0] = pio2_1t + z;
		    y[1] = (z-y[0])+pio2_1t;
		} else {		/* near pi/2, use 33+33+53 bit pi */
		    z += pio2_2; *(volatile double *)&z = z;
		    y[0] = pio2_2t + z;
		    y[1] = (z-y[0])+pio2_2t;
		}
		return -1;
	    }
	}
	if(ix<=0x413921fb) { /* |x| ~<= 2^19*(pi/2), medium size */
	    t  = __fabs(x);
	    n  = (int) (pio2_half+pio2_invpio2*t);	/* nearest number of quarter turns */
	    fn = (double)n;
	    r  = t-pio2_1*fn;
	    w  = pio2_1t*fn;	/* 1st round good to 85 bit */
	    if(n<32&&ix!=pio2_npio2_hw[n-1]) {	/* not an exact n*pi/2 high word */
		y[0] = r-w;	/* quick check no cancellation */
	    } else {
	        j  = ix>>20;	/* exponent of x */
	        y[0] = r-w; 
	        i = j-(((__HI(y[0]))>>20)&0x7ff);	/* bits lost to cancellation */
	        if(i>16) {  /* 2nd iteration needed, good to 118 */
		    t  = r;
		    w  = pio2_2*fn;	
		    r  = t-w;
		    w  = pio2_2t*fn-((t-r)-w);	
		    y[0] = r-w;
		    i = j-(((__HI(y[0]))>>20)&0x7ff);
		    if(i>49)  {	/* 3rd iteration need, 151 bits acc */
		    	t  = r;	/* will cover all possible cases */
		    	w  = pio2_3*fn;	
		    	r  = t-w;
		    	w  = pio2_3t*fn-((t-r)-w);	
		    	y[0] = r-w;
		    }
		}
	    }
	    y[1] = (r-y[0])-w;
	    if(hx<0) 	{y[0] = -y[0]; y[1] = -y[1]; return -n;}
	    else	 return n;
	}
    /* 
     * all other (large) arguments
     */
	if(ix>=0x7ff00000) {		/* x is inf or NaN */
	    y[0]=y[1]=x-x; return 0;
	}
    /* set z = scalbn(|x|,ilogb(x)-23) */
	__LO(z) = __LO(x);
	e0 	= (ix>>20)-1046;	/* e0 = ilogb(z)-23; */
	__HI(z) = ix - (e0<<20);
	for(i=0;i<2;i++) {		/* peel two 24-bit integer chunks off z */
		tx[i] = (double)((int)(z));
		z     = (z-tx[i])*pio2_two24;
	}
	*(volatile double *)&z = z; tx[2] = z;	/* last chunk, through memory */
	nx = 3;
	while(tx[nx-1]==pio2_zero) nx--;	/* skip zero term */
	n  =  __kernel_rem_pio2(tx,y,e0,nx,2,pio2_two_over_pi);
	if(hx<0) {y[0] = -y[0]; y[1] = -y[1]; return -n;}
	return n;
}
#pragma pop
#undef pio2_zero
#undef pio2_1
#undef pio2_1t
#undef pio2_2
#undef pio2_2t
#undef pio2_half
#undef pio2_invpio2
#undef pio2_3
#undef pio2_3t
#undef pio2_two24
#undef pio2_two_over_pi
#undef pio2_npio2_hw
extern double lbl_80560950, lbl_80560958, lbl_80560960, lbl_80560968, lbl_80560970, lbl_80560978, lbl_80560980, lbl_80560988, lbl_80560990;
/* Kernel cosine function: computes cos(x) - 1 + x^2/2 for small x (fdlibm __kernel_cos). */
double __kernel_cos(double x, double y) {
    double a, hz, z, r, qx;
    int ix, hx;

    hx = *(int *)&x;
    ix = hx & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0) return lbl_80560950;
    }
    z = x * x;
    r = z * (lbl_80560958 + z * (lbl_80560960 + z * (lbl_80560968 + z * (lbl_80560970 + z * (lbl_80560978 + lbl_80560980 * z)))));
    if (ix < 0x3fd33333) {
        return lbl_80560950 - (lbl_80560988 * z - (z * r - x * y));
    } else {
        if (ix > 0x3fe90000) {
            qx = lbl_80560990;
        } else {
            ((int *)&qx)[0] = ix - 0x00200000;
            ((int *)&qx)[1] = 0;
        }
        hz = lbl_80560988 * z - qx;
        a = lbl_80560950 - qx;
        return a - (hz - (z * r - x * y));
    }
}

extern int lbl_802EE690[];
extern double lbl_802EE6A0[];
extern double lbl_80560998,lbl_805609C8,lbl_805609A8,lbl_805609A0;
extern double fdlibm_scalbn(int,double);
extern double floor(double);
int __kernel_rem_pio2(double *x,double *y,int e0,int nx,int prec,const int *ipio2)
{
    /* fdlibm kernel: reduce a trig argument x modulo pi/2. Writes the remainder
     * y = x - n*(pi/2) into y[] (y[0], plus y[1]/y[2] at higher precisions),
     * using the 24-bit chunks of 2/pi in ipio2, and returns the quadrant n & 7. */
	int jz,jx,jv,jp,jk,carry,n,iq[20],i,j,k,m,q0,ih;
	double z,fw,f[20],fq[20],q[20];

    /* initialize jk*/
	jk = lbl_802EE690[prec];
	jp = jk;

    /* determine jx,jv,q0, note that 3>q0 */
	jx =  nx-1;
	jv = (e0-3)/24; if(jv<0) jv=0;
	q0 =  e0-24*(jv+1);

    /* set up f[0] to f[jx+jk] where f[jx+jk] = ipio2[jv+jk] */
	j = jv-jx; m = jx+jk;
	for(i=0;i<=m;i++,j++) f[i] = (j<0)? 0.0 : (double) ipio2[j];

    /* compute q[0],q[1],...q[jk] */
	for (i=0;i<=jk;i++) {
	    for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j]; q[i] = fw;
	}

	jz = jk;
recompute:
    /* distill q[] into iq[] reversingly */
	for(i=0,j=jz,z=q[jz];j>0;i++,j--) {
	    fw    =  (double)((int)(5.9604644775390625e-8* z));
	    iq[i] =  (int)(z-16777216.0*fw);
	    z     =  q[j-1]+fw;
	}

    /* compute n */
	z  = fdlibm_scalbn(q0,z);		/* actual value of z */
	z -= 8.0*floor(z*0.125);		/* trim off integer >= 8 */
	n  = (int) z;
	z -= (double)n;
	ih = 0;
	if(q0>0) {	/* need iq[jz-1] to determine n */
	    i  = (iq[jz-1]>>(24-q0)); n += i;
	    iq[jz-1] -= i<<(24-q0);
	    ih = iq[jz-1]>>(23-q0);
	} 
	else if(q0==0) ih = iq[jz-1]>>23;
	else if(z>=0.5) ih=2;

	if(ih>0) {	/* q > 0.5 */
	    n += 1; carry = 0;
	    for(i=0;i<jz ;i++) {	/* compute 1-q */
		j = iq[i];
		if(carry==0) {
		    if(j!=0) {
			carry = 1; iq[i] = 0x1000000- j;
		    }
		} else  iq[i] = 0xffffff - j;
	    }
	    if(q0>0) {		/* rare case: chance is 1 in 12 */
	        switch(q0) {
	        case 1:
	    	   iq[jz-1] &= 0x7fffff; break;
	    	case 2:
	    	   iq[jz-1] &= 0x3fffff; break;
	        }
	    }
	    if(ih==2) {
		z = 1.0 - z;
		if(carry!=0) z -= fdlibm_scalbn(q0,1.0);
	    }
	}

    /* check if recomputation is needed */
	if(z==0.0) {
	    j = 0;
	    for (i=jz-1;i>=jk;i--) j |= iq[i];
	    if(j==0) { /* need recomputation */
		for(k=1;iq[jk-k]==0;k++);   /* k = no. of terms needed */

		for(i=jz+1;i<=jz+k;i++) {   /* add q[jz+1] to q[jz+k] */
		    f[jx+i] = (double) ipio2[jv+i];
		    for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j];
		    q[i] = fw;
		}
		jz += k;
		goto recompute;
	    }
	}

    /* chop off 0.0 terms */
	if(z==0.0) {
	    jz -= 1; q0 -= 24;
	    while(iq[jz]==0) { jz--; q0-=24;}
	} else { /* break z into 24-bit if necessary */
	    z = fdlibm_scalbn(-q0,z);
	    if(z>=16777216.0) { 
		fw = (double)((int)(5.9604644775390625e-8*z));
		iq[jz] = (int)(z-16777216.0*fw);
		jz += 1; q0 += 24;
		iq[jz] = (int) fw;
	    } else iq[jz] = (int) z ;
	}

    /* convert integer "bit" chunk to floating-point value */
	fw = fdlibm_scalbn(q0,1.0);
	for(i=jz;i>=0;i--) {
	    q[i] = fw*(double)iq[i]; fw*=5.9604644775390625e-8;
	}

    /* compute lbl_802EE6A0[0,...,jp]*q[jz,...,0] */
	for(i=jz;i>=0;i--) {
	    for(fw=0.0,k=0;k<=jp&&k<=jz-i;k++) fw += lbl_802EE6A0[k]*q[i+k];
	    fq[jz-i] = fw;
	}

    /* compress fq[] into y[] */
	switch(prec) {
	    case 0:
		fw = 0.0;
		for (i=jz;i>=0;i--) fw += fq[i];
		y[0] = (ih==0)? fw: -fw; 
		break;
	    case 1:
	    case 2:
		fw = 0.0;
		for (i=jz;i>=0;i--) fw += fq[i]; 
		y[0] = (ih==0)? fw: -fw; 
		fw = fq[0]-fw;
		for (i=1;i<=jz;i++) fw += fq[i];
		y[1] = (ih==0)? fw: -fw; 
		break;
	    case 3:	/* painful */
		for (i=jz;i>0;i--) {
		    fw      = fq[i-1]+fq[i]; 
		    fq[i]  += fq[i-1]-fw;
		    fq[i-1] = fw;
		}
		for (i=jz;i>1;i--) {
		    fw      = fq[i-1]+fq[i]; 
		    fq[i]  += fq[i-1]-fw;
		    fq[i-1] = fw;
		}
		for (fw=0.0,i=jz;i>=2;i--) fw += fq[i]; 
		if(ih==0) {
		    y[0] =  fq[0]; y[1] =  fq[1]; y[2] =  fw;
		} else {
		    y[0] = -fq[0]; y[1] = -fq[1]; y[2] = -fw;
		}
	}
	return n&7;
}

/* Kernel sine function on [-pi/4, pi/4]: approximates sin(x+y); if iy is 0, y is treated as zero. */
double __kernel_sin(int iy, double x, double y) {
    double z, v, r;
    int ix;
    z = x;
    ix = *(int *)&z & 0x7fffffff;
    if (ix < 0x3e400000 && (int)x == 0) return x;
    z = x * x;
    v = z * x;
    r = lbl_805609D8 + z * (lbl_805609E0 + z * (lbl_805609E8 + z * (lbl_805609F0 + lbl_805609F8 * z)));
    if (iy == 0)
        return x + v * (lbl_80560A00 + z * r);
    return x - ((z * (lbl_80560A08 * y - v * r) - y) - lbl_80560A00 * v);
}

/* k_tan.c constants (see src/MSL/k_tan.c); unnamed in the game's .sdata2/.rodata. */
extern double lbl_80560A10, lbl_80560A18, lbl_80560A20, lbl_80560A28, lbl_80560A30, lbl_80560A38;
extern double lbl_802EE6E0[];
#define tan_one       lbl_80560A10 /*  1.0 */
#define tan_negone    lbl_80560A18 /* -1.0 */
#define tan_pio4      lbl_80560A20 /*  pi/4 rounded to 33 bits */
#define tan_pio4lo    lbl_80560A28 /*  tail of tan_pio4 */
#define tan_zero      lbl_80560A30 /*  0.0 */
#define tan_two       lbl_80560A38 /*  2.0 */
#define tan_T(i)      lbl_802EE6E0[i] /* x^3, x^5, ... x^27 coefficients of tan */

/* fdlibm FORCE_EVAL: force the value to be rounded through memory as a double. */
#define FORCE_EVAL(_x_) (*(volatile double *)&(_x_) = (_x_))

/*
 * __kernel_tan: kernel tangent on [-pi/4, pi/4] (MSL/fdlibm k_tan.c).
 * x is the argument reduced to that range and y is its tail; iy picks the
 * result: 1 for tan(x), -1 for -1/tan(x).  For |x| >= 0.6744 the angle is
 * re-folded as pi/4 - x and the polynomial result mirrored about 1.
 * The game's MSL source declares __kernel_tan(double x, double y, int iy);
 * PowerPC gives iy r3 and x,y f1,f2 either way, so this order is equivalent.
 */
double __kernel_tan(int iy, double x, double y) {
    double z, r, v, w, s, t, a;
    int ix, hx;

    hx = __HI(x);                             /* high word of x */
    ix = hx & 0x7fffffff;                     /* high word of |x| */
    if (ix < 0x3e300000) {                    /* |x| < 2**-28 */
        if ((int)x == 0) {                    /* x is 0: generate inexact */
            if (((ix | __LO(x)) | (iy + 1)) == 0) {   /* |x|+|y| == 0 && iy == -1 */
                return tan_one / __fabs(x);   /* tan(0) with iy == -1: overflow */
            } else {
                if (iy == 1) return x;        /* tan(x) ~ x */
                else return tan_negone / x;   /* -1/tan(x) ~ -1/x */
            }
        }
    }
    if (ix >= 0x3FE59428) {                   /* |x| >= 0.6744 */
        if (hx < 0) { x = -x; y = -y; }       /* tan is odd */
        z = tan_pio4 - x;                     /* z = pi/4 - x */
        w = tan_pio4lo - y;                   /* w = its tail - y */
        x = z + w;
        FORCE_EVAL(x);
        y = tan_zero;                         /* the tail is folded into x */
    }
    z = x * x;
    FORCE_EVAL(z);
    w = z * z;
    /* x^5*(T[1]+x^2*T[2]+...) split into x^5*(even powers) + x^5*z*(odd ones) */
    r = tan_T(1) + w * (tan_T(3) + w * (tan_T(5) + w * (tan_T(7) + w * (tan_T(9) + w * tan_T(11)))));
    v = z * (tan_T(2) + w * (tan_T(4) + w * (tan_T(6) + w * (tan_T(8) + w * (tan_T(10) + w * tan_T(12))))));
    s = z * x;                                /* s = x^3 */
    r = y + z * (s * (r + v) + y);            /* tan(x+y) ~ tan(x) + (1+x*x)*y */
    r += tan_T(0) * s;
    w = x + r;                                /* w = tan(x) */
    if (ix >= 0x3FE59428) {
        v = (double)iy;                       /* +1 or -1 */
        return (double)(1 - ((hx >> 30) & 2)) * (v - tan_two * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) return w;
    else {
        /* compute -1.0/(x+r) carefully */
        z = w;
        __LO(z) = 0;                          /* z = w without its low bits */
        v = r - (z - x);                      /* v = r - delta, so z+x = w+r */
        t = a = tan_negone / w;               /* a = -1.0/w */
        __LO(t) = 0;
        s = tan_one + t * z;
        return t + a * (s + t * v);
    }
}

extern double lbl_802EE748[];
extern double lbl_80560A48, lbl_80560A50, lbl_80560A58, lbl_80560A60, lbl_80560A68;
/* e_atan.c constants (see src/MSL/e_atan.c); unnamed in the game's .sdata2. */
#define atan_tiny     lbl_80560A48 /*  1.0e-300: raise inexact for tiny |x| */
#define atan_one      lbl_80560A50 /*  1.0 */
#define atan_two      lbl_80560A58 /*  2.0 */
#define atan_1p5      lbl_80560A60 /*  1.5 */
#define atan_negone   lbl_80560A68 /* -1.0 */
#pragma push
#pragma opt_propagation off
/*
 * atan(x): arc tangent in radians (MSL/fdlibm e_atan.c).
 * For |x| >= 7/16 the argument is first folded by one of four identities
 * (id 0..3: (2x-1)/(2+x), (x-1)/(x+1), (x-1.5)/(1+1.5x), -1/x) down to a
 * value below 7/16; the result is atanhi[id] plus a polynomial correction.
 * atan(z) ~ z - z*(s1+s2), where the minimax coefficients aT are split into
 * the even powers (s1, in z) and the odd powers (s2, in z*z); atanhi/atanlo
 * carry the folded angle back to nearly full precision, and folding through
 * FORCE_EVAL keeps the rounded intermediate from being kept in a register.
 */
double atan(double x) {
    static const double atanhi[] = {
        4.63647609000806093515e-01,
        7.85398163397448278999e-01,
        9.82793723247329054082e-01,
        1.57079632679489655800e+00,
    };
    static const double atanlo[] = {
        2.26987774529616870924e-17,
        3.06161699786838301793e-17,
        1.39033110312309984516e-17,
        6.12323399573676603587e-17,
    };
    static const double aT[] = {
        3.33333333333329318027e-01,
       -1.99999999998764832476e-01,
        1.42857142725034663711e-01,
       -1.11111104054623557880e-01,
        9.09088713343650656196e-02,
       -7.69187620504482999495e-02,
        6.66107313738753120669e-02,
       -5.83357013379057348645e-02,
        4.97687799461593236017e-02,
       -3.65315727442169155270e-02,
        1.62858201153657823623e-02,
    };
    double w, s1, s2, z;
    int ix, hx, id;
    hx = __HI(x);                       /* high word of x */
    ix = hx & 0x7fffffff;               /* high word of |x| */
    if (ix >= 0x44100000) {             /* |x| >= 2^66 */
        if (ix > 0x7ff00000 || (ix == 0x7ff00000 && (__LO(x) != 0)))
            return x + x;                           /* NaN */
        if (hx > 0) return atanhi[3] + atanlo[3];   /* atan(+inf) = +pi/2 */
        else        return -atanhi[3] - atanlo[3];  /* atan(-inf) = -pi/2 */
    }
    if (ix < 0x3fdc0000) {              /* |x| < 7/16: no folding needed */
        if (ix < 0x3e200000) {          /* |x| < 2^-27: atan(x) ~ x */
            if (atan_tiny + x > atan_one) return x;
        }
        id = -1;
    } else {
        x = __fabs(x);
        if (ix < 0x3ff30000) {          /* |x| < 1.1875 */
            if (ix < 0x3fe60000) {      /* 7/16 <= |x| < 11/16 */
                id = 0; x = (atan_two * x - atan_one) / (atan_two + x); FORCE_EVAL(x);
            } else {                    /* 11/16 <= |x| < 19/16 */
                id = 1; x = (x - atan_one) / (atan_one + x); FORCE_EVAL(x);
            }
        } else {
            if (ix < 0x40038000) {      /* |x| < 2.4375 */
                id = 2; x = (x - atan_1p5) / (atan_one + atan_1p5 * x); FORCE_EVAL(x);
            } else {                    /* 2.4375 <= |x| < 2^66 */
                id = 3; x = atan_negone / x; FORCE_EVAL(x);
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0) return x - x * (s1 + s2);           /* no folding: direct series */
    else {
        z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
        return (hx < 0) ? -z : z;
    }
}
#pragma pop
double ceil(double x) {
    /* fdlibm-style ceil: rounds x up to an integer value, raising inexact for non-integer
       finite inputs and handling signed zero, subnormals, infinities, and NaN via bit-level
       exponent/mantissa manipulation. */
    int i0, i1, j0;
    unsigned i, j;
    union { double d; int w[2]; } u;
    u.d = x;
    i0 = u.w[0];
    i1 = u.w[1];
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {	/* raise inexact if x != 0 */
            if (huge + x > 0.0) {	/* return 0*sign(x) if |x|<1 */
                if (i0 < 0) { i0 = 0x80000000; i1 = 0; }
                else if ((i0 | i1) != 0) { i0 = 0x3ff00000; i1 = 0; }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) return x;	/* x is integral */
            if (huge + x > 0.0) {	/* raise inexact flag */
                if (i0 > 0) i0 += (0x00100000) >> j0;
                i0 &= (~i); i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return x + x;	/* inf or NaN */
        else return x;		/* x is integral */
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0) return x;	/* x is integral */
        if (huge + x > 0.0) {		/* raise inexact flag */
            if (i0 > 0) {
                if (j0 == 20) i0 += 1;
                else {
                    j = i1 + (1 << (52 - j0));
                    if (j < i1) i0 += 1;	/* got a carry */
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    u.w[0] = i0;
    u.w[1] = i1;
    return u.d;
}

#pragma dont_inline on
double copysign(double x, double y) {
    /* Return x with y's sign bit (big-endian double: word 0 holds sign+exponent). */
    union { double d; unsigned int i[2]; } signDonor, result;
    result.d = x;
    signDonor.d = y;
    result.i[0] = (result.i[0] & 0x7fffffff) | (signDonor.i[0] & 0x80000000);
    return result.d;
}
#pragma dont_inline reset

extern double lbl_80560A80;
extern double __kernel_cos(double, double);
extern double __kernel_sin(int, double, double);
__declspec(section ".sdata") extern double lbl_80560A80;
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
double cos(double x) {
    /* fdlibm cos: cosine of x. For |x| <= pi/4 call the kernel directly; Inf/NaN yields NaN;
       otherwise reduce with __ieee754_rem_pio2 (y = quotient and remainder) and select the
       cos/sin kernel and sign from the quadrant n & 3. */
    double y[2], z = 0.0;
    int n, ix;
    ix = __HI(x);
    ix &= 0x7fffffff;
    if (ix <= trig_pio4_hi) return __kernel_cos(x, z);	/* |x| ~< pi/4 */
    else if (ix >= trig_inf_hi) return x - x;			/* cos(Inf or NaN) is NaN */
    else {
        n = __ieee754_rem_pio2(x, y);		/* argument reduction needed */
        switch (n & 3) {
        case 0: return __kernel_cos(y[0], y[1]);
        case 1: return -__kernel_sin(1, y[0], y[1]);
        case 2: return -__kernel_cos(y[0], y[1]);
        default: return __kernel_sin(1, y[0], y[1]);
        }
    }
}
#pragma pop
double floor(double x) {
    /* fdlibm-style floor: rounds x down to an integer value, raising inexact for non-integer
       finite inputs and handling signed zero, subnormals, infinities, and NaN via bit-level
       exponent/mantissa manipulation. */
    int i0, i1, j0;
    unsigned i, j;
    union { double d; int w[2]; } u;
    u.d = x;
    i0 = u.w[0];
    i1 = u.w[1];
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {	/* raise inexact if x != 0 */
            if (huge + x > 0.0) {	/* return 0*sign(x) if |x|<1 */
                if (i0 >= 0) { i0 = i1 = 0; }
                else if (((i0 & 0x7fffffff) | i1) != 0) { i0 = 0xbff00000; i1 = 0; }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) return x;	/* x is integral */
            if (huge + x > 0.0) {	/* raise inexact flag */
                if (i0 < 0) i0 += (0x00100000) >> j0;
                i0 &= (~i); i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return x + x;	/* inf or NaN */
        else return x;		/* x is integral */
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0) return x;	/* x is integral */
        if (huge + x > 0.0) {		/* raise inexact flag */
            if (i0 < 0) {
                if (j0 == 20) i0 += 1;
                else {
                    j = i1 + (1 << (52 - j0));
                    if (j < i1) i0 += 1;	/* got a carry */
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    u.w[0] = i0;
    u.w[1] = i1;
    return u.d;
}

/* Split x into a normalized fraction in [0.5, 1) and a power of two stored in *exponent (MSL/fdlibm s_frexp.c); zero, inf and NaN are returned unchanged with exponent 0. */ double frexp(double x, int *exponent) {
    int hx, ix, lx;
    hx = __HI(x);
    ix = 0x7fffffff & hx;
    lx = __LO(x);
    *exponent = 0;
    if (ix >= 0x7ff00000 || ((ix | lx) == 0))
        return x;
    if (ix < 0x00100000) {
        const double two54 = 1.8014398509481984e16;
        *exponent = -54;
        x *= two54;
        hx = __HI(x);
        ix = hx & 0x7fffffff;
    }
    *exponent += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    __HI(x) = hx;
    return x;
}

extern int __fpclassifyd(double);
extern double copysign(double, double);
extern double lbl_80560AA0, lbl_80560AA8, lbl_80560AB0, lbl_80560AB8, lbl_80560AC0;
#pragma dont_inline copysign
/* Scales a floating-point value by an integer power of two (C ldexp). */
double ldexp(double x, int n) {
    int exp;
    int hx, lx;

    if (__fpclassifyd(x) <= 2 || lbl_80560AA0 == x)
        return x;

    hx = *(int *)&x;
    lx = ((int *)&x)[1];
    exp = (hx >> 20) & 0x7FF;

    if (exp == 0) {
        if ((lx | (hx & 0x7FFFFFFF)) == 0)
            return x;
        x *= lbl_80560AA8;
        hx = *(int *)&x;
        exp = ((hx >> 20) & 0x7FF) - 0x36;
        if (n < -50000)
            return lbl_80560AB0 * x;
    }

    if (exp == 0x7FF)
        return x + x;

    exp += n;
    if (exp > 0x7FE)
        return lbl_80560AB8 * copysign(lbl_80560AB8, x);

    if (exp > 0) {
        *(int *)&x = (hx & 0x800FFFFF) | (exp << 20);
        return x;
    }

    if (exp <= -0x36) {
        if (n > 50000)
            return lbl_80560AB8 * copysign(lbl_80560AB8, x);
        return lbl_80560AB0 * copysign(lbl_80560AB0, x);
    }

    exp += 0x36;
    *(int *)&x = (hx & 0x800FFFFF) | (exp << 20);
    return lbl_80560AC0 * x;
}
__declspec(section ".sdata") extern double lbl_80560AC8;
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
/* sin(x) -- MSL/fdlibm s_sin.c. Sine of x: |x| <= pi/4 goes straight to the
   kernel, Inf/NaN give NaN, anything else is reduced by __ieee754_rem_pio2 to
   y[0]+y[1] in [-pi/4, pi/4] with n = the number of quarter turns (n&3 picks
   sin/cos and the sign). __kernel_sin's first argument is its iy flag: 1 when
   the double after it is the tail of x, 0 when that double is just a zero. */
double sin(double x) {
    double y[2], z = 0.0;
    int ix, n;
    ix = __HI(x);
    ix &= 0x7fffffff;
    if (ix <= trig_pio4_hi) return __kernel_sin(0, x, z);	/* |x| ~< pi/4 */
    else if (ix >= trig_inf_hi) return x - x;			/* sin(Inf or NaN) is NaN */
    else {
        n = __ieee754_rem_pio2(x, y);		/* argument reduction needed */
        switch (n & 3) {
        case 0: return __kernel_sin(1, y[0], y[1]);
        case 1: return __kernel_cos(y[0], y[1]);
        case 2: return -__kernel_sin(1, y[0], y[1]);
        default: return -__kernel_cos(y[0], y[1]);
        }
    }
}
#pragma pop
#pragma push
#pragma scheduling on
/* tan(x) -- MSL/fdlibm s_tan.c. Tangent of x: |x| <= pi/4 goes straight to the
   kernel with iy = 1, Inf/NaN give NaN, anything else is reduced by
   __ieee754_rem_pio2 to y[0]+y[1] in [-pi/4, pi/4] with n = the number of
   quarter turns; iy = 1 - 2*(n&1) is -1 for the odd ones, so the kernel
   returns -1/tan(y) and the signs come out right for odd quadrants. */
double __ieee754_tan(double x) {
    double y[2], z = 0.0;
    int ix, n;
    ix = __HI(x);
    ix &= 0x7fffffff;
    if (ix <= trig_pio4_hi) return __kernel_tan(1, x, z);	/* |x| ~< pi/4 */
    else if (ix >= trig_inf_hi) return x - x;			/* tan(Inf or NaN) is NaN */
    else {
        n = __ieee754_rem_pio2(x, y);		/* argument reduction needed */
        return __kernel_tan(1 - ((n & 1) << 1), y[0], y[1]);
    }
}

extern double __ieee754_acos(double);

/* MSL acos() wrapper: tail-call the fdlibm arccosine kernel on x. */
double fn_8002EFA8(double x) {
    /* MSL libm alias: arcosine, forwarded to the core __ieee754_acos implementation. */
    return __ieee754_acos(x);
}

/* MSL asin() wrapper: tail-call the fdlibm arcsine kernel on x. */
double fn_8002EFAC(double x) {
    return __ieee754_asin(x);
}

/* MSL atan2() wrapper: tail-call the fdlibm two-argument arctangent kernel. */
double atan2Thunk(double y, double x) {
    /* MSL atan2() wrapper: tail-call the fdlibm two-argument arcsine kernel. */
    return __ieee754_atan2(y, x);
}

extern double __ieee754_fmod(double, double);

/* MSL fmod() wrapper: tail-call the fdlibm floating-point remainder kernel on x and y. */
double fn_8002EFB4(double x, double y) {
    /* MSL fmod() wrapper: tail-call the fdlibm floating-point remainder kernel. */
    return __ieee754_fmod(x, y);
}

/* MSL log() wrapper: tail-call the fdlibm natural-logarithm kernel (x arrives in f1). */
double mslLog(void) {
    /* MSL log() wrapper: tail-call __ieee754_log; the argument rides in f1
     * through the tail call because the kernel has no ANSI prototype here. */
    return __ieee754_log();
}

/* MSL pow() wrapper: tail-call the fdlibm power kernel on x and y. */
double fn_8002EFBC(double x, double y) {
    /* MSL pow() wrapper: tail-call the fdlibm x-to-the-y kernel. */
    return __ieee754_pow(x, y);
}

/* IEEE 754 double fields as MSL's e_sqrt.c uses them: a double is the word pair
 * __HI(x):__LO(x), the high word carrying the sign, an 11-bit biased exponent
 * and the top 20 bits of the mantissa.  one and tiny are e_sqrt.c's statics;
 * CodeWarrior folds both straight into the literal pool, so they stay macros. */
#define dbl_sign      0x80000000 /* sign bit of the high word */
#define dbl_exp       0x7ff00000 /* exponent field */
#define dbl_exp_shift 20         /* mantissa bits kept in the high word */
#define dbl_exp_one   0x3fe00000 /* exponent field of a value in [1,2) */
#define dbl_frac      0x000fffff /* mantissa bits of the high word */
#define dbl_unit      0x00100000 /* leading bit of a normalized mantissa */
#define dbl_topbit    0x00200000 /* first moving bit r: just above that bit */
#define dbl_bias      1023       /* exponent bias */
#define dbl_one       1.0
#define dbl_tiny      1.0e-300   /* small enough for one to round it away */
#define dbl_nan       *(float *)&__float_nan /* MSL NAN: a float quiet NaN */

extern unsigned long __float_nan[];
/* __ieee754_sqrt(x) - MSL's fdlibm square root (e_sqrt.c), which the Gekko
 * needs because it has no fsqrt: the correctly rounded root is built bit by
 * bit in integer arithmetic.
 *  1. Normalization: x is scaled by an even power of two up to y in [1,4), so
 *     sqrt(x) = 2^k * sqrt(y); m keeps k.
 *  2. Bit by bit: with s = 2*q (q = sqrt(y) truncated to i bits) the test
 *     q + 2^-(i+1) <= y rewrites as s + 2^-(i+1) <= y, so each bit of the root
 *     comes from one compare and one subtract.  y shifts left a bit per round
 *     in ix0:ix1 while the 53 bits of the root collect in q:q1, r being the bit
 *     under test (22 rounds in the high word, then 31 in the low one).
 *  3. Rounding: what is left of y after those bits, together with one more bit,
 *     says whether the root is exact; the hardware's rounding direction is read
 *     back by adding and subtracting tiny to one.
 * sqrt(+-0) = +-0, sqrt(inf) = inf, and sqrt(-ve) / sqrt(NaN) = sNaN, the last
 * two with errno = EDOM.
 */
double __ieee754_sqrt(double x)
{
    double z;                    /* the root */
    int sign = (int)dbl_sign;    /* the sign bit, as a mask */
    unsigned r, t1, s1, ix1, q1; /* moving bit, trial, 2*root, low word of x and of the root */
    int ix0, s0, q, m, t, i;     /* high word of x, 2*root, root, exponent, trial, shift */

    ix0 = __HI(x); /* high word of x */
    ix1 = __LO(x); /* low word of x */

    /* take care of Inf and NaN */
    if ((ix0 & dbl_exp) == dbl_exp) {
        errno = EDOM;
        return x * x + x; /* sqrt(NaN)=NaN, sqrt(+inf)=+inf, sqrt(-inf)=sNaN */
    }
    /* take care of zero */
    if (ix0 <= 0) {
        if (((ix0 & (~sign)) | ix1) == 0) return x; /* sqrt(+-0) = +-0 */
        else if (ix0 < 0) {
            errno = EDOM;
            return dbl_nan; /* sqrt(-ve) = sNaN */
        }
    }
    /* normalize x */
    m = (ix0 >> dbl_exp_shift);
    if (m == 0) { /* subnormal x: lift it 21 bits at a time, then bit by bit */
        while (ix0 == 0) {
            m -= 21;
            ix0 |= (ix1 >> 11);
            ix1 <<= 21;
        }
        for (i = 0; (ix0 & dbl_unit) == 0; i++) ix0 <<= 1;
        m -= i - 1;
        ix0 |= (ix1 >> (32 - i));
        ix1 <<= i;
    }
    m -= dbl_bias; /* unbias exponent */
    ix0 = (ix0 & dbl_frac) | dbl_unit;
    if (m & 1) { /* odd m: double x to make it even */
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
    }
    m >>= 1; /* m = [m/2] */

    /* generate sqrt(x) bit by bit */
    ix0 += ix0 + ((ix1 & sign) >> 31);
    ix1 += ix1;
    q = q1 = s0 = s1 = 0; /* [q,q1] = sqrt(x) */
    r = dbl_topbit;       /* r = moving bit from right to left */

    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    r = sign; /* the same again down the low word's 31 bits */
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if ((t < ix0) || ((t == ix0) && (t1 <= ix1))) {
            s1 = t1 + r;
            if (((t1 & sign) == sign) && (s1 & sign) == 0) s0 += 1; /* s1 carried over */
            ix0 -= t;
            if (ix1 < t1) ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    /* use floating add to find out rounding direction */
    if ((ix0 | ix1) != 0) { /* a remainder is left: the root is not exact */
        z = dbl_one - dbl_tiny; /* trigger inexact flag */
        if (z >= dbl_one) {
            z = dbl_one + dbl_tiny;
            if (q1 == (unsigned)0xffffffff) { q1 = 0; q += 1; }
            else if (z > dbl_one) { /* rounds up */
                if (q1 == (unsigned)0xfffffffe) q += 1;
                q1 += 2;
            } else
                q1 += (q1 & 1); /* rounds to even */
        }
    }
    ix0 = (q >> 1) + dbl_exp_one; /* the 53-bit root back into a double */
    ix1 = q1 >> 1;
    if ((q & 1) == 1) ix1 |= sign;
    ix0 += (m << dbl_exp_shift); /* times 2^m */
    __HI(z) = ix0;
    __LO(z) = ix1;
    return z;
}

/* Base-2 logarithm: scale the caller's natural log (passed in f1 to the no-arg ln wrapper) by log2(e) = 1/ln(2). */
/* Base-2 logarithm: take the natural log of the argument left in f1 by the caller (mslLog) and scale it by log2(e) = 1/ln(2). */ double mslLog2(void) {
    return gLog2e * mslLog();
}

/* MSL nan(): a stub that ignores the tag and just returns (the caller leaves a quiet NaN in f1). */
double fn_8002F230(const char *tagp) {
    /* MSL nan() placeholder: accepts a NaN tag but does nothing (just returns). */
}

extern double lbl_80560600, lbl_80560608, lbl_80560610, lbl_80560670;
extern double lbl_80560618, lbl_80560620, lbl_80560628, lbl_80560630, lbl_80560638, lbl_80560640;
extern double lbl_80560648, lbl_80560650, lbl_80560658, lbl_80560660, lbl_80560668;
extern double lbl_80560678, lbl_80560680;
extern double __ieee754_sqrt(double);
/* MSL sqrt() wrapper: tail-call the fdlibm square-root kernel on x. */
double mslSqrt(double x) {
    /* MSL sqrt() wrapper: tail-call the fdlibm square-root kernel. */
    return __ieee754_sqrt(x);
}

