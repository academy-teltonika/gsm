#pragma once
#include <stdbool.h>
#include <stddef.h>

struct ArrayCharPtr
{
  size_t max_len;
  size_t len;
  char** arr;
};

int
ArrayCharPtr_reserve(struct ArrayCharPtr* array, size_t max_len);
char*
ArrayCharPtr_get(struct ArrayCharPtr* array, size_t index);
void
ArrayCharPtr_set(struct ArrayCharPtr* array, size_t index, char* value);
void
ArrayCharPtr_push(struct ArrayCharPtr* array, char* value);
void
ArrayCharPtr_free(struct ArrayCharPtr* array);

struct ArrayInt
{
  size_t max_len;
  size_t len;
  int* arr;
};

int
ArrayInt_reserve(struct ArrayInt* array, size_t max_len);
int
ArrayInt_get(struct ArrayInt* array, size_t index);
void
ArrayInt_set(struct ArrayInt* array, size_t index, int value);
void
ArrayInt_free(struct ArrayInt* array);

struct ArrayGeneric
{
  size_t max_len;
  size_t len;
  size_t member_size;
  void (*free_member)(void*);
  void* arr;
};

int
ArrayGeneric_reserve(struct ArrayGeneric* array,
                     size_t max_len,
                     size_t member_size,
                     void (*free_member)(void*));
void*
ArrayGeneric_get(struct ArrayGeneric* array, size_t index);
void
ArrayGeneric_increment(struct ArrayGeneric* array);
void
ArrayGeneric_free(struct ArrayGeneric* array);
