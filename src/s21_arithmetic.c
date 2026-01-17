#include <stdint.h>
#include <string.h>

#include "s21_decimal.h"

typedef struct {
  uint32_t bits[6];
} big_decimal;

static void decimal_zero(s21_decimal* d) {
  if (d) {
    d->bits[0] = 0;
    d->bits[1] = 0;
    d->bits[2] = 0;
    d->bits[3] = 0;
  }
}

static void big_zero(big_decimal* d) {
  for (int i = 0; i < 6; i++) d->bits[i] = 0;
}

static int big_is_zero(big_decimal d) {
  for (int i = 0; i < 6; i++)
    if (d.bits[i] != 0) return 0;
  return 1;
}

static void decimal_to_big(s21_decimal d, big_decimal* b) {
  big_zero(b);
  b->bits[0] = (uint32_t)d.bits[0];
  b->bits[1] = (uint32_t)d.bits[1];
  b->bits[2] = (uint32_t)d.bits[2];
}

static int big_to_decimal(big_decimal b, s21_decimal* d) {
  if (b.bits[3] != 0 || b.bits[4] != 0 || b.bits[5] != 0) return 1;
  d->bits[0] = b.bits[0];
  d->bits[1] = b.bits[1];
  d->bits[2] = b.bits[2];
  return 0;
}

static unsigned char big_div_10(big_decimal* b) {
  uint64_t remainder = 0;
  for (int i = 5; i >= 0; i--) {
    uint64_t val = ((uint64_t)remainder << 32) | b->bits[i];
    b->bits[i] = (uint32_t)(val / 10);
    remainder = val % 10;
  }
  return (unsigned char)remainder;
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

static int big_add(big_decimal a, big_decimal b, big_decimal* res) {
  uint64_t carry = 0;
  for (int i = 0; i < 6; i++) {
    uint64_t sum = (uint64_t)a.bits[i] + b.bits[i] + carry;
    res->bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }
  return carry != 0;
}

static int big_cmp(big_decimal a, big_decimal b) {
  int result = 0;
  for (int i = 5; i >= 0 && result == 0; i--) {
    if (a.bits[i] > b.bits[i]) {
      result = 1;
    } else if (a.bits[i] < b.bits[i]) {
      result = -1;
    }
  }
  return result;
}

static int big_sub(big_decimal a, big_decimal b, big_decimal* res) {
  if (big_cmp(a, b) < 0) return 1;
  uint64_t borrow = 0;
  for (int i = 0; i < 6; i++) {
    uint64_t diff = (uint64_t)a.bits[i] - b.bits[i] - borrow;
    res->bits[i] = (uint32_t)diff;
    borrow = (diff >> 63) & 1;
  }
  return 0;
}

static void big_mul(big_decimal a, big_decimal b, big_decimal* res) {
  big_zero(res);
  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      uint64_t prod = (uint64_t)a.bits[i] * (uint64_t)b.bits[j];
      int k = i + j;
      if (k < 6) {
        uint64_t sum = (uint64_t)res->bits[k] + (uint32_t)prod + carry;
        res->bits[k] = (uint32_t)sum;
        carry = (sum >> 32) + (prod >> 32);
      }
    }
    int k = i + 3;
    while (carry && k < 6) {
      uint64_t sum = (uint64_t)res->bits[k] + carry;
      res->bits[k] = (uint32_t)sum;
      carry = sum >> 32;
      k++;
    }
  }
}

static int big_fits_96bit(big_decimal b) {
  return b.bits[3] == 0 && b.bits[4] == 0 && b.bits[5] == 0;
}

static void big_add_one(big_decimal* b) {
  uint64_t carry = 1;
  for (int i = 0; i < 6 && carry; i++) {
    uint64_t sum = (uint64_t)b->bits[i] + carry;
    b->bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }
}

static int normalize_big(big_decimal* b, int* scale, int sign) {
  // Нормализуем если: не помещается в 96 бит ИЛИ scale > 28
  while ((!big_fits_96bit(*b) || *scale > 28) && *scale > 0) {
    unsigned char rem = big_div_10(b);
    (*scale)--;
    if (rem > 5 || (rem == 5 && (b->bits[0] & 1))) {
      big_add_one(b);
    }
  }
  if (!big_fits_96bit(*b)) {
    return sign ? 2 : 1;
  }
  return 0;
}

