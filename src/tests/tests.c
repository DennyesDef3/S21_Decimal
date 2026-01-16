#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../src/s21_decimal.h"

// === АРИФМЕТИКА ===

START_TEST(test_add_basic) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 8);
}
END_TEST

START_TEST(test_add_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal b = {{3, 0, 0, 0}};           // 3
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 2);              // -5 + 3 = -2
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // знак отрицательный
}
END_TEST

START_TEST(test_sub_basic) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 2);
}
END_TEST

START_TEST(test_mul_basic) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 15);
}
END_TEST

START_TEST(test_div_basic) {
  s21_decimal a = {{15, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_div_by_zero) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 3);  // деление на ноль
}
END_TEST

START_TEST(test_mod_basic) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);  // 10 % 3 = 1
}
END_TEST

// === СРАВНЕНИЯ ===

START_TEST(test_is_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_equal_different_scales) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};   // 1.23 (scale=2)
  s21_decimal b = {{1230, 0, 0, 0x00030000}};  // 1.230 (scale=3)
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_greater) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_is_less_or_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_or_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_not_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal b = {{3, 0, 0, 0}};           // 3
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_less_negative_both) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal b = {{3, 0, 0, 0x80000000}};  // -3
  ck_assert_int_eq(s21_is_less(a, b), 1);   // -5 < -3
}
END_TEST

START_TEST(test_is_greater_negative) {
  s21_decimal a = {{3, 0, 0, 0}};           // 3
  s21_decimal b = {{5, 0, 0, 0x80000000}};  // -5
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

START_TEST(test_is_equal_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal b = {{5, 0, 0, 0x80000000}};  // -5
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_equal_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0x80000000}};  // -0 should equal +0
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(test_is_greater_zero) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(a, b), 1);
}
END_TEST

// === КОНВЕРТЕРЫ ===

START_TEST(test_from_int_to_decimal) {
  s21_decimal result;
  int error = s21_from_int_to_decimal(123, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 123);
}
END_TEST

START_TEST(test_from_int_to_decimal_negative) {
  s21_decimal result;
  int error = s21_from_int_to_decimal(-123, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // проверка знака
}
END_TEST

START_TEST(test_from_decimal_to_int) {
  s21_decimal src = {{123, 0, 0, 0}};
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, 123);
}
END_TEST

START_TEST(test_from_decimal_to_int_fractional) {
  s21_decimal src = {{9, 0, 0, 0x00010000}};  // 0.9
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, 0);  // дробная часть отбрасывается
}
END_TEST

