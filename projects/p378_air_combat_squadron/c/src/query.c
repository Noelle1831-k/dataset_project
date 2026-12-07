#include "app.h"

static int id_compare(const void *left, const void *right) {
    const Plane *a = *(Plane *const *)left;
    const Plane *b = *(Plane *const *)right;
    return strcmp(a->pid, b->pid);
}

static int matches(const Plane *plane, const char *field, const char *op, int value) {
    return compare_values(plane_field(plane, field), op, value);
}

int cmd_query(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (n != 4) {
        printf("ERR ARG\n");
        return 0;
    }
    int value = 0;
    if (!valid_query_field(tokens[1]) || !valid_op(tokens[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[3], -100000, 100000, &value)) {
        printf("ERR ARG\n");
        return 0;
    }
    Plane *list[MAX_PLANES];
    int count = squadron_collect(sq, list);
    qsort(list, (size_t)count, sizeof(Plane *), id_compare);
    int matched = 0;
    for (int i = 0; i < count; i++) {
        if (matches(list[i], tokens[1], tokens[2], value)) {
            matched++;
        }
    }
    printf("OK QUERY %d\n", matched);
    for (int i = 0; i < count; i++) {
        if (matches(list[i], tokens[1], tokens[2], value)) {
            printf("%s\n", list[i]->pid);
        }
    }
    return 0;
}
