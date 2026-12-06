#include <stdlib.h>
#include "sort_internal.h"


ArcaStatus arca_heapsort(void *base, size_t count, size_t elem_size, ArcaCompare cmp) {
    if (base == NULL || cmp == NULL || elem_size == 0) {
        return ARCA_INVALID_ARGUMENT;
    }

    if (count <= 1) {
        return ARCA_SUCCESS;
    }

    char buffer[256];
    bool heap_allocated = elem_size > sizeof(buffer);

    void *temp = heap_allocated ? malloc(elem_size) : buffer;

    if (temp == NULL) {
        return ARCA_OUT_OF_MEMORY;
    }

    heapsort_helper(base, count, elem_size, cmp, temp);

    if (heap_allocated) {
        free(temp);
    }

    return ARCA_SUCCESS;
}

ArcaStatus arca_introsort(void *base, size_t count, size_t elem_size, ArcaCompare cmp) {
    if (base == NULL || cmp == NULL || elem_size == 0) {
        return ARCA_INVALID_ARGUMENT; // Invalid input
    }

    if (count <= 1) {
        return ARCA_SUCCESS; // No need to sort
    }

    char buffer[256];
    bool heap_allocated = elem_size > sizeof(buffer);
    void *temp = heap_allocated ? malloc(elem_size) : buffer;

    if (temp == NULL) {
        return ARCA_OUT_OF_MEMORY; // Return if allocation fails
    }
    
    size_t depth = 2 * (size_t)floor(log2(count));
    char *start = (char *)base;
    char *end = start + (count * elem_size);
    introsort_helper(start, end, elem_size, cmp, depth, temp);

    /* Use insertion sort for the remaining small partailly sorted subarrays */
    insertion_sort_helper(start, end, elem_size, cmp, temp);

    if (heap_allocated) {
        free(temp);
    }

    return ARCA_SUCCESS;
}

ArcaStatus arca_insertion_sort(void *base, size_t count, size_t elem_size, ArcaCompare cmp) {
    if (base == NULL || cmp == NULL || elem_size == 0) {
        return ARCA_INVALID_ARGUMENT;
    }

    if (count <= 1) {
        return ARCA_SUCCESS;
    }

    char buffer[256];
    bool heap_allocated = elem_size > sizeof(buffer);

    void *temp = heap_allocated ? malloc(elem_size) : buffer;

    if (temp == NULL) {
        return ARCA_OUT_OF_MEMORY;
    }

    char *start = (char *)base;
    char *end = start + (count * elem_size);
    insertion_sort_helper(start, end, elem_size, cmp, temp);
    

    if (heap_allocated) {
        free(temp);
    }

    return ARCA_SUCCESS;
}
