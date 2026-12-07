#include "common.h"
#include <stdarg.h>

void met_buf_init(TextBuffer *buffer) {
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
}

void met_buf_reset(TextBuffer *buffer) {
    buffer->length = 0;
    if (buffer->data != NULL && buffer->capacity > 0) {
        buffer->data[0] = '\0';
    }
}

void met_buf_free(TextBuffer *buffer) {
    free(buffer->data);
    met_buf_init(buffer);
}

int met_emit(TextBuffer *buffer, const char *text) {
    size_t extra = strlen(text);
    size_t needed = buffer->length + extra + 1;
    if (needed > buffer->capacity) {
        size_t capacity = buffer->capacity == 0 ? 128 : buffer->capacity;
        char *grown;
        while (capacity < needed) {
            capacity *= 2;
        }
        grown = (char *)realloc(buffer->data, capacity);
        if (grown == NULL) {
            return 0;
        }
        buffer->data = grown;
        buffer->capacity = capacity;
    }
    memcpy(buffer->data + buffer->length, text, extra + 1);
    buffer->length += extra;
    return 1;
}

int met_emitf(TextBuffer *buffer, const char *format, ...) {
    char text[512];
    va_list args;
    int written;
    va_start(args, format);
    written = vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (written < 0) {
        return 0;
    }
    return met_emit(buffer, text);
}

void met_filter(TextBuffer *buffer, const ItemList *list) {
    int64_t spend = 0;
    int64_t value = 0;
    for (size_t index = 0; index < list->count; index++) {
        spend += list->items[index].qty * list->items[index].cents;
        value += list->items[index].qty * list->items[index].priority;
    }
    met_emitf(buffer, "FILTER count=%zu spend=%" PRId64 " value=%" PRId64 "\n",
              list->count, spend, value);
    for (size_t index = 0; index < list->count; index++) {
        const Item *item = &list->items[index];
        met_emitf(buffer,
                  "ITEM id=%s cat=%s qty=%" PRId64 " cents=%" PRId64
                  " priority=%" PRId64 "\n",
                  item->id, item->cat, item->qty, item->cents, item->priority);
    }
}

static int compare_priorities(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_report(TextBuffer *buffer, const Registry *registry) {
    size_t count = reg_size(registry);
    int64_t qty = 0;
    int64_t spend = 0;
    int64_t value = 0;
    int64_t priority_sum = 0;
    int64_t average = 0;
    int64_t median = 0;
    char top[128];
    int64_t *priorities;
    for (size_t index = 0; index < registry->count; index++) {
        const Item *item = &registry->rows[index];
        qty += item->qty;
        spend += item->qty * item->cents;
        value += item->qty * item->priority;
        priority_sum += item->priority;
    }
    priorities = NULL;
    if (count > 0) {
        priorities = (int64_t *)malloc(count * sizeof(int64_t));
        if (priorities != NULL) {
            for (size_t index = 0; index < count; index++) {
                priorities[index] = registry->rows[index].priority;
            }
            qsort(priorities, count, sizeof(int64_t), compare_priorities);
            median = priorities[(count - 1) / 2];
            free(priorities);
        }
        average = priority_sum / (int64_t)count;
        srch_top_ids(registry, 3, top, sizeof(top));
    } else {
        snprintf(top, sizeof(top), "-");
    }
    met_emitf(buffer,
              "REPORT items=%zu qty=%" PRId64 " spend=%" PRId64
              " value=%" PRId64 " avgp=%" PRId64 " medp=%" PRId64
              " top=%s\n",
              count, qty, spend, value, average, median, top);
}
