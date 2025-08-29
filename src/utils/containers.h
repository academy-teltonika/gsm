#pragma once
#include <stdbool.h>
#include <stddef.h>

struct array_char_ptr {
  size_t max_len;
  size_t len;
  char **arr;
};

int array_char_ptr_reserve(struct array_char_ptr *arr, size_t max_len);
void array_char_ptr_free(struct array_char_ptr *arr);

struct optional_int {
  int val;
  bool set;
};
