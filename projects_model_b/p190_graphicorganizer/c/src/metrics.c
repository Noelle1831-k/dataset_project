#include "common.h"

StatusCode met_format_element(const Element *entry, char *out, size_t size) {
    int written = snprintf(out, size,
        "ELEM id=%s kind=%s x=%" PRId64 " y=%" PRId64 " w=%" PRId64
        " h=%" PRId64 " layer=%" PRId64 " style=%s label=%s area=%" PRId64,
        entry->id, entry->kind, entry->x, entry->y, entry->w, entry->h,
        entry->layer, entry->style, entry->label, dom_area(entry));
    return written >= 0 && (size_t)written < size ? ST_OK : ST_BAD_ARG;
}

StatusCode met_format_rollback(int64_t applied, int64_t depth, char *out, size_t size) {
    int written = snprintf(out, size, "OK ROLLBACK applied=%" PRId64 " depth=%" PRId64,
                           applied, depth);
    return written >= 0 && (size_t)written < size ? ST_OK : ST_BAD_ARG;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left, b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

static int64_t percentile(const int64_t *values, size_t count, int64_t percent) {
    int64_t index = (percent * (int64_t)count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= (int64_t)count) index = (int64_t)count - 1;
    return values[index];
}

static bool area_before(const Element *a, const Element *b) {
    int64_t aa = dom_area(a), ba = dom_area(b);
    if (aa != ba) return aa > ba;
    return strcmp(a->id, b->id) < 0;
}

StatusCode met_stats(const Registry *reg, const Grid *grid, FILE *stream) {
    size_t count = reg_count(reg);
    int64_t total = 0;
    int64_t *areas = count ? (int64_t *)malloc(count * sizeof(int64_t)) : NULL;
    if (count && !areas) return ST_BAD_ARG;
    for (size_t i = 0; i < count; ++i) {
        areas[i] = dom_area(&reg->items[i]);
        total += areas[i];
    }
    qsort(areas, count, sizeof(int64_t), compare_i64);
    fprintf(stream, "COUNT total=%zu capacity=%" PRId64 "\n", count, grid->cols * grid->rows);
    if (count == 0) {
        fprintf(stream, "AREA total=0 mean=0 median=0 p90=0\n");
    } else {
        int64_t median = count % 2 ? areas[count / 2]
                         : (areas[count / 2 - 1] + areas[count / 2]) / 2;
        fprintf(stream, "AREA total=%" PRId64 " mean=%" PRId64 " median=%" PRId64
                " p90=%" PRId64 "\n", total, total / (int64_t)count, median,
                percentile(areas, count, 90));
    }
    fprintf(stream, "KIND shape=%" PRId64 " icon=%" PRId64 " image=%" PRId64
            " label=%" PRId64 "\n", reg_kind_count(reg, "shape"), reg_kind_count(reg, "icon"),
            reg_kind_count(reg, "image"), reg_kind_count(reg, "label"));
    for (int64_t layer = 0; layer <= 99; ++layer) {
        size_t layer_count = reg_layer_count(reg, layer);
        if (layer_count) fprintf(stream, "LAYER layer=%" PRId64 " count=%zu\n", layer, layer_count);
    }
    fprintf(stream, "GRID cols=%" PRId64 " rows=%" PRId64 " cell=%" PRId64
            " gap=%" PRId64 "\n", grid->cols, grid->rows, grid->cell, grid->gap);
    Element *ranked = count ? (Element *)malloc(count * sizeof(Element)) : NULL;
    if (count && !ranked) { free(areas); return ST_BAD_ARG; }
    memcpy(ranked, reg->items, count * sizeof(Element));
    for (size_t i = 1; i < count; ++i) {
        Element hold = ranked[i];
        size_t j = i;
        while (j > 0 && area_before(&hold, &ranked[j - 1])) {
            ranked[j] = ranked[j - 1];
            j -= 1;
        }
        ranked[j] = hold;
    }
    size_t top = count < 5 ? count : 5;
    for (size_t i = 0; i < top; ++i)
        fprintf(stream, "TOP rank=%zu id=%s area=%" PRId64 "\n", i + 1,
                ranked[i].id, dom_area(&ranked[i]));
    free(ranked);
    free(areas);
    return ST_OK;
}
