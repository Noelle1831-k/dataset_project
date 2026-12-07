#include "app.h"

bool parse_region(char *tokens[], int count, Region *region, const char **error) {
    if (!count_args(count, 5)) {
        *error = "SYNTAX";
        return false;
    }
    int values[4] = {0, 0, 0, 0};
    int index = 1;
    while (index < 5) {
        if (!parse_bounded(tokens[index], -COORD_LIMIT, COORD_LIMIT,
                           &values[index - 1])) {
            *error = "ARG";
            return false;
        }
        index++;
    }
    if (values[0] > values[2] || values[1] > values[3]) {
        *error = "RANGE";
        return false;
    }
    region->x0 = values[0];
    region->y0 = values[1];
    region->x1 = values[2];
    region->y1 = values[3];
    return true;
}

bool intersects(const Frame *frame, const Region *region) {
    if (frame->x >= region->x1 || frame->x + frame->w <= region->x0) {
        return false;
    }
    if (frame->y >= region->y1 || frame->y + frame->h <= region->y0) {
        return false;
    }
    return true;
}

static int compare_ids(const void *left, const void *right) {
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

void range_scan(const Store *store, const Region *region, IdList *result) {
    result->count = 0;
    int index = 0;
    while (index < store->count) {
        if (intersects(&store->frames[index], region)) {
            strcpy(result->ids[result->count], store->frames[index].fid);
            result->count++;
        }
        index++;
    }
    qsort(result->ids, (size_t)result->count, sizeof(result->ids[0]), compare_ids);
}
