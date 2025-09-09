#pragma once
#include <stdbool.h>
#include <stddef.h>

struct ArrayCharPtr {
  size_t max_len;
  size_t len;
  char **arr;
};

int array_char_ptr_reserve(struct ArrayCharPtr *arr, size_t max_len);
void array_char_ptr_free(struct ArrayCharPtr *arr);

struct ArrayInt {
  size_t max_len;
  size_t len;
  int *arr;
};

int array_int_reserve(struct ArrayInt *arr, size_t max_len);
void array_int_free(struct ArrayInt *arr);
