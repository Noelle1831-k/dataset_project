#include "common.h"

typedef struct {
    int has_color;
    int has_priority;
    int has_min;
    int has_max;
    int has_linked;
    int has_title;
    int has_sort;
    int has_dir;
    int has_limit;
    char color[16];
    char title[49];
    int priority;
    int minimum;
    int maximum;
    int linked;
    char sort[16];
    int descending;
    int limit;
} FilterOptions;

typedef struct {
    Note note;
    int64_t score;
    int outgoing;
    int incoming;
} SearchRow;

static int g_sort_code = 4;
static int g_sort_desc = 1;

static int numeric_compare(int64_t left, int64_t right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int row_compare(const void *left_ptr, const void *right_ptr) {
    const SearchRow *left = (const SearchRow *)left_ptr;
    const SearchRow *right = (const SearchRow *)right_ptr;
    int compare = 0;
    if (g_sort_code == 0) {
        compare = strcmp(left->note.id, right->note.id);
    } else if (g_sort_code == 1) {
        compare = strcmp(left->note.title, right->note.title);
    } else {
        int64_t left_value = 0;
        int64_t right_value = 0;
        if (g_sort_code == 2) {
            left_value = left->note.words;
            right_value = right->note.words;
        } else if (g_sort_code == 3) {
            left_value = left->note.priority;
            right_value = right->note.priority;
        } else if (g_sort_code == 4) {
            left_value = left->score;
            right_value = right->score;
        } else if (g_sort_code == 5) {
            left_value = left->outgoing;
            right_value = right->outgoing;
        } else {
            left_value = left->incoming;
            right_value = right->incoming;
        }
        compare = numeric_compare(left_value, right_value);
    }
    if (compare != 0) {
        return g_sort_desc ? -compare : compare;
    }
    return strcmp(left->note.id, right->note.id);
}

static int sort_code(const char *field) {
    if (strcmp(field, "id") == 0) return 0;
    if (strcmp(field, "title") == 0) return 1;
    if (strcmp(field, "words") == 0) return 2;
    if (strcmp(field, "priority") == 0) return 3;
    if (strcmp(field, "score") == 0) return 4;
    if (strcmp(field, "out") == 0) return 5;
    return 6;
}

static int parse_filter(Token args[], int argc, FilterOptions *options) {
    memset(options, 0, sizeof(FilterOptions));
    options->maximum = 100000;
    options->limit = 100;
    memcpy(options->sort, "score", 6);
    options->descending = 1;
    for (int index = 0; index < argc; index += 1) {
        char key[20];
        char value[64];
        if (!lex_split_pair(args[index], key, value)) return 0;
        if (strcmp(key, "color") == 0 && !options->has_color) {
            if (strlen(value) > 15 || !dom_is_color(value)) {
                err_set("BAD_VALUE");
                return 0;
            }
            options->has_color = 1;
            memcpy(options->color, value, strlen(value) + 1);
        } else if (strcmp(key, "priority") == 0 && !options->has_priority) {
            long long number = 0;
            if (!lex_parse_int(value, 1, 5, &number)) return 0;
            options->has_priority = 1;
            options->priority = (int)number;
        } else if (strcmp(key, "min_words") == 0 && !options->has_min) {
            long long number = 0;
            if (!lex_parse_int(value, 0, 100000, &number)) return 0;
            options->has_min = 1;
            options->minimum = (int)number;
        } else if (strcmp(key, "max_words") == 0 && !options->has_max) {
            long long number = 0;
            if (!lex_parse_int(value, 0, 100000, &number)) return 0;
            options->has_max = 1;
            options->maximum = (int)number;
        } else if (strcmp(key, "linked") == 0 && !options->has_linked) {
            long long number = 0;
            if (!lex_parse_int(value, 0, 1, &number)) return 0;
            options->has_linked = 1;
            options->linked = (int)number;
        } else if (strcmp(key, "title") == 0 && !options->has_title) {
            if (!lex_parse_text(value, options->title, "BAD_VALUE")) return 0;
            options->has_title = 1;
        } else if (strcmp(key, "sort") == 0 && !options->has_sort) {
            if (strlen(value) > 15 || !dom_is_sort_field(value)) {
                err_set("BAD_VALUE");
                return 0;
            }
            options->has_sort = 1;
            memcpy(options->sort, value, strlen(value) + 1);
        } else if (strcmp(key, "dir") == 0 && !options->has_dir) {
            if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
                err_set("BAD_VALUE");
                return 0;
            }
            options->has_dir = 1;
            options->descending = strcmp(value, "desc") == 0;
        } else if (strcmp(key, "limit") == 0 && !options->has_limit) {
            long long number = 0;
            if (!lex_parse_int(value, 1, 100, &number)) return 0;
            options->has_limit = 1;
            options->limit = (int)number;
        } else {
            err_set("BAD_FIELD");
            return 0;
        }
    }
    if (options->minimum > options->maximum) {
        err_set("ARG");
        return 0;
    }
    return 1;
}

static int option_matches(Registry *registry, Note *note, FilterOptions *options) {
    if (options->has_color && strcmp(note->color, options->color) != 0) return 0;
    if (options->has_priority && note->priority != options->priority) return 0;
    if (options->has_min && note->words < options->minimum) return 0;
    if (options->has_max && note->words > options->maximum) return 0;
    if (options->has_title && strcmp(note->title, options->title) != 0) return 0;
    if (options->has_linked && ((options->linked == 1) != reg_linked(registry, note->id))) return 0;
    return 1;
}

StatusCode srch_filter(Registry *registry, Token args[], int argc, Output *output) {
    FilterOptions options;
    if (!parse_filter(args, argc, &options)) return ST_BAD_ARG;
    SearchRow rows[MAX_NOTES];
    Note matched[MAX_NOTES];
    int count = 0;
    for (int index = 0; index < registry->note_count; index += 1) {
        Note *note = &registry->notes[index];
        if (!note->active || !option_matches(registry, note, &options)) continue;
        rows[count].note = *note;
        rows[count].outgoing = 0;
        rows[count].incoming = 0;
        reg_degrees(registry, note->id, &rows[count].outgoing, &rows[count].incoming);
        rows[count].score = dom_score(note, rows[count].outgoing, rows[count].incoming);
        matched[count] = *note;
        count += 1;
    }
    Summary summary;
    met_summarize(matched, count, &summary);
    g_sort_code = sort_code(options.sort);
    g_sort_desc = options.descending;
    qsort(rows, (size_t)count, sizeof(SearchRow), row_compare);
    snprintf(output->lines[0].text, LINE_CAP,
             "RESULT count=%" PRId64 " avg_words=%" PRId64 " median_words=%" PRId64
             " p90_words=%" PRId64,
             summary.count, summary.average, summary.median, summary.p90);
    output->count = 1;
    for (int index = 0; index < count && index < options.limit; index += 1) {
        met_note_row(registry, &rows[index].note, output->lines[output->count].text);
        output->count += 1;
    }
    return ST_OK;
}
