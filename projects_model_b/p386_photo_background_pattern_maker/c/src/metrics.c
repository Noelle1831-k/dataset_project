#include "common.h"

static void met_push(Result *result, const char *line) {
    if (result->count >= RESULT_MAX_LINES) {
        return;
    }
    strcpy(result->lines[result->count], line);
    result->count += 1;
}

int64_t met_average_score(const Registry *registry) {
    const Canvas *canvases = registry->items;
    if (registry->count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int idx = 0; idx < registry->count; idx += 1) {
        total += dom_canvas_score(&canvases[idx]);
    }
    return total / registry->count;
}

void met_format_filter(Result *result, const Canvas **matches, int count) {
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "COUNT %d", count);
    met_push(result, line);
    for (int idx = 0; idx < count; idx += 1) {
        const Canvas *canvas = matches[idx];
        snprintf(line, sizeof(line), "MATCH %s %d %s %" PRId64,
                 canvas->id, canvas->tone, dom_pattern_name(canvas),
                 dom_canvas_score(canvas));
        met_push(result, line);
    }
}

void met_format_report(Result *result, const Registry *registry) {
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "TOTAL %d", reg_count(registry));
    met_push(result, line);
    snprintf(line, sizeof(line), "PATTERNED %d", reg_patterned_count(registry));
    met_push(result, line);
    snprintf(line, sizeof(line), "AVG_SCORE %" PRId64,
             met_average_score(registry));
    met_push(result, line);
    const Canvas *ranked[3];
    int count = srch_leaderboard(registry, ranked, 3);
    if (count == 0) {
        met_push(result, "TOP none");
        return;
    }
    for (int idx = 0; idx < count; idx += 1) {
        snprintf(line, sizeof(line), "TOP %d %s %" PRId64,
                 idx + 1, ranked[idx]->id, dom_canvas_score(ranked[idx]));
        met_push(result, line);
    }
}

void met_format_inspect(Result *result, const Canvas *canvas) {
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "CANVAS %s %d %d %d",
             canvas->id, canvas->width, canvas->height, canvas->tone);
    met_push(result, line);
    if (canvas->has_pattern) {
        const Pattern *p = &canvas->pattern;
        snprintf(line, sizeof(line), "PATTERN %s %d %d %s",
                 p->style, p->scale, p->opacity, p->color);
        met_push(result, line);
    } else {
        met_push(result, "PATTERN none");
    }
    snprintf(line, sizeof(line), "SHAPES %d", canvas->shape_count);
    met_push(result, line);
    snprintf(line, sizeof(line), "SCORE %" PRId64, dom_canvas_score(canvas));
    met_push(result, line);
}
