#include <stdio.h>
#include <assert.h>

#include "vector.h"

static int int_cmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int main(void) {
    int values[] = { 10, 5, 42, -3, 17, 99, 1, 99 };

    ArcaVector *vec = arca_vector_from_array(values, sizeof(int), sizeof(values) / sizeof(values[0]));

    int *max = arca_vector_max(vec, int_cmp);
    int *min = arca_vector_min(vec, int_cmp);

    size_t max_index = arca_vector_max_index(vec, int_cmp);
    size_t min_index = arca_vector_min_index(vec, int_cmp);

    printf("Max Value : %d\n", *max);
    printf("Max Index : %zu\n", max_index);

    printf("Min Value : %d\n", *min);
    printf("Min Index : %zu\n", min_index);

    assert(*max == 99);
    assert(max_index == 5);     // first occurrence of 99

    assert(*min == -3);
    assert(min_index == 3);

    puts("Min Max tests passed!");

    arca_vector_destroy(vec);

    return 0;
}