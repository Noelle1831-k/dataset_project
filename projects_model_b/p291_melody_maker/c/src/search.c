#include "common.h"

static int sort_key = 0;
static int sort_descending = 0;

int64_t srch_average_duration(const Track *track) {
    if (track->note_count == 0) return 0;
    return dom_beats(track) * 10000 / track->note_count;
}

int64_t srch_velocity_average(const Track *track) {
    if (track->note_count == 0) return 0;
    return dom_velocity(track) / track->note_count;
}

static int compare_tracks(const void *left, const void *right) {
    const Track *const *a = (const Track *const *)left;
    const Track *const *b = (const Track *const *)right;
    int64_t delta = 0;
    if (sort_key == 0) return strcmp(a[0]->id, b[0]->id);
    if (sort_key == 1) delta = (int64_t)a[0]->note_count - b[0]->note_count;
    if (sort_key == 2) delta = dom_beats(a[0]) - dom_beats(b[0]);
    if (sort_key == 3) delta = srch_average_duration(a[0]) - srch_average_duration(b[0]);
    if (sort_descending) delta = -delta;
    if (delta != 0) return delta < 0 ? -1 : 1;
    return strcmp(a[0]->id, b[0]->id);
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_query(Registry *reg, const ParsedLine *line) {
    char style[LABEL_CAP];
    char instrument[LABEL_CAP];
    bool filter_style = false;
    bool filter_instrument = false;
    const char *text = lex_value(line, "style");
    if (text != NULL) {
        if (dom_normalize_style(text, style, sizeof(style)) != ST_OK) return ST_BAD_ARG;
        filter_style = true;
    }
    text = lex_value(line, "instrument");
    if (text != NULL) {
        if (dom_normalize_instrument(text, instrument, sizeof(instrument)) != ST_OK) return ST_BAD_ARG;
        filter_instrument = true;
    }
    int64_t minimum = 0;
    int64_t maximum = 0;
    int64_t limit = 0;
    StatusCode status = lex_parse_int(line, "min_notes", false, 0, 0, 64, &minimum);
    if (status != ST_OK) return status;
    status = lex_parse_int(line, "max_notes", false, 64, 0, 64, &maximum);
    if (status != ST_OK) return status;
    status = lex_parse_int(line, "limit", false, 10, 1, 50, &limit);
    if (status != ST_OK) return status;
    text = lex_value(line, "sort");
    if (text == NULL) text = "id";
    if (strcmp(text, "id") == 0) sort_key = 0;
    else if (strcmp(text, "notes") == 0) sort_key = 1;
    else if (strcmp(text, "beats") == 0) sort_key = 2;
    else if (strcmp(text, "avgdur") == 0) sort_key = 3;
    else return ST_BAD_ARG;
    text = lex_value(line, "order");
    if (text == NULL) text = "asc";
    if (strcmp(text, "asc") == 0) sort_descending = 0;
    else if (strcmp(text, "desc") == 0) sort_descending = 1;
    else return ST_BAD_ARG;
    Track *all[MAX_TRACKS];
    int total = reg_ordered(reg, all, MAX_TRACKS);
    int selected = 0;
    for (int index = 0; index < total; ++index) {
        Track *track = all[index];
        if (filter_style && strcmp(track->style, style) != 0) continue;
        if (filter_instrument && strcmp(track->instrument, instrument) != 0) continue;
        if (track->note_count < minimum || track->note_count > maximum) continue;
        all[selected++] = track;
    }
    if (sort_key != 0) qsort(all, (size_t)selected, sizeof(Track *), compare_tracks);
    int page = selected < (int)limit ? selected : (int)limit;
    printf("OK QUERY count=%d\n", page);
    for (int index = 0; index < page; ++index) {
        Track *track = all[index];
        int low = 0;
        int high = 0;
        dom_bounds(track, &low, &high);
        printf("TRACK id=%s style=%s instrument=%s tempo=%d notes=%d beats=%" PRId64
               " avgdur_bp=%" PRId64 " low=%d high=%d velavg=%" PRId64 "\n",
               track->id, track->style, track->instrument, track->tempo,
               track->note_count, dom_beats(track), srch_average_duration(track),
               low, high, srch_velocity_average(track));
    }
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const ParsedLine *line) {
    const char *metric = lex_value(line, "metric");
    if (metric == NULL || strcmp(metric, "beats") == 0) {
        if (metric == NULL) return ST_BAD_ARG;
    }
    if (strcmp(metric, "beats") != 0 && strcmp(metric, "notes") != 0 &&
        strcmp(metric, "avgdur") != 0 && strcmp(metric, "velocity") != 0) {
        return ST_BAD_ARG;
    }
    char style[LABEL_CAP];
    bool filter_style = false;
    const char *text = lex_value(line, "style");
    if (text != NULL) {
        if (dom_normalize_style(text, style, sizeof(style)) != ST_OK) return ST_BAD_ARG;
        filter_style = true;
    }
    int64_t limit = 0;
    StatusCode status = lex_parse_int(line, "limit", false, 3, 1, 20, &limit);
    if (status != ST_OK) return status;
    RankRow rows[MAX_TRACKS];
    int count = 0;
    for (int index = 0; index < reg->count; ++index) {
        Track *track = &reg->tracks[index];
        if (filter_style && strcmp(track->style, style) != 0) continue;
        int64_t value = dom_velocity(track);
        if (strcmp(metric, "beats") == 0) value = dom_beats(track);
        if (strcmp(metric, "notes") == 0) value = track->note_count;
        if (strcmp(metric, "avgdur") == 0) value = srch_average_duration(track);
        memcpy(rows[count].id, track->id, strlen(track->id) + 1);
        rows[count].value = value;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    int page = count < (int)limit ? count : (int)limit;
    printf("OK LEADERBOARD count=%d\n", page);
    for (int index = 0; index < page; ++index) {
        printf("RANK rank=%d id=%s metric=%s value=%" PRId64 "\n",
               index + 1, rows[index].id, metric, rows[index].value);
    }
    return ST_OK;
}
