#include "containers.h"
#include <assert.h>
#include <stdlib.h>

int ArrayCharPtr_reserve(struct ArrayCharPtr *array, size_t max_len) {
    assert(array != NULL);
    array->arr = malloc(sizeof(char *) * max_len);
    if (array->arr == NULL) {
      return 1;
    }
    array->max_len = max_len;
    array->len = 0;

    return 0;
};

char *ArrayCharPtr_get(struct ArrayCharPtr *array, size_t index) {
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  return array->arr[index];
}

void ArrayCharPtr_set(struct ArrayCharPtr *array, size_t index, char *value) {
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  array->arr[index] = value;
}

void ArrayCharPtr_free(struct ArrayCharPtr *array) {
  assert(array != NULL);
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}

int ArrayInt_reserve(struct ArrayInt *array, size_t max_len) {
  assert(array != NULL);
  array->arr = malloc(sizeof(int) * max_len);
  if (array->arr == NULL) {
    return 1;
  }
  array->max_len = max_len;
  array->len = 0;

  return 0;
};

int ArrayInt_get(struct ArrayInt *array, size_t index) {
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  return array->arr[index];
}

void ArrayInt_set(struct ArrayInt *array, size_t index, int value) {
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  array->arr[index] = value;
}

void ArrayInt_free(struct ArrayInt *array) {
  assert(array != NULL);
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}

int _ArrayGeneric_reserve(struct ArrayGeneric *array, size_t member_size, size_t max_len) {
  assert(array != NULL);
  array->arr = malloc(member_size * max_len);
  if (array->arr == NULL) {
    return 1;
  }
  array->max_len = max_len;
  array->len = 0;

  return 0;
};

void *_ArrayGeneric_get(struct ArrayGeneric *array, size_t member_size,
                        size_t index) {
  assert(array != NULL);
  assert(index < array->max_len);
  return array->arr + index * member_size;
}

void ArrayGeneric_increment(struct ArrayGeneric *array) {
  assert(array->len < array->max_len);
  array->len++;
}

void ArrayGeneric_free(struct ArrayGeneric *array) {
  assert(array != NULL);
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}
