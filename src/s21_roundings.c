#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal.h"

int s21_get_sign(s21_decimal value) { return (value.bits[3] >> 31) & 1; }

void s21_set_sign(s21_decimal* value, int sign) {
  if (sign) {
    value->bits[3] |= (1u << 31);
  } else {
    value->bits[3] &= ~(1u << 31);
  }
}

int s21_get_scale(s21_decimal value) { return (value.bits[3] >> 16) & 0xFF; }

void s21_set_scale(s21_decimal* value, int scale) {
  if (!value) return;
  if (scale < 0 || scale > 28) return;

  int sign = s21_get_sign(*value);
  value->bits[3] &= ~((unsigned int)0xFF << 16);
  value->bits[3] |= ((unsigned int)(scale & 0xFF)) << 16;
  if (sign) {
    value->bits[3] |= (1u << 31);
  } else {
    value->bits[3] &= ~(1u << 31);
  }
}

int s21_is_zero(s21_decimal value) {
  return value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0;
}

int s21_is_positive(s21_decimal d) {
  if (d.bits[0] == 0 && d.bits[1] == 0 && d.bits[2] == 0) {
    return 0;
  }
  return ((d.bits[3] >> 31) & 1) == 0;
}

int s21_is_negative(s21_decimal d) {
  if (d.bits[0] == 0 && d.bits[1] == 0 && d.bits[2] == 0) {
    return 0;
  }
  return ((d.bits[3] >> 31) & 1) == 1;
}

void s21_copy_decimal(s21_decimal src, s21_decimal* dst) {
  for (int i = 0; i < 4; i++) {
    dst->bits[i] = src.bits[i];
  }
}

unsigned char s21_div_by_10_96bit(uint32_t bits[3]) {
  uint64_t remainder = 0;

  for (int i = 2; i >= 0; i--) {
    uint64_t value = ((uint64_t)remainder << 32) | bits[i];
    bits[i] = (uint32_t)(value / 10);
    remainder = value % 10;
  }

  return (unsigned char)remainder;
}

int s21_add_one_96bit(uint32_t bits[3]) {
  uint64_t carry = 1;

  for (int i = 0; i < 3; i++) {
    uint64_t sum = (uint64_t)bits[i] + carry;
    bits[i] = (uint32_t)sum;
    carry = sum >> 32;

    if (carry == 0) break;
  }

  return carry != 0;
}

int s21_has_fractional_part(s21_decimal value) {
  int scale = s21_get_scale(value);
  if (scale == 0) return 0;

  uint32_t bits[3] = {(uint32_t)value.bits[0], (uint32_t)value.bits[1],
                      (uint32_t)value.bits[2]};

  for (int i = 0; i < scale; i++) {
    unsigned char remainder = s21_div_by_10_96bit(bits);
    if (remainder != 0) {
      return 1;
    }
  }

  return 0;
}

int s21_round(s21_decimal value, s21_decimal* result) {
  if (!result) return 1;

  int sign = s21_get_sign(value);

  s21_decimal abs_value = value;
  s21_set_sign(&abs_value, 0);

  s21_copy_decimal(abs_value, result);
  int scale = s21_get_scale(abs_value);

  if (scale == 0) {
    s21_set_sign(result, sign);
    return 0;
  }

  uint32_t bits[3] = {(uint32_t)result->bits[0], (uint32_t)result->bits[1],
                      (uint32_t)result->bits[2]};
  unsigned char last_remainder = 0;
  for (int i = 0; i < scale; i++) {
    last_remainder = s21_div_by_10_96bit(bits);
  }
  int round_up = 0;
  if (last_remainder >= 5) {
    round_up = 1;
  }
  if (round_up) {
    if (s21_add_one_96bit(bits)) {
      return 1;
    }
  }
  result->bits[0] = bits[0];
  result->bits[1] = bits[1];
  result->bits[2] = bits[2];
  s21_set_scale(result, 0);
  s21_set_sign(result, sign);
  if (s21_is_zero(*result)) {
    s21_set_sign(result, 0);
  }
  return 0;
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  if (!result) return 1;

  s21_copy_decimal(value, result);
  int scale = s21_get_scale(value);
  int sign = s21_get_sign(value);

  if (scale == 0) return 0;

  uint32_t bits[3] = {(uint32_t)result->bits[0], (uint32_t)result->bits[1],
                      (uint32_t)result->bits[2]};
  s21_set_sign(result, 0);

  for (int i = 0; i < scale; i++) {
    s21_div_by_10_96bit(bits);
  }

  result->bits[0] = bits[0];
  result->bits[1] = bits[1];
  result->bits[2] = bits[2];
  s21_set_scale(result, 0);
  s21_set_sign(result, sign);

  if (s21_is_zero(*result)) {
    s21_set_sign(result, 0);
  }

  return 0;
}

int s21_floor(s21_decimal value, s21_decimal* result) {
  if (!result) return 1;

  int sign = s21_get_sign(value);

  if (s21_is_zero(value)) {
    result->bits[0] = 0;
    result->bits[1] = 0;
    result->bits[2] = 0;
    result->bits[3] = 0;
    return 0;
  }

  if (sign == 0) {
    return s21_truncate(value, result);
  }

  s21_decimal abs_value = value;
  s21_set_sign(&abs_value, 0);

  s21_truncate(abs_value, result);

  if (s21_has_fractional_part(value)) {
    uint32_t bits[3] = {(uint32_t)result->bits[0], (uint32_t)result->bits[1],
                        (uint32_t)result->bits[2]};

    if (s21_add_one_96bit(bits)) {
      return 1;
    }

    result->bits[0] = bits[0];
    result->bits[1] = bits[1];
    result->bits[2] = bits[2];
  }

  s21_set_sign(result, 1);
  s21_set_scale(result, 0);

  return 0;
}

int s21_negate(s21_decimal value, s21_decimal* result) {
  if (!result) return 1;

  s21_copy_decimal(value, result);

  // Всегда инвертируем знак, даже для нуля
  int sign = s21_get_sign(value);
  s21_set_sign(result, !sign);

  return 0;
}