static int perform_addition(s21_decimal a, s21_decimal b, s21_decimal* result) {
  int sign_a = s21_get_sign(a);
  int sign_b = s21_get_sign(b);
  int scale_a = s21_get_scale(a);
  int scale_b = s21_get_scale(b);

  big_decimal ba, bb;
  decimal_to_big(a, &ba);
  decimal_to_big(b, &bb);

  while (scale_a < scale_b) {
    if (big_mul_10(&ba)) break;
    scale_a++;
  }
  while (scale_b < scale_a) {
    if (big_mul_10(&bb)) break;
    scale_b++;
  }

  int max_scale = scale_a;
  big_decimal res;
  int result_sign = sign_a;

  if (sign_a == sign_b) {
    big_add(ba, bb, &res);
  } else {
    int cmp = big_cmp(ba, bb);
    if (cmp >= 0) {
      big_sub(ba, bb, &res);
      result_sign = sign_a;
    } else {
      big_sub(bb, ba, &res);
      result_sign = sign_b;
    }
    if (big_is_zero(res)) result_sign = 0;
  }

  int err = normalize_big(&res, &max_scale, result_sign);
  if (err) return err;

  if (big_to_decimal(res, result)) return result_sign ? 2 : 1;
  s21_set_sign(result, result_sign);
  s21_set_scale(result, max_scale);
  return 0;
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return 1;
  decimal_zero(result);
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 0;
  return perform_addition(value_1, value_2, result);
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return 1;
  s21_decimal neg = value_2;
  s21_set_sign(&neg, !s21_get_sign(value_2));
  return s21_add(value_1, neg, result);
}

static int perform_multiplication(s21_decimal a, s21_decimal b,
                                  s21_decimal* result) {
  int sign_a = s21_get_sign(a);
  int sign_b = s21_get_sign(b);
  int scale_a = s21_get_scale(a);
  int scale_b = s21_get_scale(b);
  int result_sign = sign_a ^ sign_b;
  int result_scale = scale_a + scale_b;

  big_decimal ba, bb, res;
  decimal_to_big(a, &ba);
  decimal_to_big(b, &bb);
  big_mul(ba, bb, &res);

  int err = normalize_big(&res, &result_scale, result_sign);
  if (err) return err;

  if (big_to_decimal(res, result)) return result_sign ? 2 : 1;
  s21_set_sign(result, result_sign);
  s21_set_scale(result, result_scale);
  return 0;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return 1;
  decimal_zero(result);
  if (s21_is_zero(value_1) || s21_is_zero(value_2)) return 0;
  return perform_multiplication(value_1, value_2, result);
}

static int big_get_bit(big_decimal b, int pos) {
  if (pos < 0 || pos >= 192) return 0;
  return (b.bits[pos / 32] >> (pos % 32)) & 1;
}

static void big_set_bit(big_decimal* b, int pos) {
  if (pos < 0 || pos >= 192) return;
  b->bits[pos / 32] |= (1U << (pos % 32));
}

static void big_shift_left(big_decimal* b) {
  for (int i = 5; i > 0; i--) {
    b->bits[i] = (b->bits[i] << 1) | (b->bits[i - 1] >> 31);
  }
  b->bits[0] <<= 1;
}

static void big_div(big_decimal a, big_decimal b, big_decimal* q,
                    big_decimal* r) {
  big_zero(q);
  big_zero(r);

  int high_bit = -1;
  for (int i = 191; i >= 0; i--) {
    if (big_get_bit(a, i)) {
      high_bit = i;
      break;
    }
  }

  if (high_bit < 0) {
    return;
  }

  for (int i = high_bit; i >= 0; i--) {
    big_shift_left(r);
    if (big_get_bit(a, i)) {
      r->bits[0] |= 1;
    }

    if (big_cmp(*r, b) >= 0) {
      big_sub(*r, b, r);
      big_set_bit(q, i);
    }
  }
}

