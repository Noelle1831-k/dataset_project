#include "common.h"

static int cmp_area(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_item_report(const Element *element, char *buffer, size_t cap) {
    i64 perimeter = 2 * (element->w + element->h);
    snprintf(buffer, cap, "REPORT id=%s area=%" PRId64 " perimeter=%" PRId64,
             element->eid, dom_area(element), perimeter);
}

StatusCode met_summary_report(const Registry *registry, char *buffer, size_t cap) {
    ElementList elements;
    i64 *areas = NULL;
    i64 count;
    i64 total = 0;
    i64 median;
    i64 p90;
    i64 rank;
    i64 width = 0;
    i64 height = 0;
    i64 overlaps;
    i64 occupancy;
    size_t index;
    if (reg_all(registry, &elements) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (elements.count == 0) {
        snprintf(buffer, cap,
                 "REPORT count=0 area_total=0 area_mean=0 area_median=0 "
                 "area_p90=0 bbox_w=0 bbox_h=0 overlaps=0 occupancy_bp=0");
        list_free(&elements);
        return ST_OK;
    }
    areas = (i64 *)malloc(elements.count * sizeof(i64));
    if (areas == NULL) {
        list_free(&elements);
        return ST_BAD_ARG;
    }
    for (index = 0; index < elements.count; ++index) {
        areas[index] = dom_area(&elements.items[index]);
        total += areas[index];
    }
    qsort(areas, elements.count, sizeof(i64), cmp_area);
    count = (i64)elements.count;
    median = areas[count / 2];
    if (count % 2 == 0) {
        median = (areas[count / 2 - 1] + areas[count / 2]) / 2;
    }
    rank = (9 * count + 9) / 10;
    p90 = areas[rank - 1];
    reg_bounds(registry, &width, &height);
    overlaps = srch_count_overlaps(&elements);
    occupancy = total * 10000 / 1000000;
    snprintf(buffer, cap,
             "REPORT count=%" PRId64 " area_total=%" PRId64 " area_mean=%" PRId64
             " area_median=%" PRId64 " area_p90=%" PRId64 " bbox_w=%" PRId64
             " bbox_h=%" PRId64 " overlaps=%" PRId64 " occupancy_bp=%" PRId64,
             count, total, total / count, median, p90, width, height, overlaps, occupancy);
    free(areas);
    list_free(&elements);
    return ST_OK;
}

void met_emit_filter(const ElementList *elements, FILE *out) {
    char row[256];
    size_t index;
    for (index = 0; index < elements->count; ++index) {
        dom_row(&elements->items[index], row, sizeof(row));
        fprintf(out, "%s\n", row);
    }
    fprintf(out, "COUNT n=%zu\n", elements->count);
}
