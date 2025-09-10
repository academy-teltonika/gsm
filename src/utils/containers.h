#pragma once
#include <stdbool.h>
#include <stddef.h>

struct ArrayCharPtr {
  size_t max_len;
  size_t len;
  char **arr;
};

int ArrayCharPtr_reserve(struct ArrayCharPtr *array, size_t max_len);
char *ArrayCharPtr_get(struct ArrayCharPtr *array, size_t index);
void ArrayCharPtr_set(struct ArrayCharPtr *array, size_t index, char *value);
void ArrayCharPtr_free(struct ArrayCharPtr *array);

struct ArrayInt {
  size_t max_len;
  size_t len;
  int *arr;
};

int ArrayInt_reserve(struct ArrayInt *array, size_t max_len);
int ArrayInt_get(struct ArrayInt *array, size_t index);
void ArrayInt_set(struct ArrayInt *array, size_t index, int value);
void ArrayInt_free(struct ArrayInt *array);

struct ArrayGeneric {
  size_t max_len;
  size_t len;
  void *arr;
};

int _ArrayGeneric_reserve(struct ArrayGeneric *array, size_t member_size,
                         size_t max_len);
void *_ArrayGeneric_get(struct ArrayGeneric *array, size_t member_size,
                        size_t index);
void ArrayGeneric_increment(struct ArrayGeneric *array);
void ArrayGeneric_free(struct ArrayGeneric *array);

#define ArrayGeneric_reserve(array, type, max_len)                             \
  _ArrayGeneric_reserve(array, sizeof(type), max_len)

#define ArrayGeneric_get(array, type, index)                                   \
  (type *)_ArrayGeneric_get(array, sizeof(type), index)

// #define ArrayGeneric_set(array, type, index, value)                            \
//   do {                                                                         \
//     struct ArrayGeneric *_array = array;                                       \
//     size_t _index = index;                                                     \
//     assert(_array != NULL);                                                    \
//     type *_arr = _array->arr;                                                  \
//     assert(_arr != NULL);                                                      \
//     assert(index < _array->max_len);                                           \
//     _arr[index] = value;                                                       \
//   } while (0)

