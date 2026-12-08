#include "common.h"

static const char *const BOARD_KEYS[] = {"metric", "limit", "lang", "min_ms", "max_ms"};

int64_t srch_metric_value(const Video *video, const char *metric) {
    if (strcmp(metric, "cues") == 0) return video->cue_count;
    if (strcmp(metric, "coverage") == 0) return dom_coverage_bp(video);
    return dom_chars(video);
}

static int comes_before(const Video *left, const Video *right, const char *metric) {
    int64_t delta = srch_metric_value(left, metric) - srch_metric_value(right, metric);
    if (delta != 0) return delta > 0;
    return strcmp(left->vid, right->vid) < 0;
}

int srch_decode(const ParsedLine *line, const Registry *registry,
                Selection *selection, char *metric, char *error) {
    selection->items = NULL;
    selection->count = 0;
    const char *problem = lex_only(line, BOARD_KEYS, 5);
    if (problem != NULL) {
        strcpy(error, problem);
        return 0;
    }
    const char *metric_text = lex_pair(line, "metric");
    const char *limit_text = lex_pair(line, "limit");
    if (metric_text == NULL || limit_text == NULL) {
        strcpy(error, "ARG");
        return 0;
    }
    if (strcmp(metric_text, "cues") != 0 && strcmp(metric_text, "coverage") != 0 &&
        strcmp(metric_text, "chars") != 0) {
        strcpy(error, "ARG");
        return 0;
    }
    int64_t limit = 0;
    if (!lex_parse_int(limit_text, 1, 100, &limit, error)) return 0;
    const char *lang = lex_pair(line, "lang");
    if (lang != NULL && !lex_valid_tag(lang, 12)) {
        strcpy(error, "ARG");
        return 0;
    }
    const char *min_text = lex_pair(line, "min_ms");
    const char *max_text = lex_pair(line, "max_ms");
    int64_t low = 0;
    int64_t high = 0;
    if (min_text != NULL && !lex_parse_int(min_text, 0, 3600000, &low, error)) return 0;
    if (max_text != NULL && !lex_parse_int(max_text, 0, 3600000, &high, error)) return 0;
    if (min_text != NULL && max_text != NULL && low > high) {
        strcpy(error, "RANGE");
        return 0;
    }
    selection->items = (const Video **)malloc(sizeof(Video *) * (size_t)(registry->count + 1));
    if (selection->items == NULL) {
        strcpy(error, "STATE");
        return 0;
    }
    for (int index = 0; index < registry->count; ++index) {
        const Video *video = &registry->videos[index];
        if (lang != NULL && strcmp(video->lang, lang) != 0) continue;
        if (min_text != NULL && video->dur_ms < low) continue;
        if (max_text != NULL && video->dur_ms > high) continue;
        selection->items[selection->count++] = video;
    }
    for (int index = 1; index < selection->count; ++index) {
        const Video *current = selection->items[index];
        int position = index;
        while (position > 0 &&
               comes_before(current, selection->items[position - 1], metric_text)) {
            selection->items[position] = selection->items[position - 1];
            position--;
        }
        selection->items[position] = current;
    }
    if (limit < selection->count) selection->count = (int)limit;
    strcpy(metric, metric_text);
    return 1;
}

void srch_free(Selection *selection) {
    free(selection->items);
    selection->items = NULL;
    selection->count = 0;
}
