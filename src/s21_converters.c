#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal.h"

#define MAX_FLOAT 7.9228162514264337593543950335e28f
#define MIN_FLOAT 1e-28

void s21_dec_to_zero(s21_decimal* num);

int s21_from_int_to_decimal(int src, s21_decimal* dest) {
  int flag = 0;
  if (dest) {
    s21_dec_to_zero(dest);
    if (src < 0) {
      s21_set_bit(dest, 127, 1);
      if (src != -2147483648) {
        src = -src;
      } else {
        dest->bits[0] = 0x80000000U;
        return flag;
      }
    }
    dest->bits[0] = (unsigned int)src;
  } else {
    flag = 1;
  }
  return flag;
}

int s21_from_decimal_to_int(s21_decimal src, int* dest) {
  int flag = 0;
  if (dest) {
    s21_decimal truncated;
    if (s21_truncate(src, &truncated) == 0) {
      if (truncated.bits[1] == 0 && truncated.bits[2] == 0) {
        unsigned int temp = truncated.bits[0];
        if (s21_get_sign(truncated)) {
          if (temp > 2147483648U) {
            flag = 1;
          } else {
            *dest = -(int)temp;
          }
        } else {
          if (temp > 2147483647U) {
            flag = 1;
          } else {
            *dest = (int)temp;
          }
        }
      } else {
        flag = 1;
      }
    } else {
      flag = 1;
    }
  } else {
    flag = 1;
  }
  return flag;
}

int s21_from_decimal_to_float(s21_decimal src, float* dest) {
  int flag = 0;
  int scale = s21_get_scale(src);
  double temp = 0.0;
  double pow_two = 1.0;

  if (dest) {
    for (int j = 0; j < 3; j++) {
      for (int i = 0; i < 32; i++) {
        if (src.bits[j] & (1U << i)) {
          temp += pow_two;
        }
        pow_two *= 2.0;
      }
    }
    if (s21_get_sign(src)) {
      temp = -temp;
    }
    double scale_div = 1.0;
    for (int i = 0; i < scale; i++) {
      scale_div *= 10.0;
    }
    *dest = (float)(temp / scale_div);
  } else {
    flag = 1;
  }
  return flag;
}

static int mul_mantissa_10(s21_decimal* d) {
  unsigned long long carry = 0;
  unsigned long long temp;
  temp = (unsigned long long)(unsigned int)d->bits[0] * 10ULL + carry;
  d->bits[0] = (int)(unsigned int)temp;
  carry = temp >> 32;
  temp = (unsigned long long)(unsigned int)d->bits[1] * 10ULL + carry;
  d->bits[1] = (int)(unsigned int)temp;
  carry = temp >> 32;
  temp = (unsigned long long)(unsigned int)d->bits[2] * 10ULL + carry;
  d->bits[2] = (int)(unsigned int)temp;
  carry = temp >> 32;
  return carry != 0;
}

static void add_digit(s21_decimal* d, int digit) {
  unsigned long long carry = digit;
  unsigned long long sum;
  sum = (unsigned long long)(unsigned int)d->bits[0] + carry;
  d->bits[0] = (int)(unsigned int)sum;
  carry = sum >> 32;
  sum = (unsigned long long)(unsigned int)d->bits[1] + carry;
  d->bits[1] = (int)(unsigned int)sum;
  carry = sum >> 32;
  sum = (unsigned long long)(unsigned int)d->bits[2] + carry;
  d->bits[2] = (int)(unsigned int)sum;
}

int s21_from_float_to_decimal(float src, s21_decimal* dest) {
  int flag = 0;
  if (!dest) return 1;
  s21_dec_to_zero(dest);

  if (isinf(src) || isnan(src)) {
    flag = 1;
  } else if (fabsf(src) > MAX_FLOAT) {
    flag = 1;
  } else if (fabsf(src) < MIN_FLOAT && src != 0.0f) {
    flag = 1;
  } else if (src == 0.0f) {
    s21_dec_to_zero(dest);
  } else {
    int negative = src < 0;
    float abs_src = fabsf(src);
    char str[50];
    sprintf(str, "%.6E", abs_src);

    int exp = 0;
    char* e_pos = strchr(str, 'E');
    if (e_pos) {
      exp = atoi(e_pos + 1);
    }

    s21_dec_to_zero(dest);
    char* p = str;
    int digit_count = 0;
    while (*p && *p != 'E') {
      if (*p >= '0' && *p <= '9') {
        mul_mantissa_10(dest);
        add_digit(dest, *p - '0');
        digit_count++;
      }
      p++;
    }

    int scale = digit_count - 1 - exp;

    while (scale < 0) {
      if (mul_mantissa_10(dest)) {
        flag = 1;
        break;
      }
      scale++;
    }

    if (!flag) {
      while (scale > 28) {
        unsigned long long remainder = 0;
        for (int i = 2; i >= 0; i--) {
          unsigned long long val = ((unsigned long long)remainder << 32) |
                                   (unsigned int)dest->bits[i];
          dest->bits[i] = (int)(unsigned int)(val / 10);
          remainder = val % 10;
        }
        if (remainder >= 5) {
          unsigned long long carry = 1;
          for (int i = 0; i < 3 && carry; i++) {
            unsigned long long sum =
                (unsigned long long)(unsigned int)dest->bits[i] + carry;
            dest->bits[i] = (int)(unsigned int)sum;
            carry = sum >> 32;
          }
        }
        scale--;
      }

      s21_set_scale(dest, scale);
      if (negative) {
        s21_set_sign(dest, 1);
      }
    }
  }
  return flag;
}

void s21_dec_to_zero(s21_decimal* num) {
  if (num) {
    num->bits[0] = 0;
    num->bits[1] = 0;
    num->bits[2] = 0;
    num->bits[3] = 0;
  }
}

int s21_get_bit(s21_decimal dec, int index) {
  int int_num = index / 32;
  int bit_num = index % 32;
  return (dec.bits[int_num] >> bit_num) & 1;
}

void s21_set_bit(s21_decimal* dec, int index, int bit) {
  int int_num = index / 32;
  int bit_num = index % 32;
  if (bit) {
    dec->bits[int_num] |= (1U << bit_num);
  } else {
    dec->bits[int_num] &= ~(1U << bit_num);
  }
}
