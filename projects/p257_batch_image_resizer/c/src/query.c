#include "app.h"

static void upper_status(const char *source, char *dest, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        dest[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    dest[index] = '\0';
}

void query_item_line(const Image *item) {
    printf("ITEM %d %s %d %d %d %d %s %s %s %d %d %lld %lld\n",
           item->image_id, item->fmt, item->src_w, item->src_h,
           item->box_w, item->box_h, item->mode, item->algo,
           item->status, item->out_w, item->out_h,
           item->out_bytes, item->saved);
}

const char *query_list(State *state, const char *status) {
    char wanted[16];
    int total = 0;
    int index = 0;
    if (status != NULL) {
        upper_status(status, wanted, sizeof(wanted));
        if (strcmp(wanted, "PENDING") != 0 && strcmp(wanted, "DONE") != 0) {
            return "BAD_STATUS";
        }
    }
    for (index = 0; index < state->table.count; index += 1) {
        const Image *item = table_at_const(&state->table, index);
        if (status == NULL || strcmp(item->status, wanted) == 0) {
            total += 1;
        }
    }
    printf("LIST %d\n", total);
    for (index = 0; index < state->table.count; index += 1) {
        const Image *item = table_at_const(&state->table, index);
        if (status == NULL || strcmp(item->status, wanted) == 0) {
            query_item_line(item);
        }
    }
    return NULL;
}
