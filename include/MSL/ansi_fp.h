#ifndef _MSL_COMMON_ANSI_FP_H
#define _MSL_COMMON_ANSI_FP_H

#define SIGDIGLEN 36

/* A decimal value: sign is 0 for non-negative and non-zero for negative, and
 * sig.text holds sig.length digits as 0..9 byte values, most significant
 * first.  exp is the power of ten of the most significant digit, so the value
 * is 0.<digits> x 10^(exp+1); rounding that carries out of that digit (0.999..
 * -> 1.0..) raises it.  The pad fields only hold the layout together. */
typedef struct decimal {
	char sign;
	char pad1;
	short exp;
	struct {
		unsigned char length;
		unsigned char text[SIGDIGLEN];
		unsigned char pad41;
	} sig;
} decimal;

/* how many significant digits __num2dec is to produce, and in what style */
enum decform_style {
	decform_style_normal,      /* fixed point */
	decform_style_scientific,  /* one digit before the radix point */
	decform_style_engineering  /* exponent is a multiple of 3 */
};

typedef struct decform {
	char style;   /* enum decform_style */
	char unk1;
	short digits; /* significant digits */
} decform;

void __ull2dec(decimal*, unsigned long long);
void __timesdec(decimal*, const decimal*, const decimal*);
void __str2dec(decimal*, const char*, short);
void __two_exp(decimal*, long);
int __equals_dec(const decimal*, const decimal*);
int __less_dec(const decimal*, const decimal*);
void __minus_dec(decimal*, const decimal*, const decimal*);
void __num2dec_internal(decimal*, double);
void __num2dec(const decform*, double, decimal*);
double __dec2num(const decimal*);

#endif