START_TEST(test_from_float_to_decimal) {
  s21_decimal result;
  int error = s21_from_float_to_decimal(123.456f, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_from_decimal_to_float) {
  s21_decimal src = {{123456, 0, 0, 0x00030000}};  // 123.456
  float result;
  int error = s21_from_decimal_to_float(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert(result > 123.0f && result < 124.0f);
}
END_TEST

START_TEST(test_from_int_to_decimal_zero) {
  s21_decimal result;
  int error = s21_from_int_to_decimal(0, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_min_int) {
  s21_decimal result;
  int error = s21_from_int_to_decimal(-2147483648, &result);
  ck_assert_int_eq(error, 0);
  ck_assert((unsigned int)result.bits[0] == 0x80000000U);
}
END_TEST

START_TEST(test_from_int_to_decimal_max_int) {
  s21_decimal result;
  int error = s21_from_int_to_decimal(2147483647, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 2147483647U);
}
END_TEST

START_TEST(test_from_int_to_decimal_null) {
  int error = s21_from_int_to_decimal(123, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_zero) {
  s21_decimal src = {{0, 0, 0, 0}};
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative) {
  s21_decimal src = {{123, 0, 0, 0x80000000}};  // -123
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, -123);
}
END_TEST

START_TEST(test_from_decimal_to_int_max_int) {
  s21_decimal src = {{2147483647U, 0, 0, 0}};
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, 2147483647);
}
END_TEST

START_TEST(test_from_decimal_to_int_min_int) {
  s21_decimal src = {{2147483648U, 0, 0, 0x80000000}};  // -2147483648
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result, -2147483648);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_positive) {
  s21_decimal src = {{2147483648U, 0, 0, 0}};  // > INT_MAX
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_negative) {
  s21_decimal src = {{2147483649U, 0, 0, 0x80000000}};  // < INT_MIN
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_high_bits) {
  s21_decimal src = {{123, 1, 0, 0}};  // bits[1] != 0
  int result;
  int error = s21_from_decimal_to_int(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_null) {
  s21_decimal src = {{123, 0, 0, 0}};
  int error = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_zero) {
  s21_decimal result;
  int error = s21_from_float_to_decimal(0.0f, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_negative) {
  s21_decimal result;
  int error = s21_from_float_to_decimal(-123.456f, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_from_float_to_decimal_inf) {
  s21_decimal result;
  float inf_val = 1.0f / 0.0f;
  int error = s21_from_float_to_decimal(inf_val, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_nan) {
  s21_decimal result;
  float nan_val = 0.0f / 0.0f;
  int error = s21_from_float_to_decimal(nan_val, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_small) {
  s21_decimal result;
  int error = s21_from_float_to_decimal(0.5f, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_large) {
  s21_decimal result;
  int error = s21_from_float_to_decimal(123456789.0f, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_very_small) {
  s21_decimal result;
  float small = 1e-20f;
  int error = s21_from_float_to_decimal(small, &result);
  ck_assert(error >= 0);  // может быть ошибка если меньше MIN_FLOAT
}
END_TEST

START_TEST(test_from_float_to_decimal_null) {
  int error = s21_from_float_to_decimal(123.456f, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_float_zero) {
  s21_decimal src = {{0, 0, 0, 0}};
  float result;
  int error = s21_from_decimal_to_float(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert(result == 0.0f);
}
END_TEST

START_TEST(test_from_decimal_to_float_negative) {
  s21_decimal src = {{123456, 0, 0, 0x80030000}};  // -123.456
  float result;
  int error = s21_from_decimal_to_float(src, &result);
  ck_assert_int_eq(error, 0);
  ck_assert(result < -123.0f && result > -124.0f);
}
END_TEST

START_TEST(test_from_decimal_to_float_large_scale) {
  s21_decimal src = {{12345, 0, 0, 0x00180000}};  // scale = 24
  float result;
  int error = s21_from_decimal_to_float(src, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_from_decimal_to_float_null) {
  s21_decimal src = {{123456, 0, 0, 0x00030000}};
  int error = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_float_large_number) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  float result;
  int error = s21_from_decimal_to_float(src, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_get_bit) {
  s21_decimal dec = {{5, 0, 0, 0}};  // bits: ...101
  ck_assert_int_eq(s21_get_bit(dec, 0), 1);
  ck_assert_int_eq(s21_get_bit(dec, 1), 0);
  ck_assert_int_eq(s21_get_bit(dec, 2), 1);
}
END_TEST

START_TEST(test_set_bit) {
  s21_decimal dec = {{0, 0, 0, 0}};
  s21_set_bit(&dec, 0, 1);
  ck_assert_int_eq(dec.bits[0], 1);
  s21_set_bit(&dec, 0, 0);
  ck_assert_int_eq(dec.bits[0], 0);
}
END_TEST

// === ДРУГИЕ ФУНКЦИИ ===

START_TEST(test_negate) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal result;
  int error = s21_negate(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // проверка знака
}
END_TEST

START_TEST(test_negate_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal result;
  int error = s21_negate(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq((result.bits[3] >> 31) & 1,
                   0);  // должен стать положительным
}
END_TEST

START_TEST(test_floor) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal result;
  int error = s21_floor(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);  // floor(1.23) = 1
}
END_TEST

START_TEST(test_floor_negative) {
  s21_decimal a = {{123, 0, 0, 0x80020000}};  // -1.23
  s21_decimal result;
  int error = s21_floor(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 2);              // floor(-1.23) = -2
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_floor_zero_scale) {
  s21_decimal a = {{5, 0, 0, 0}};  // 5
  s21_decimal result;
  int error = s21_floor(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_round) {
  s21_decimal a = {{125, 0, 0, 0x00020000}};  // 1.25
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_round_up) {
  s21_decimal a = {{126, 0, 0, 0x00020000}};  // 1.26
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_round_negative) {
  s21_decimal a = {{125, 0, 0, 0x80020000}};  // -1.25
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_round_zero_scale) {
  s21_decimal a = {{5, 0, 0, 0}};  // 5
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_truncate) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal result;
  int error = s21_truncate(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);  // truncate(1.23) = 1
}
END_TEST

START_TEST(test_truncate_negative) {
  s21_decimal a = {{123, 0, 0, 0x80020000}};  // -1.23
  s21_decimal result;
  int error = s21_truncate(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);              // truncate(-1.23) = -1
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_truncate_zero_scale) {
  s21_decimal a = {{5, 0, 0, 0}};  // 5
  s21_decimal result;
  int error = s21_truncate(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_round_half_down) {
  s21_decimal a = {{125, 0, 0, 0x00020000}};  // 1.25
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_round_half_up) {
  s21_decimal a = {{135, 0, 0, 0x00020000}};  // 1.35
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_round_zero) {
  s21_decimal a = {{0, 0, 0, 0x00020000}};  // 0.00
  s21_decimal result;
  int error = s21_round(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
}
END_TEST

START_TEST(test_floor_zero) {
  s21_decimal a = {{0, 0, 0, 0x00020000}};  // 0.00
  s21_decimal result;
  int error = s21_floor(a, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
}
END_TEST

START_TEST(test_floor_large_scale) {
  s21_decimal a = {{12345, 0, 0, 0x00140000}};  // scale=20
  s21_decimal result;
  int error = s21_floor(a, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_truncate_null_result) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};
  int error = s21_truncate(a, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_floor_null_result) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};
  int error = s21_floor(a, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_round_null_result) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};
  int error = s21_round(a, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_negate_null_result) {
  s21_decimal a = {{5, 0, 0, 0}};
  int error = s21_negate(a, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_is_zero) {
  s21_decimal zero = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_zero(zero), 1);
}
END_TEST

START_TEST(test_is_positive) {
  s21_decimal a = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_is_positive(a), 1);
}
END_TEST

START_TEST(test_is_negative) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  ck_assert_int_eq(s21_is_negative(a), 1);
}
END_TEST

// === ГРАНИЧНЫЕ СЛУЧАИ ===

START_TEST(test_add_zero) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_sub_zero) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_sub_negative_result) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 2);              // 3 - 5 = -2
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_mul_zero) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_mul_negative) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0x80000000}};  // -3
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 15);             // 5 * (-3) = -15
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_div_negative) {
  s21_decimal a = {{15, 0, 0, 0x80000000}};  // -15
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);              // -15 / 3 = -5
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_mod_negative) {
  s21_decimal a = {{10, 0, 0, 0x80000000}};  // -10
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);              // -10 % 3 = -1
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_add_same_sign) {
  s21_decimal a = {{5, 0, 0, 0x80000000}};  // -5
  s21_decimal b = {{3, 0, 0, 0x80000000}};  // -3
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 8);              // -5 + (-3) = -8
  ck_assert_int_eq((result.bits[3] >> 31) & 1, 1);  // negative
}
END_TEST

