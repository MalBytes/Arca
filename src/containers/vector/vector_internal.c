#include "vector_internal.h"


/* Internal Helper Functions */
static bool vector_grow_helper(ArcaVector *vector) {
    void *arr = realloc(vector->data, vector->elem_size * vector->capacity * VECTOR_GROWTH_FACTOR);
    if (!arr) {
        return false; // Allocation failed
    }
    vector->data = arr;
    vector->capacity *= VECTOR_GROWTH_FACTOR;        

    return true;
}

static void vector_shrink_helper(ArcaVector *vector) {
    size_t new_cap = vector->capacity / VECTOR_SHRINK_FACTOR;
    if (new_cap < VECTOR_MIN_CAPACITY) {
        new_cap = VECTOR_MIN_CAPACITY;
    }

    void *arr = realloc(vector->data, vector->elem_size * new_cap);
    if (arr) {
        vector->data = arr;
        vector->capacity = new_cap;
    }
}
