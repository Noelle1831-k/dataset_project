#include "app.h"

void query_buildings(const Empire *emp, LineList *out) {
    char line[LINE_MAX];
    for (int i = 0; i < BUILDING_COUNT; i++) {
        if (emp->buildings[i] > 0) {
            snprintf(line, sizeof(line), "B %s %d",
                     BUILDING_ORDER[i], emp->buildings[i]);
            lines_add(out, line);
        }
    }
    if (out->count == 0) {
        lines_add(out, "B NONE 0");
    }
}

void query_units(const Empire *emp, LineList *out) {
    char line[LINE_MAX];
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (emp->units[i] > 0) {
            snprintf(line, sizeof(line), "U %s %d",
                     UNIT_ORDER[i], emp->units[i]);
            lines_add(out, line);
        }
    }
    if (out->count == 0) {
        lines_add(out, "U NONE 0");
    }
}

void query_resources(const Empire *emp, int depth, LineList *out) {
    char line[LINE_MAX];
    snprintf(line, sizeof(line), "RES %lld %lld %lld %lld %d",
             emp->gold, emp->food, emp->wood, emp->turn, depth);
    lines_add(out, line);
}

void query_top(const Empire *emp, long long k, LineList *out) {
    Row rows[MAX_ROWS];
    char line[LINE_MAX];
    int count = top_k_rows(emp, k, rows);
    for (int i = 0; i < count; i++) {
        snprintf(line, sizeof(line), "T %d %s %d",
                 i + 1, rows[i].key, rows[i].count);
        lines_add(out, line);
    }
    if (out->count == 0) {
        lines_add(out, "T NONE 0");
    }
}

void query_range(const Empire *emp, long long low, long long high,
                 LineList *out) {
    char line[LINE_MAX];
    for (int i = 0; i < BUILDING_COUNT; i++) {
        long long count = emp->buildings[i];
        if (count >= low && count <= high) {
            snprintf(line, sizeof(line), "R %s %lld",
                     BUILDING_ORDER[i], count);
            lines_add(out, line);
        }
    }
    if (out->count == 0) {
        lines_add(out, "R NONE 0");
    }
}
