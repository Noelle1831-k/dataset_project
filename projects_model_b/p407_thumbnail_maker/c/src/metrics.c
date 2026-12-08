#include "common.h"

void met_item_line(const Entity *entity, char *out, size_t cap) {
    snprintf(out, cap, "ITEM id=%s width=%d height=%d style=%s filter=%s state=%s score=%d",
             entity->ident, entity->width, entity->height, entity->style,
             entity->filter_name, entity->state, entity->score);
}

void met_project_line(const Entity *entity, char *out, size_t cap) {
    snprintf(out, cap, "PROJECT id=%s title=%s width=%d height=%d style=%s "
             "filter=%s state=%s revision=%d renders=%d score=%d checksum=%" PRId64,
             entity->ident, entity->title, entity->width, entity->height,
             entity->style, entity->filter_name, entity->state, entity->revision,
             entity->renders, entity->score, entity->checksum);
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

bool met_summary_line(const Registry *reg, char *out, size_t cap) {
    Entity items[MAX_ENTITIES];
    int64_t areas[MAX_ENTITIES];
    int total = reg_ordered(reg, items, MAX_ENTITIES);
    int ready = 0;
    int64_t width_total = 0;
    int64_t height_total = 0;
    int64_t score_total = 0;
    int64_t area_total = 0;
    int score_max = 0;
    int64_t median;
    int middle;
    int p90_index;
    int i;
    if (total == 0) return false;
    for (i = 0; i < total; i++) {
        int64_t area = (int64_t)items[i].width * items[i].height;
        if (strcmp(items[i].state, "READY") == 0) ready++;
        areas[i] = area;
        area_total += area;
        width_total += items[i].width;
        height_total += items[i].height;
        score_total += items[i].score;
        if (items[i].score > score_max) score_max = items[i].score;
    }
    qsort(areas, (size_t)total, sizeof(int64_t), compare_i64);
    middle = total / 2;
    if (total % 2 == 0) {
        median = (areas[middle - 1] + areas[middle]) / 2;
    } else {
        median = areas[middle];
    }
    p90_index = (9 * total + 9) / 10 - 1;
    snprintf(out, cap, "SUMMARY count=%d ready=%d draft=%d area_total=%" PRId64
             " width_avg=%" PRId64 " height_avg=%" PRId64 " score_avg=%" PRId64
             " area_median=%" PRId64 " area_p90=%" PRId64 " score_max=%d",
             total, ready, total - ready, area_total, width_total / total,
             height_total / total, score_total / total, median,
             areas[p90_index], score_max);
    return true;
}
