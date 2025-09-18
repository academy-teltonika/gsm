#include "containers.h"
#include <assert.h>
#include <stdlib.h>

int
ArrayCharPtr_reserve(struct ArrayCharPtr* array, size_t max_len)
{
  assert(array != NULL);
  array->arr = calloc(max_len, sizeof(char*));
  if (array->arr == NULL) {
    return 1;
  }
  array->max_len = max_len;
  array->len = 0;

  return 0;
};

char*
ArrayCharPtr_get(struct ArrayCharPtr* array, size_t index)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  return array->arr[index];
}

void
ArrayCharPtr_set(struct ArrayCharPtr* array, size_t index, char* value)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  array->arr[index] = value;
}

void
ArrayCharPtr_push(struct ArrayCharPtr* array, char* value)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(array->len < array->max_len);
  array->arr[array->len] = value;
  array->len++;
}

void
ArrayCharPtr_free(struct ArrayCharPtr* array)
{
  assert(array != NULL);
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}

int
ArrayInt_reserve(struct ArrayInt* array, size_t max_len)
{
  assert(array != NULL);
  array->arr = calloc(max_len, sizeof(int));
  if (array->arr == NULL) {
    return 1;
  }
  array->max_len = max_len;
  array->len = 0;

  return 0;
};

int
ArrayInt_get(struct ArrayInt* array, size_t index)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  return array->arr[index];
}

void
ArrayInt_set(struct ArrayInt* array, size_t index, int value)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  array->arr[index] = value;
}

void
ArrayInt_free(struct ArrayInt* array)
{
  assert(array != NULL);
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}

int
ArrayGeneric_reserve(struct ArrayGeneric* array,
                     size_t max_len,
                     size_t member_size,
                     void (*free_member)(void*))
{
  assert(array != NULL);
  array->arr = calloc(max_len, member_size);
  if (array->arr == NULL) {
    return 1;
  }
  array->max_len = max_len;
  array->len = 0;
  array->member_size = member_size;
  array->free_member = free_member;

  return 0;
};

void*
ArrayGeneric_get(struct ArrayGeneric* array, size_t index)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(index < array->max_len);
  return array->arr + index * array->member_size;
}

void
ArrayGeneric_increment(struct ArrayGeneric* array)
{
  assert(array != NULL);
  assert(array->arr != NULL);
  assert(array->len < array->max_len);
  array->len++;
}

void
ArrayGeneric_free(struct ArrayGeneric* array)
{
  assert(array != NULL);
  if (array->free_member != NULL) {
    assert(array->arr != NULL);
    for (int i = 0; i < array->len; i++) {
      array->free_member(array->arr + i * array->member_size);
    }
  }
  if (array->arr != NULL) {
    free(array->arr);
    array->arr = NULL;
  }
}