///////////////////////////////////////////////
static void align_scales_for_division(big_decimal* ba, big_decimal* bb,
                                      int* scale_a, int* scale_b) {
  while (*scale_a < *scale_b) {
    if (big_mul_10(ba)) break;
    (*scale_a)++;
  }
  while (*scale_b < *scale_a) {
    if (big_mul_10(bb)) break;
    (*scale_b)++;
  }
}

static void perform_long_division(big_decimal ba, big_decimal bb,
                                  big_decimal* quotient,
                                  big_decimal* remainder) {
  big_zero(quotient);
  big_zero(remainder);

  int high_bit = -1;
  for (int i = 191; i >= 0; i--) {
    if (big_get_bit(ba, i)) {
      high_bit = i;
      break;
    }
  }

  if (high_bit < 0) return;

  for (int i = high_bit; i >= 0; i--) {
    big_shift_left(remainder);
    if (big_get_bit(ba, i)) {
      remainder->bits[0] |= 1;
    }

    if (big_cmp(*remainder, bb) >= 0) {
      big_sub(*remainder, bb, remainder);
      big_set_bit(quotient, i);
    }
  }
}

static void handle_rounding(big_decimal* quotient, big_decimal remainder,
                            big_decimal bb, int* result_scale) {
  if (!big_is_zero(remainder) && *result_scale == 28) {
    if (!big_mul_10(&remainder)) {
      big_decimal next_digit, next_r;
      big_zero(&next_digit);
      big_zero(&next_r);
      big_div(remainder, bb, &next_digit, &next_r);

      unsigned int digit = next_digit.bits[0];
      if (digit > 5 ||
          (digit == 5 && (!big_is_zero(next_r) || (quotient->bits[0] & 1)))) {
        big_add_one(quotient);
      }
    }
  }
}

static int finalize_division_result(big_decimal quotient, int result_scale,
                                    int result_sign, s21_decimal* result) {
  int err = normalize_big(&quotient, &result_scale, result_sign);
  if (err) return err;

  if (big_to_decimal(quotient, result)) {
    return result_sign ? 2 : 1;
  }

  s21_set_sign(result, result_sign);
  s21_set_scale(result, result_scale);
  return 0;
}

static int perform_division(s21_decimal a, s21_decimal b, s21_decimal* result) {
  int sign_a = s21_get_sign(a);
  int sign_b = s21_get_sign(b);
  int scale_a = s21_get_scale(a);
  int scale_b = s21_get_scale(b);
  int result_sign = sign_a ^ sign_b;

  big_decimal ba, bb;
  decimal_to_big(a, &ba);
  decimal_to_big(b, &bb);

  align_scales_for_division(&ba, &bb, &scale_a, &scale_b);
  int result_scale = 0;

  big_decimal quotient, remainder;
  perform_long_division(ba, bb, &quotient, &remainder);

  // Обработка дробной части
  int max_iter = 30;
  while (!big_is_zero(remainder) && result_scale < 28 && max_iter-- > 0) {
    if (big_mul_10(&remainder) || big_mul_10(&quotient)) break;

    big_decimal step_q, step_r;
    big_zero(&step_q);
    big_zero(&step_r);
    big_div(remainder, bb, &step_q, &step_r);

    big_add(quotient, step_q, &quotient);
    remainder = step_r;
    result_scale++;
  }

  handle_rounding(&quotient, remainder, bb, &result_scale);
  return finalize_division_result(quotient, result_scale, result_sign, result);
}
///////////////////////////////////////////////

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result || s21_is_zero(value_2)) return 3;
  decimal_zero(result);
  if (s21_is_zero(value_1)) return 0;
  return perform_division(value_1, value_2, result);
}

int s21_mod(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result || s21_is_zero(value_2)) return 3;
  decimal_zero(result);
  if (s21_is_zero(value_1)) return 0;

  s21_decimal quotient, product;
  decimal_zero(&quotient);
  decimal_zero(&product);

  int err = s21_div(value_1, value_2, &quotient);
  if (err) return err;

  s21_decimal trunc_q;
  s21_truncate(quotient, &trunc_q);

  err = s21_mul(trunc_q, value_2, &product);
  if (err) return err;

  err = s21_sub(value_1, product, result);
  if (err) return err;

  if (!s21_is_zero(*result)) {
    s21_set_sign(result, s21_get_sign(value_1));
  }
  return 0;
}
