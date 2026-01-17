#include <stdint.h>
#include <string.h>

#include "s21_decimal.h"

typedef struct {
  uint32_t bits[6];
} big_decimal;

static void big_zero(big_decimal* d) {
  for (int i = 0; i < 6; i++) d->bits[i] = 0;
}

static void decimal_to_big(s21_decimal d, big_decimal* b) {
  big_zero(b);
  b->bits[0] = (uint32_t)d.bits[0];
  b->bits[1] = (uint32_t)d.bits[1];
  b->bits[2] = (uint32_t)d.bits[2];
}

static int big_mul_10(big_decimal* b) {
  uint64_t carry = 0;
  for (int i = 0; i < 6; i++) {
    uint64_t val = (uint64_t)b->bits[i] * 10 + carry;
    b->bits[i] = (uint32_t)val;
    carry = val >> 32;
  }
  return carry != 0;
}

static int big_cmp(big_decimal a, big_decimal b) {
  int result = 0;
  int found = 0;
  for (int i = 5; i >= 0 && !found; i--) {
    if (a.bits[i] > b.bits[i]) {
      result = 1;
      found = 1;
    } else if (a.bits[i] < b.bits[i]) {
      result = -1;
      found = 1;
    }
  }
  return result;
}

int s21_is_equal(s21_decimal a, s21_decimal b) {
  if (s21_is_zero(a) && s21_is_zero(b)) return 1;
  if (s21_get_sign(a) != s21_get_sign(b)) return 0;

  int scale_a = s21_get_scale(a);
  int scale_b = s21_get_scale(b);

  big_decimal ba, bb;
  decimal_to_big(a, &ba);
  decimal_to_big(b, &bb);

  while (scale_a < scale_b) {
    big_mul_10(&ba);
    scale_a++;
  }
  while (scale_b < scale_a) {
    big_mul_10(&bb);
    scale_b++;
  }

  return big_cmp(ba, bb) == 0;
}

int s21_is_less(s21_decimal a, s21_decimal b) {
  if (s21_is_zero(a) && s21_is_zero(b)) return 0;

  int sign_a = s21_get_sign(a);
  int sign_b = s21_get_sign(b);

  if (sign_a != sign_b) {
    return sign_a == 1;
  }

  int scale_a = s21_get_scale(a);
  int scale_b = s21_get_scale(b);

  big_decimal ba, bb;
  decimal_to_big(a, &ba);
  decimal_to_big(b, &bb);

  while (scale_a < scale_b) {
    big_mul_10(&ba);
    scale_a++;
  }
  while (scale_b < scale_a) {
    big_mul_10(&bb);
    scale_b++;
  }

  int cmp = big_cmp(ba, bb);

  if (sign_a == 0) {
    return cmp < 0;
  } else {
    return cmp > 0;
  }
}

int s21_is_greater(s21_decimal a, s21_decimal b) { return s21_is_less(b, a); }

int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return s21_is_less(a, b) || s21_is_equal(a, b);
}

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return s21_is_greater(a, b) || s21_is_equal(a, b);
}

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return !s21_is_equal(a, b);
}
