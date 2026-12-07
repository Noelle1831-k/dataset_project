#include "common.h"

typedef struct {
    const char *metric;
    int by_id;
    int descending;
} SortSpec;

static int64_t sort_value(const Document *doc, const char *metric)
{
    if (strcmp(metric, "score") == 0) {
        return dom_score(doc);
    }
    if (strcmp(metric, "chars") == 0) {
        return dom_chars(doc);
    }
    if (strcmp(metric, "words") == 0) {
        return dom_words(doc);
    }
    return doc->revision;
}

static int compare_docs(const Document *left, const Document *right, const SortSpec *spec)
{
    int result;
    if (!spec->by_id) {
        int64_t left_value = sort_value(left, spec->metric);
        int64_t right_value = sort_value(right, spec->metric);
        if (left_value != right_value) {
            result = left_value < right_value ? -1 : 1;
            return spec->descending ? -result : result;
        }
    }
    result = strcmp(left->id, right->id);
    return spec->descending && spec->by_id ? -result : result;
}

static void insertion_sort(Document *docs, int count, const SortSpec *spec)
{
    for (int index = 1; index < count; index += 1) {
        Document key = docs[index];
        int pos = index - 1;
        while (pos >= 0 && compare_docs(&docs[pos], &key, spec) > 0) {
            docs[pos + 1] = docs[pos];
            pos -= 1;
        }
        docs[pos + 1] = key;
    }
}

static bool matches(const Document *doc, const char *query, const char *theme,
                    const char *status)
{
    char needle[MAX_TEXT + 1];
    char raw[MAX_TEXT + 1];
    char title_plain[MAX_TITLE + 1];
    char title_raw[MAX_TITLE + 1];
    char text_lower[MAX_TEXT + 1];
    if (theme[0] != '\0' && strcmp(doc->theme, theme) != 0) {
        return false;
    }
    if (status[0] != '\0' && strcmp(dom_life_name(doc->status), status) != 0) {
        return false;
    }
    if (query[0] == '\0') {
        return true;
    }
    lex_decode(query, needle);
    lex_lower_copy(needle, needle, MAX_TEXT + 1);
    lex_lower_copy(query, raw, MAX_TEXT + 1);
    snprintf(title_plain, sizeof(title_plain), "%s", doc->title);
    for (int index = 0; title_plain[index] != '\0'; index += 1) {
        if (title_plain[index] == '_') {
            title_plain[index] = ' ';
        }
    }
    lex_lower_copy(title_plain, title_plain, MAX_TITLE + 1);
    lex_lower_copy(doc->title, title_raw, MAX_TITLE + 1);
    lex_lower_copy(doc->text, text_lower, MAX_TEXT + 1);
    return strstr(text_lower, needle) != NULL || strstr(title_plain, needle) != NULL ||
           strstr(title_raw, raw) != NULL;
}

void srch_search(const Document *docs, int count, const Args *args, OpResult *out)
{
    static const char *allowed[] = {"query", "theme", "status", "sort", "order", "limit"};
    static const char *sort_names[] = {"id", "chars", "words", "score", "revision"};
    const char *query = lex_arg(args, "query");
    const char *theme = lex_arg(args, "theme");
    const char *status = lex_arg(args, "status");
    const char *sort = lex_arg(args, "sort");
    const char *order = lex_arg(args, "order");
    const char *raw_limit = lex_arg(args, "limit");
    Document matched[REG_CAP];
    int64_t limit = 10;
    int total = 0;
    char line[MAX_LINE_LEN];
    if (query == NULL) query = "";
    if (theme == NULL) theme = "";
    if (status == NULL) status = "";
    if (sort == NULL) sort = "id";
    if (order == NULL) order = "asc";
    if (!lex_clean_keys(args, allowed, 6)) {
        result_err(out, "ARG");
        return;
    }
    if (!lex_text_ok(query)) {
        result_err(out, "RANGE");
        return;
    }
    if (theme[0] != '\0' && !lex_theme_ok(theme)) {
        result_err(out, "DOMAIN");
        return;
    }
    if (status[0] != '\0' && !lex_status_ok(status)) {
        result_err(out, "DOMAIN");
        return;
    }
    bool known_sort = false;
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(sort, sort_names[index]) == 0) {
            known_sort = true;
        }
    }
    if (!known_sort || (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) ||
        (raw_limit != NULL && !lex_parse_int(raw_limit, 1, 50, &limit))) {
        result_err(out, "ARG");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        if (matches(&docs[index], query, theme, status)) {
            matched[total] = docs[index];
            total += 1;
        }
    }
    SortSpec spec;
    spec.metric = sort;
    spec.by_id = strcmp(sort, "id") == 0;
    spec.descending = strcmp(order, "desc") == 0;
    insertion_sort(matched, total, &spec);
    int shown = (int)(limit < total ? limit : total);
    snprintf(line, sizeof(line), "OK SEARCH count=%d shown=%d", total, shown);
    result_ok(out, line);
    for (int index = 0; index < shown; index += 1) {
        char canonical[MAX_LINE_LEN];
        dom_canonical(&matched[index], canonical, sizeof(canonical));
        snprintf(line, sizeof(line), "DOC %s", canonical);
        result_add(out, line);
    }
}

void srch_leaderboard(const Document *docs, int count, const Args *args, OpResult *out)
{
    static const char *allowed[] = {"metric", "theme", "limit"};
    const char *metric = lex_arg(args, "metric");
    const char *theme = lex_arg(args, "theme");
    const char *raw_limit = lex_arg(args, "limit");
    Document eligible[REG_CAP];
    int64_t limit = 5;
    int total = 0;
    char line[MAX_LINE_LEN];
    if (metric == NULL) metric = "score";
    if (theme == NULL) theme = "";
    if (!lex_clean_keys(args, allowed, 3)) {
        result_err(out, "ARG");
        return;
    }
    if (strcmp(metric, "score") != 0 && strcmp(metric, "chars") != 0 &&
        strcmp(metric, "words") != 0 && strcmp(metric, "revision") != 0) {
        result_err(out, "ARG");
        return;
    }
    if (theme[0] != '\0' && !lex_theme_ok(theme)) {
        result_err(out, "DOMAIN");
        return;
    }
    if (raw_limit != NULL && !lex_parse_int(raw_limit, 1, 20, &limit)) {
        result_err(out, "ARG");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        if (theme[0] == '\0' || strcmp(docs[index].theme, theme) == 0) {
            eligible[total] = docs[index];
            total += 1;
        }
    }
    SortSpec spec;
    spec.metric = metric;
    spec.by_id = 0;
    spec.descending = 1;
    insertion_sort(eligible, total, &spec);
    int shown = (int)(limit < total ? limit : total);
    snprintf(line, sizeof(line), "OK LEADERBOARD count=%d", total);
    result_ok(out, line);
    for (int index = 0; index < shown; index += 1) {
        snprintf(line, sizeof(line), "RANK rank=%d id=%s value=%" PRId64,
                 index + 1, eligible[index].id, sort_value(&eligible[index], metric));
        result_add(out, line);
    }
}
