#include "common.h"

static bool known_filter_key(const char *key) {
    const char *keys[] = {"id", "path", "lang", "grade", "status",
                          "min_score", "max_score", "sort", "order", "limit"};
    for (size_t index = 0; index < sizeof(keys) / sizeof(keys[0]); index++) {
        if (strcmp(key, keys[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool valid_grade(const char *value) {
    return strcmp(value, "A") == 0 || strcmp(value, "B") == 0
        || strcmp(value, "C") == 0 || strcmp(value, "D") == 0
        || strcmp(value, "F") == 0 || strcmp(value, "-") == 0;
}

static bool valid_status(const char *value) {
    return strcmp(value, "PENDING") == 0 || strcmp(value, "CLEAN") == 0
        || strcmp(value, "REVIEW") == 0 || strcmp(value, "BLOCK") == 0;
}

static bool valid_sort(const char *value) {
    return strcmp(value, "id") == 0 || strcmp(value, "path") == 0
        || strcmp(value, "lang") == 0 || strcmp(value, "score") == 0
        || strcmp(value, "lines") == 0 || strcmp(value, "grade") == 0;
}

FilterSpec srch_parse_filter(int token_count, char tokens[][MAX_TOKEN],
                             int start, const char **error) {
    FilterSpec spec;
    memset(&spec, 0, sizeof(spec));
    snprintf(spec.sort, sizeof(spec.sort), "id");
    snprintf(spec.order, sizeof(spec.order), "ASC");
    spec.limit = 1000;
    spec.min_score = -1;
    spec.max_score = 10000;
    PairResult parsed = lex_parse_pairs(token_count, tokens, start);
    if (parsed.error != NULL) {
        *error = parsed.error;
        return spec;
    }
    for (int index = 0; index < parsed.count; index++) {
        if (!known_filter_key(parsed.items[index].key)) {
            *error = "BAD_KEY";
            return spec;
        }
    }
    for (int index = 0; index < parsed.count; index++) {
        Pair *pair = &parsed.items[index];
        if (strcmp(pair->key, "id") == 0 || strcmp(pair->key, "path") == 0
            || strcmp(pair->key, "lang") == 0) {
            DecodedText decoded;
            if (strcmp(pair->key, "id") == 0) {
                decoded = lex_decode_id(pair->value);
            } else if (strcmp(pair->key, "path") == 0) {
                decoded = lex_decode_path(pair->value);
            } else {
                decoded = lex_decode_lang(pair->value);
            }
            if (decoded.error != NULL) {
                *error = decoded.error;
                return spec;
            }
            if (strcmp(pair->key, "id") == 0) {
                spec.has_id = true;
                snprintf(spec.id, sizeof(spec.id), "%s", decoded.value);
            } else if (strcmp(pair->key, "path") == 0) {
                spec.has_path = true;
                snprintf(spec.path, sizeof(spec.path), "%s", decoded.value);
            } else {
                spec.has_lang = true;
                snprintf(spec.lang, sizeof(spec.lang), "%s", decoded.value);
            }
        } else if (strcmp(pair->key, "grade") == 0 || strcmp(pair->key, "status") == 0
                   || strcmp(pair->key, "sort") == 0 || strcmp(pair->key, "order") == 0) {
            char normalized[TEXT_CAP];
            if (strcmp(pair->key, "sort") == 0) {
                lex_lower(normalized, pair->value, sizeof(normalized));
            } else {
                lex_upper(normalized, pair->value, sizeof(normalized));
            }
            bool allowed = false;
            if (strcmp(pair->key, "grade") == 0) {
                allowed = valid_grade(normalized);
            } else if (strcmp(pair->key, "status") == 0) {
                allowed = valid_status(normalized);
            } else if (strcmp(pair->key, "sort") == 0) {
                allowed = valid_sort(normalized);
            } else {
                allowed = strcmp(normalized, "ASC") == 0 || strcmp(normalized, "DESC") == 0;
            }
            if (!allowed) {
                *error = "BAD_KEY";
                return spec;
            }
            if (strcmp(pair->key, "grade") == 0) {
                spec.has_grade = true;
                snprintf(spec.grade, sizeof(spec.grade), "%s", normalized);
            } else if (strcmp(pair->key, "status") == 0) {
                spec.has_status = true;
                snprintf(spec.status, sizeof(spec.status), "%s", normalized);
            } else if (strcmp(pair->key, "sort") == 0) {
                snprintf(spec.sort, sizeof(spec.sort), "%s", normalized);
            } else {
                snprintf(spec.order, sizeof(spec.order), "%s", normalized);
            }
        } else if (strcmp(pair->key, "limit") == 0) {
            DecodedInt decoded = lex_decode_int(pair->value, 1, 1000);
            if (decoded.error != NULL) {
                *error = decoded.error;
                return spec;
            }
            spec.limit = decoded.value;
        } else {
            int64_t low = strcmp(pair->key, "min_score") == 0 ? -1 : 0;
            DecodedInt decoded = lex_decode_int(pair->value, low, 10000);
            if (decoded.error != NULL) {
                *error = decoded.error;
                return spec;
            }
            if (strcmp(pair->key, "min_score") == 0) {
                spec.min_score = decoded.value;
            } else {
                spec.max_score = decoded.value;
            }
        }
    }
    if (spec.min_score > spec.max_score) {
        *error = "BAD_RANGE";
    }
    return spec;
}

static int compare_rows(const FileRecord *left, const FileRecord *right,
                        const FilterSpec *spec) {
    int primary = 0;
    if (strcmp(spec->sort, "score") == 0 || strcmp(spec->sort, "lines") == 0) {
        int64_t a = strcmp(spec->sort, "score") == 0 ? left->score : left->lines;
        int64_t b = strcmp(spec->sort, "score") == 0 ? right->score : right->lines;
        primary = a < b ? -1 : a > b ? 1 : 0;
    } else {
        const char *a = left->file_id;
        const char *b = right->file_id;
        if (strcmp(spec->sort, "path") == 0) {
            a = left->path;
            b = right->path;
        } else if (strcmp(spec->sort, "lang") == 0) {
            a = left->lang;
            b = right->lang;
        } else if (strcmp(spec->sort, "grade") == 0) {
            a = left->grade;
            b = right->grade;
        }
        primary = strcmp(a, b);
    }
    if (strcmp(spec->order, "DESC") == 0) {
        primary = -primary;
    }
    if (primary != 0) {
        return primary;
    }
    int path_order = strcmp(left->path, right->path);
    if (path_order != 0) {
        return path_order;
    }
    return strcmp(left->file_id, right->file_id);
}

static void insertion_sort(FileRecord *rows, int64_t count,
                           int (*compare)(const FileRecord *, const FileRecord *, const void *),
                           const void *context) {
    for (int64_t index = 1; index < count; index++) {
        FileRecord key = rows[index];
        int64_t cursor = index - 1;
        while (cursor >= 0 && compare(&rows[cursor], &key, context) > 0) {
            rows[cursor + 1] = rows[cursor];
            cursor--;
        }
        rows[cursor + 1] = key;
    }
}

static int compare_filter_context(const FileRecord *left, const FileRecord *right,
                                  const void *context) {
    return compare_rows(left, right, (const FilterSpec *)context);
}

void srch_filter(const Registry *registry, int token_count,
                 char tokens[][MAX_TOKEN], FILE *out) {
    const char *error = NULL;
    FilterSpec spec = srch_parse_filter(token_count, tokens, 1, &error);
    if (error != NULL) {
        fprintf(out, "ERR %s\n", error);
        return;
    }
    FileRecord *rows = NULL;
    int64_t count = 0;
    if (registry->count > 0) {
        rows = malloc((size_t)registry->count * sizeof(FileRecord));
        if (rows == NULL) {
            fprintf(out, "ERR ALLOC\n");
            return;
        }
    }
    for (int64_t index = 0; index < registry->count; index++) {
        const FileRecord *record = &registry->items[index];
        if (spec.has_id && strcmp(record->file_id, spec.id) != 0) continue;
        if (spec.has_path && strcmp(record->path, spec.path) != 0) continue;
        if (spec.has_lang && strcmp(record->lang, spec.lang) != 0) continue;
        if (spec.has_grade && strcmp(record->grade, spec.grade) != 0) continue;
        if (spec.has_status && strcmp(record->status, spec.status) != 0) continue;
        if (record->score < spec.min_score || record->score > spec.max_score) continue;
        rows[count++] = dom_clone(record);
    }
    insertion_sort(rows, count, compare_filter_context, &spec);
    if (count > spec.limit) {
        count = spec.limit;
    }
    fprintf(out, "OK FILTER count=%" PRId64 "\n", count);
    for (int64_t index = 0; index < count; index++) {
        const FileRecord *record = &rows[index];
        fprintf(out, "ROW id=%s path=%s lang=%s lines=%" PRId64 " score=%" PRId64
               " grade=%s status=%s audits=%" PRId64 "\n",
               record->file_id, record->path, record->lang, record->lines,
               record->score, record->grade, record->status, record->audits);
    }
    free(rows);
}

static int compare_leader(const FileRecord *left, const FileRecord *right,
                          const void *context) {
    (void)context;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    int path_order = strcmp(left->path, right->path);
    if (path_order != 0) {
        return path_order;
    }
    return strcmp(left->file_id, right->file_id);
}

void srch_leaderboard(const Registry *registry, int token_count,
                      char tokens[][MAX_TOKEN], FILE *out) {
    int64_t limit = 5;
    bool seen_limit = false;
    bool has_lang = false;
    char lang[4] = "";
    for (int index = 1; index < token_count; index++) {
        if (strchr(tokens[index], '=') != NULL) {
            char one[1][MAX_TOKEN];
            snprintf(one[0], sizeof(one[0]), "%s", tokens[index]);
            PairResult parsed = lex_parse_pairs(1, one, 0);
            if (parsed.error != NULL || !lex_pair_has(&parsed, "lang")) {
                fprintf(out, "ERR BAD_KEY\n");
                return;
            }
            if (has_lang) {
                fprintf(out, "ERR SYNTAX\n");
                return;
            }
            DecodedText decoded = lex_decode_lang(lex_pair_get(&parsed, "lang"));
            if (decoded.error != NULL) {
                fprintf(out, "ERR %s\n", decoded.error);
                return;
            }
            has_lang = true;
            snprintf(lang, sizeof(lang), "%s", decoded.value);
        } else {
            if (seen_limit) {
                fprintf(out, "ERR SYNTAX\n");
                return;
            }
            DecodedInt decoded = lex_decode_int(tokens[index], 1, 50);
            if (decoded.error != NULL) {
                fprintf(out, "ERR %s\n", decoded.error);
                return;
            }
            limit = decoded.value;
            seen_limit = true;
        }
    }
    FileRecord *rows = NULL;
    int64_t count = 0;
    if (registry->count > 0) {
        rows = malloc((size_t)registry->count * sizeof(FileRecord));
        if (rows == NULL) {
            fprintf(out, "ERR ALLOC\n");
            return;
        }
    }
    for (int64_t index = 0; index < registry->count; index++) {
        const FileRecord *record = &registry->items[index];
        if (record->audits <= 0) continue;
        if (has_lang && strcmp(record->lang, lang) != 0) continue;
        rows[count++] = dom_clone(record);
    }
    insertion_sort(rows, count, compare_leader, NULL);
    if (count > limit) {
        count = limit;
    }
    fprintf(out, "OK LEADERBOARD count=%" PRId64 "\n", count);
    for (int64_t index = 0; index < count; index++) {
        const FileRecord *record = &rows[index];
        fprintf(out, "RANK pos=%" PRId64 " id=%s score=%" PRId64 " path=%s grade=%s\n",
                index + 1, record->file_id, record->score, record->path, record->grade);
    }
    free(rows);
}