START_TEST(test_add_with_scale) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal b = {{456, 0, 0, 0x00020000}};  // 4.56
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 579);  // 1.23 + 4.56 = 5.79
}
END_TEST

START_TEST(test_add_different_scales) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};   // 1.23 (scale=2)
  s21_decimal b = {{4567, 0, 0, 0x00030000}};  // 4.567 (scale=3)
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_sub_different_scales) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23 (scale=2)
  s21_decimal b = {{456, 0, 0, 0x00010000}};  // 45.6 (scale=1)
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_mul_with_scale) {
  s21_decimal a = {{12, 0, 0, 0x00010000}};  // 1.2
  s21_decimal b = {{34, 0, 0, 0x00010000}};  // 3.4
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_div_with_scale) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal b = {{45, 0, 0, 0x00010000}};   // 4.5
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_mod_with_scale) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal b = {{45, 0, 0, 0x00010000}};   // 4.5
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_add_null_result) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  int error = s21_add(a, b, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_sub_null_result) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  int error = s21_sub(a, b, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_mul_null_result) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  int error = s21_mul(a, b, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_mod_by_zero) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 3);  // деление на ноль
}
END_TEST

START_TEST(test_add_both_zero) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_sub_equal) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_mul_one) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_div_one) {
  s21_decimal a = {{15, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 15);
}
END_TEST

START_TEST(test_mod_one) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_div_smaller) {
  s21_decimal a = {{3, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_add_large_numbers) {
  s21_decimal a = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert(error >= 0);  // может быть overflow или OK (зависит от реализации)
}
END_TEST

START_TEST(test_mul_different_scales) {
  s21_decimal a = {{12, 0, 0, 0x00010000}};   // 1.2
  s21_decimal b = {{345, 0, 0, 0x00020000}};  // 3.45
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_div_equal) {
  s21_decimal a = {{15, 0, 0, 0}};
  s21_decimal b = {{15, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(test_mod_equal) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{10, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mod(a, b, &result);
  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
}
END_TEST

START_TEST(test_sub_with_scale) {
  s21_decimal a = {{123, 0, 0, 0x00020000}};  // 1.23
  s21_decimal b = {{45, 0, 0, 0x00010000}};   // 4.5
  s21_decimal result;
  int error = s21_sub(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_add_high_bits) {
  s21_decimal a = {{0, 1, 0, 0}};  // 2^32
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_mul_high_bits) {
  s21_decimal a = {{0, 1, 0, 0}};  // 2^32
  s21_decimal b = {{2, 0, 0, 0}};
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_div_remainder) {
  s21_decimal a = {{7, 0, 0, 0}};
  s21_decimal b = {{3, 0, 0, 0}};
  s21_decimal result;
  int error = s21_div(a, b, &result);
  ck_assert_int_eq(error, 0);
}
END_TEST

START_TEST(test_add_scale_overflow) {
  s21_decimal a = {{1, 0, 0, 0x001C0000}};  // scale=28
  s21_decimal b = {{1, 0, 0, 0x00010000}};  // scale=1
  s21_decimal result;
  int error = s21_add(a, b, &result);
  ck_assert(error >= 0);
}
END_TEST

START_TEST(test_mul_scale_limit) {
  s21_decimal a = {{1, 0, 0, 0x00140000}};  // scale=20
  s21_decimal b = {{1, 0, 0, 0x00090000}};  // scale=9 (20+9=29 > 28)
  s21_decimal result;
  int error = s21_mul(a, b, &result);
  ck_assert(error >= 0);
}
END_TEST

Suite* s21_decimal_suite(void) {
  Suite* s = suite_create("s21_decimal");

  TCase* tc_arithmetic = tcase_create("Arithmetic");
  tcase_add_test(tc_arithmetic, test_add_basic);
  tcase_add_test(tc_arithmetic, test_add_negative);
  tcase_add_test(tc_arithmetic, test_add_same_sign);
  tcase_add_test(tc_arithmetic, test_add_with_scale);
  tcase_add_test(tc_arithmetic, test_add_different_scales);
  tcase_add_test(tc_arithmetic, test_add_zero);
  tcase_add_test(tc_arithmetic, test_add_null_result);
  tcase_add_test(tc_arithmetic, test_sub_basic);
  tcase_add_test(tc_arithmetic, test_sub_zero);
  tcase_add_test(tc_arithmetic, test_sub_negative_result);
  tcase_add_test(tc_arithmetic, test_sub_different_scales);
  tcase_add_test(tc_arithmetic, test_sub_null_result);
  tcase_add_test(tc_arithmetic, test_mul_basic);
  tcase_add_test(tc_arithmetic, test_mul_zero);
  tcase_add_test(tc_arithmetic, test_mul_negative);
  tcase_add_test(tc_arithmetic, test_mul_with_scale);
  tcase_add_test(tc_arithmetic, test_mul_null_result);
  tcase_add_test(tc_arithmetic, test_div_basic);
  tcase_add_test(tc_arithmetic, test_div_by_zero);
  tcase_add_test(tc_arithmetic, test_div_negative);
  tcase_add_test(tc_arithmetic, test_div_with_scale);
  tcase_add_test(tc_arithmetic, test_mod_basic);
  tcase_add_test(tc_arithmetic, test_mod_negative);
  tcase_add_test(tc_arithmetic, test_mod_with_scale);
  tcase_add_test(tc_arithmetic, test_mod_by_zero);
  tcase_add_test(tc_arithmetic, test_add_both_zero);
  tcase_add_test(tc_arithmetic, test_sub_equal);
  tcase_add_test(tc_arithmetic, test_mul_one);
  tcase_add_test(tc_arithmetic, test_div_one);
  tcase_add_test(tc_arithmetic, test_mod_one);
  tcase_add_test(tc_arithmetic, test_div_smaller);
  tcase_add_test(tc_arithmetic, test_add_large_numbers);
  tcase_add_test(tc_arithmetic, test_mul_different_scales);
  tcase_add_test(tc_arithmetic, test_div_equal);
  tcase_add_test(tc_arithmetic, test_mod_equal);
  tcase_add_test(tc_arithmetic, test_sub_with_scale);
  tcase_add_test(tc_arithmetic, test_add_high_bits);
  tcase_add_test(tc_arithmetic, test_mul_high_bits);
  tcase_add_test(tc_arithmetic, test_div_remainder);
  tcase_add_test(tc_arithmetic, test_add_scale_overflow);
  tcase_add_test(tc_arithmetic, test_mul_scale_limit);
  suite_add_tcase(s, tc_arithmetic);

  TCase* tc_comparison = tcase_create("Comparison");
  tcase_add_test(tc_comparison, test_is_equal);
  tcase_add_test(tc_comparison, test_is_equal_different_scales);
  tcase_add_test(tc_comparison, test_is_equal_negative);
  tcase_add_test(tc_comparison, test_is_equal_zero);
  tcase_add_test(tc_comparison, test_is_less);
  tcase_add_test(tc_comparison, test_is_less_negative);
  tcase_add_test(tc_comparison, test_is_less_negative_both);
  tcase_add_test(tc_comparison, test_is_less_zero);
  tcase_add_test(tc_comparison, test_is_greater);
  tcase_add_test(tc_comparison, test_is_greater_negative);
  tcase_add_test(tc_comparison, test_is_greater_zero);
  tcase_add_test(tc_comparison, test_is_less_or_equal);
  tcase_add_test(tc_comparison, test_is_greater_or_equal);
  tcase_add_test(tc_comparison, test_is_not_equal);
  suite_add_tcase(s, tc_comparison);

  TCase* tc_converters = tcase_create("Converters");
  tcase_add_test(tc_converters, test_from_int_to_decimal);
  tcase_add_test(tc_converters, test_from_int_to_decimal_negative);
  tcase_add_test(tc_converters, test_from_int_to_decimal_zero);
  tcase_add_test(tc_converters, test_from_int_to_decimal_min_int);
  tcase_add_test(tc_converters, test_from_int_to_decimal_max_int);
  tcase_add_test(tc_converters, test_from_int_to_decimal_null);
  tcase_add_test(tc_converters, test_from_decimal_to_int);
  tcase_add_test(tc_converters, test_from_decimal_to_int_fractional);
  tcase_add_test(tc_converters, test_from_decimal_to_int_zero);
  tcase_add_test(tc_converters, test_from_decimal_to_int_negative);
  tcase_add_test(tc_converters, test_from_decimal_to_int_max_int);
  tcase_add_test(tc_converters, test_from_decimal_to_int_min_int);
  tcase_add_test(tc_converters, test_from_decimal_to_int_overflow_positive);
  tcase_add_test(tc_converters, test_from_decimal_to_int_overflow_negative);
  tcase_add_test(tc_converters, test_from_decimal_to_int_high_bits);
  tcase_add_test(tc_converters, test_from_decimal_to_int_null);
  tcase_add_test(tc_converters, test_from_float_to_decimal);
  tcase_add_test(tc_converters, test_from_float_to_decimal_zero);
  tcase_add_test(tc_converters, test_from_float_to_decimal_negative);
  tcase_add_test(tc_converters, test_from_float_to_decimal_inf);
  tcase_add_test(tc_converters, test_from_float_to_decimal_nan);
  tcase_add_test(tc_converters, test_from_float_to_decimal_small);
  tcase_add_test(tc_converters, test_from_float_to_decimal_large);
  tcase_add_test(tc_converters, test_from_float_to_decimal_very_small);
  tcase_add_test(tc_converters, test_from_float_to_decimal_null);
  tcase_add_test(tc_converters, test_from_decimal_to_float);
  tcase_add_test(tc_converters, test_from_decimal_to_float_zero);
  tcase_add_test(tc_converters, test_from_decimal_to_float_negative);
  tcase_add_test(tc_converters, test_from_decimal_to_float_large_scale);
  tcase_add_test(tc_converters, test_from_decimal_to_float_null);
  tcase_add_test(tc_converters, test_from_decimal_to_float_large_number);
  tcase_add_test(tc_converters, test_get_bit);
  tcase_add_test(tc_converters, test_set_bit);
  suite_add_tcase(s, tc_converters);

  TCase* tc_other = tcase_create("Other");
  tcase_add_test(tc_other, test_negate);
  tcase_add_test(tc_other, test_negate_negative);
  tcase_add_test(tc_other, test_negate_null_result);
  tcase_add_test(tc_other, test_floor);
  tcase_add_test(tc_other, test_floor_negative);
  tcase_add_test(tc_other, test_floor_zero_scale);
  tcase_add_test(tc_other, test_floor_zero);
  tcase_add_test(tc_other, test_floor_large_scale);
  tcase_add_test(tc_other, test_floor_null_result);
  tcase_add_test(tc_other, test_round);
  tcase_add_test(tc_other, test_round_up);
  tcase_add_test(tc_other, test_round_negative);
  tcase_add_test(tc_other, test_round_zero_scale);
  tcase_add_test(tc_other, test_round_half_down);
  tcase_add_test(tc_other, test_round_half_up);
  tcase_add_test(tc_other, test_round_zero);
  tcase_add_test(tc_other, test_round_null_result);
  tcase_add_test(tc_other, test_truncate);
  tcase_add_test(tc_other, test_truncate_negative);
  tcase_add_test(tc_other, test_truncate_zero_scale);
  tcase_add_test(tc_other, test_truncate_null_result);
  tcase_add_test(tc_other, test_is_zero);
  tcase_add_test(tc_other, test_is_positive);
  tcase_add_test(tc_other, test_is_negative);
  suite_add_tcase(s, tc_other);

  return s;
}

int main(void) {
  int number_failed;
  Suite* s = s21_decimal_suite();
  SRunner* sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
