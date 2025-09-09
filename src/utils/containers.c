#include "containers.h"
#include <stdlib.h>

int array_char_ptr_reserve(struct ArrayCharPtr *array, size_t max_len) {
    array->arr = malloc(sizeof(char *) * max_len);
    if (array->arr == NULL) {
      return 1;
      free(array);
    }
    array->max_len = max_len;
    array->len = 0;

    return 0;
};

void array_char_ptr_free(struct ArrayCharPtr *array) {
  free(array->arr);
}

int array_int_reserve(struct ArrayInt *array, size_t max_len) {
    array->arr = malloc(sizeof(char *) * max_len);
    if (array->arr == NULL) {
      return 1;
      free(array);
    }
    array->max_len = max_len;
    array->len = 0;

    return 0;
};

void array_int_free(struct ArrayInt *array) {
  free(array->arr);
}
