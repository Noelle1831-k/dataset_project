#include "common.h"

static const char *FILTER_KEYS[] = {"nb", "tag", "minw", "maxw", "pinned",
                                    "sort", "top"};
static int srch_mode = 0;

static bool srch_tag_ok(const char *value) {
    size_t i;
    size_t len = strlen(value);
    if (len == 0 || len > 12) {
        return false;
    }
    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)value[i];
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    Note *left = *(Note *const *)left_ptr;
    Note *right = *(Note *const *)right_ptr;
    if (srch_mode == 0) {
        if (left->words != right->words) {
            return left->words > right->words ? -1 : 1;
        }
    }
    if (srch_mode == 0 || srch_mode == 1) {
        int diff = strcmp(left->title, right->title);
        if (diff != 0) {
            return diff;
        }
    }
    if (left->id == right->id) {
        return 0;
    }
    return left->id < right->id ? -1 : 1;
}

static int srch_collect(Registry *reg, int64_t nb_id, const Param *tag,
                        int64_t minw, int64_t maxw, int64_t pinned,
                        Note **rows) {
    Note *found[NC_MAX_NOTES];
    int total = reg_notes_in(reg, nb_id, found, NC_MAX_NOTES);
    int count = 0;
    int i;
    for (i = 0; i < total; i++) {
        Note *note = found[i];
        if (tag != NULL && strcmp(note->tags[0], tag->value) != 0) {
            int t;
            bool hit = false;
            for (t = 0; t < note->tag_count; t++) {
                if (strcmp(note->tags[t], tag->value) == 0) {
                    hit = true;
                }
            }
            if (!hit) {
                continue;
            }
        }
        if (note->words < minw || note->words > maxw) {
            continue;
        }
        if (pinned >= 0 && note->pinned != pinned) {
            continue;
        }
        rows[count++] = note;
    }
    return count;
}

int srch_filter(Registry *reg, const Params *params, Output *out, char *err) {
    const Param *nb_param;
    const Param *tag_param;
    const Param *sort_param;
    int64_t nb_id;
    int64_t minw;
    int64_t maxw;
    int64_t pinned;
    int64_t top;
    Note *rows[NC_MAX_NOTES];
    int count;
    int limit;
    int i;
    char line[NC_LINE_MAX];
    if (lex_reject_unknown(params, FILTER_KEYS, 7, err) != 0) {
        return -1;
    }
    nb_param = lex_find(params, "nb");
    if (nb_param == NULL) {
        strcpy(err, "ARGS");
        return -1;
    }
    if (lex_decode_int(nb_param->value, &nb_id, err) != 0 ||
        lex_int_param(params, "minw", FILTER_KEYS, 7, false, 0, &minw, err) != 0 ||
        lex_int_param(params, "maxw", FILTER_KEYS, 7, false, NC_WORDS_MAX, &maxw, err) != 0 ||
        lex_int_param(params, "pinned", FILTER_KEYS, 7, false, -1, &pinned, err) != 0 ||
        lex_int_param(params, "top", FILTER_KEYS, 7, false, 0, &top, err) != 0) {
        return -1;
    }
    sort_param = lex_find(params, "sort");
    tag_param = lex_find(params, "tag");
    if (reg_find_notebook(reg, nb_id) == NULL) {
        strcpy(err, "NO_NB");
        return -1;
    }
    if (tag_param != NULL && !srch_tag_ok(tag_param->value)) {
        strcpy(err, "VALUE");
        return -1;
    }
    srch_mode = 0;
    if (sort_param != NULL) {
        if (strcmp(sort_param->value, "title") == 0) {
            srch_mode = 1;
        } else if (strcmp(sort_param->value, "id") == 0) {
            srch_mode = 2;
        } else if (strcmp(sort_param->value, "words") != 0) {
            strcpy(err, "VALUE");
            return -1;
        }
    }
    if (dom_check_words(minw, err) != 0 || dom_check_words(maxw, err) != 0) {
        return -1;
    }
    if (minw > maxw) {
        strcpy(err, "ARGS");
        return -1;
    }
    if (pinned < -1 || pinned > 1) {
        strcpy(err, "VALUE");
        return -1;
    }
    if (top < 0 || top > 200) {
        strcpy(err, "VALUE");
        return -1;
    }
    count = srch_collect(reg, nb_id, tag_param, minw, maxw, pinned, rows);
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(Note *), srch_compare);
    }
    limit = (top > 0 && top < count) ? (int)top : count;
    snprintf(line, sizeof(line), "OK FILTER %d", limit);
    out_push(out, line);
    for (i = 0; i < limit; i++) {
        dom_note_row(rows[i], line, sizeof(line));
        out_push(out, line);
    }
    return 0;
}
