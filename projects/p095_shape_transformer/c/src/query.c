#include "app.h"

static int compare_id(const void *left, const void *right) {
    Shape *a = *(Shape **)left;
    Shape *b = *(Shape **)right;
    return strcmp(a->id, b->id);
}

int by_id(State *state, Shape *rows[], int cap) {
    int n = 0;
    int i;
    for (i = 0; i < state->count && n < cap; i += 1) {
        rows[n] = &state->shapes[i];
        n += 1;
    }
    qsort(rows, (size_t)n, sizeof(Shape *), compare_id);
    return n;
}

void print_shape(const Shape *shape) {
    printf("SHAPE %s %s %lld %lld %lld %lld %d %d %lld\n",
           shape->id, shape->kind, shape->x, shape->y,
           shape->w, shape->h, shape->rot, shape->skew, shape->area);
}

int cmd_list(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    Shape *rows[MAX_SHAPES];
    int count;
    int i;
    int write_index = 0;
    const char *kind = NULL;
    if (n != 2 && n != 3) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (n == 3) {
        kind = toks[2];
        if (!valid_kind(kind)) {
            printf("ERR ARG\n");
            return 0;
        }
    }
    count = by_id(state, rows, MAX_SHAPES);
    if (kind != NULL) {
        for (i = 0; i < count; i += 1) {
            if (strcmp(rows[i]->kind, kind) == 0) {
                rows[write_index] = rows[i];
                write_index += 1;
            }
        }
        count = write_index;
    }
    printf("OK LIST %d\n", count);
    for (i = 0; i < count; i += 1) {
        print_shape(rows[i]);
    }
    return 1;
}

int cmd_find(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    int index;
    if (n != 3) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (!valid_id(toks[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    index = find_index(state, toks[2]);
    if (index < 0) {
        printf("ERR NOENT\n");
        return 0;
    }
    printf("OK FIND 1\n");
    print_shape(&state->shapes[index]);
    return 1;
}

int cmd_intersect(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    long long x1;
    long long y1;
    long long x2;
    long long y2;
    const char *kind = NULL;
    Shape *all[MAX_SHAPES];
    Shape *rows[MAX_SHAPES];
    int count;
    int row_count = 0;
    int i;
    if (n != 6 && n != 7) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (!parse_integer(toks[2], &x1) || !parse_integer(toks[3], &y1) ||
        !parse_integer(toks[4], &x2) || !parse_integer(toks[5], &y2)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!in_range(x1, 0, 100000) || !in_range(y1, 0, 100000)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!in_range(x2, 0, 100000) || !in_range(y2, 0, 100000)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (x1 > x2 || y1 > y2) {
        printf("ERR ARG\n");
        return 0;
    }
    if (n == 7) {
        kind = toks[6];
        if (!valid_kind(kind)) {
            printf("ERR ARG\n");
            return 0;
        }
    }
    count = by_id(state, all, MAX_SHAPES);
    for (i = 0; i < count; i += 1) {
        Shape *shape = all[i];
        if (kind != NULL && strcmp(shape->kind, kind) != 0) {
            continue;
        }
        if (shape->x <= x2 && shape->x + shape->w >= x1) {
            if (shape->y <= y2 && shape->y + shape->h >= y1) {
                rows[row_count] = shape;
                row_count += 1;
            }
        }
    }
    printf("OK INTERSECT %d\n", row_count);
    for (i = 0; i < row_count; i += 1) {
        print_shape(rows[i]);
    }
    return 1;
}

int dispatch_query(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    if (n < 2) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (strcmp(toks[1], "LIST") == 0) {
        return cmd_list(state, toks, n);
    }
    if (strcmp(toks[1], "FIND") == 0) {
        return cmd_find(state, toks, n);
    }
    if (strcmp(toks[1], "INTERSECT") == 0) {
        return cmd_intersect(state, toks, n);
    }
    printf("ERR SYNTAX\n");
    return 0;
}
