#include "common.h"

static const char *ADD_KEYS[] = {"id", "title", "category",
                                 "pages", "rating", "minutes"};
static const char *UPDATE_KEYS[] = {"id", "title", "category",
                                    "pages", "rating", "minutes"};
static const char *ID_KEYS[] = {"id"};
static const char *FILTER_KEYS[] = {"category", "term", "min_rating",
                                    "max_rating", "min_minutes",
                                    "max_minutes"};
static const char *RANK_KEYS[] = {"k", "category"};
static const char *REPORT_KEYS[] = {"category"};

struct Span {
    const char *key;
    int64_t low;
    int64_t high;
};

static const struct Span SPANS[] = {
    {"min_rating", QS_RATING_MIN, QS_RATING_MAX},
    {"max_rating", QS_RATING_MIN, QS_RATING_MAX},
    {"min_minutes", QS_MINUTES_MIN, QS_MINUTES_MAX},
    {"max_minutes", QS_MINUTES_MIN, QS_MINUTES_MAX},
};

static void print_error(StatusCode status)
{
    printf("ERR %s\n", dom_status_text(status));
}

static bool read_optional(const PairList *pairs, const char *key,
                          int64_t low, int64_t high,
                          bool *present, int64_t *value)
{
    const char *text = lex_get(pairs, key);
    *present = false;
    if (text == NULL) {
        return true;
    }
    int64_t parsed = 0;
    if (!lex_parse_uint(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *present = true;
    *value = parsed;
    return true;
}

static void handle_add(OperationEngine *engine, const PairList *pairs)
{
    if (lex_unknown_keys(pairs, ADD_KEYS, 6)) {
        print_error(ST_BAD_ARG);
        return;
    }
    for (int i = 0; i < 6; i++) {
        if (lex_get(pairs, ADD_KEYS[i]) == NULL) {
            print_error(ST_BAD_ARG);
            return;
        }
    }
    const char *sid = lex_get(pairs, "id");
    const char *title = lex_get(pairs, "title");
    const char *category = lex_get(pairs, "category");
    if (!dom_valid_id(sid) ||
        !dom_valid_word(title, QS_TITLE_MAX, true) ||
        !dom_valid_word(category, QS_CATEGORY_MAX, false)) {
        print_error(ST_BAD_ARG);
        return;
    }
    int64_t pages = 0;
    int64_t rating = 0;
    int64_t minutes = 0;
    if (!lex_decode_uint(pairs, "pages", QS_PAGES_MIN, QS_PAGES_MAX, &pages) ||
        !lex_decode_uint(pairs, "rating", QS_RATING_MIN, QS_RATING_MAX, &rating) ||
        !lex_decode_uint(pairs, "minutes", QS_MINUTES_MIN, QS_MINUTES_MAX, &minutes)) {
        print_error(ST_BAD_ARG);
        return;
    }
    Summary summary;
    memset(&summary, 0, sizeof(summary));
    snprintf(summary.sid, sizeof(summary.sid), "%s", sid);
    snprintf(summary.title, sizeof(summary.title), "%s", title);
    snprintf(summary.category, sizeof(summary.category), "%s", category);
    summary.pages = pages;
    summary.rating = rating;
    summary.minutes = minutes;
    StatusCode code = ops_add(engine, &summary);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    printf("OK added id=%s\n", summary.sid);
}

static void handle_update(OperationEngine *engine, const PairList *pairs)
{
    if (lex_unknown_keys(pairs, UPDATE_KEYS, 6) ||
        lex_get(pairs, "id") == NULL) {
        print_error(ST_BAD_ARG);
        return;
    }
    const char *sid = lex_get(pairs, "id");
    if (!dom_valid_id(sid)) {
        print_error(ST_BAD_ARG);
        return;
    }
    UpdateSpec spec;
    memset(&spec, 0, sizeof(spec));
    const char *title = lex_get(pairs, "title");
    if (title != NULL) {
        if (!dom_valid_word(title, QS_TITLE_MAX, true)) {
            print_error(ST_BAD_ARG);
            return;
        }
        spec.has_title = true;
        snprintf(spec.title, sizeof(spec.title), "%s", title);
    }
    const char *category = lex_get(pairs, "category");
    if (category != NULL) {
        if (!dom_valid_word(category, QS_CATEGORY_MAX, false)) {
            print_error(ST_BAD_ARG);
            return;
        }
        spec.has_category = true;
        snprintf(spec.category, sizeof(spec.category), "%s", category);
    }
    int64_t parsed = 0;
    if (lex_get(pairs, "pages") != NULL) {
        if (!lex_decode_uint(pairs, "pages", QS_PAGES_MIN, QS_PAGES_MAX, &parsed)) {
            print_error(ST_BAD_ARG);
            return;
        }
        spec.has_pages = true;
        spec.pages = parsed;
    }
    if (lex_get(pairs, "rating") != NULL) {
        if (!lex_decode_uint(pairs, "rating", QS_RATING_MIN, QS_RATING_MAX, &parsed)) {
            print_error(ST_BAD_ARG);
            return;
        }
        spec.has_rating = true;
        spec.rating = parsed;
    }
    if (lex_get(pairs, "minutes") != NULL) {
        if (!lex_decode_uint(pairs, "minutes", QS_MINUTES_MIN, QS_MINUTES_MAX, &parsed)) {
            print_error(ST_BAD_ARG);
            return;
        }
        spec.has_minutes = true;
        spec.minutes = parsed;
    }
    if (!spec.has_title && !spec.has_category && !spec.has_pages &&
        !spec.has_rating && !spec.has_minutes) {
        print_error(ST_BAD_ARG);
        return;
    }
    StatusCode code = ops_update(engine, sid, &spec);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    printf("OK updated id=%s\n", sid);
}

static void handle_remove(OperationEngine *engine, const PairList *pairs)
{
    if (lex_unknown_keys(pairs, ID_KEYS, 1) || lex_get(pairs, "id") == NULL) {
        print_error(ST_BAD_ARG);
        return;
    }
    const char *sid = lex_get(pairs, "id");
    if (!dom_valid_id(sid)) {
        print_error(ST_BAD_ARG);
        return;
    }
    StatusCode code = ops_remove(engine, sid);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    printf("OK removed id=%s\n", sid);
}

static void handle_rollback(OperationEngine *engine, const PairList *pairs)
{
    if (pairs->count > 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    RollbackResult result = ops_rollback(engine);
    if (result.status != ST_OK) {
        print_error(result.status);
        return;
    }
    printf("OK rollback id=%s op=%s\n", result.sid, result.op);
}

static void handle_filter(OperationEngine *engine, const PairList *pairs)
{
    static Summary all[QS_REG_CAP];
    static Summary matched[QS_REG_CAP];
    Criteria criteria;
    memset(&criteria, 0, sizeof(criteria));
    if (lex_unknown_keys(pairs, FILTER_KEYS, 6)) {
        print_error(ST_BAD_ARG);
        return;
    }
    const char *category = lex_get(pairs, "category");
    if (category != NULL) {
        if (!dom_valid_word(category, QS_CATEGORY_MAX, false)) {
            print_error(ST_BAD_ARG);
            return;
        }
        criteria.has_category = true;
        snprintf(criteria.category, sizeof(criteria.category), "%s", category);
    }
    const char *term = lex_get(pairs, "term");
    if (term != NULL) {
        if (!dom_valid_word(term, 24, false)) {
            print_error(ST_BAD_ARG);
            return;
        }
        criteria.has_term = true;
        snprintf(criteria.term, sizeof(criteria.term), "%s", term);
    }
    for (int i = 0; i < 4; i++) {
        bool present = false;
        int64_t value = 0;
        if (!read_optional(pairs, SPANS[i].key, SPANS[i].low, SPANS[i].high,
                           &present, &value)) {
            print_error(ST_BAD_ARG);
            return;
        }
        if (!present) {
            continue;
        }
        if (strcmp(SPANS[i].key, "min_rating") == 0) {
            criteria.has_min_rating = true;
            criteria.min_rating = value;
        } else if (strcmp(SPANS[i].key, "max_rating") == 0) {
            criteria.has_max_rating = true;
            criteria.max_rating = value;
        } else if (strcmp(SPANS[i].key, "min_minutes") == 0) {
            criteria.has_min_minutes = true;
            criteria.min_minutes = value;
        } else {
            criteria.has_max_minutes = true;
            criteria.max_minutes = value;
        }
    }
    if (criteria.has_min_rating && criteria.has_max_rating &&
        criteria.min_rating > criteria.max_rating) {
        print_error(ST_BAD_ARG);
        return;
    }
    if (criteria.has_min_minutes && criteria.has_max_minutes &&
        criteria.min_minutes > criteria.max_minutes) {
        print_error(ST_BAD_ARG);
        return;
    }
    int total = reg_records(&engine->registry, all, QS_REG_CAP);
    int kept = srch_filter(all, total, &criteria, matched, QS_REG_CAP);
    char line[256];
    for (int i = 0; i < kept; i++) {
        met_row_text(&matched[i], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("COUNT %d\n", kept);
}

static void handle_leaderboard(OperationEngine *engine, const PairList *pairs)
{
    static Summary all[QS_REG_CAP];
    static Summary scoped[QS_REG_CAP];
    static Summary top[QS_REG_CAP];
    if (lex_unknown_keys(pairs, RANK_KEYS, 2) ||
        lex_get(pairs, "k") == NULL) {
        print_error(ST_BAD_ARG);
        return;
    }
    int64_t limit = 0;
    if (!lex_decode_uint(pairs, "k", 1, 100, &limit)) {
        print_error(ST_BAD_ARG);
        return;
    }
    int total = reg_records(&engine->registry, all, QS_REG_CAP);
    int ranked = 0;
    const char *category = lex_get(pairs, "category");
    if (category != NULL) {
        if (!dom_valid_word(category, QS_CATEGORY_MAX, false)) {
            print_error(ST_BAD_ARG);
            return;
        }
        Criteria criteria;
        memset(&criteria, 0, sizeof(criteria));
        criteria.has_category = true;
        snprintf(criteria.category, sizeof(criteria.category), "%s", category);
        ranked = srch_filter(all, total, &criteria, scoped, QS_REG_CAP);
        total = srch_leaderboard(scoped, ranked, (int)limit, top, QS_REG_CAP);
    } else {
        total = srch_leaderboard(all, total, (int)limit, top, QS_REG_CAP);
    }
    char line[128];
    for (int i = 0; i < total; i++) {
        met_rank_text(i + 1, &top[i], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("COUNT %d\n", total);
}

static void handle_report(OperationEngine *engine, const PairList *pairs)
{
    static Summary all[QS_REG_CAP];
    static Summary scoped[QS_REG_CAP];
    if (lex_unknown_keys(pairs, REPORT_KEYS, 1)) {
        print_error(ST_BAD_ARG);
        return;
    }
    int total = reg_records(&engine->registry, all, QS_REG_CAP);
    const char *category = lex_get(pairs, "category");
    if (category != NULL) {
        if (!dom_valid_word(category, QS_CATEGORY_MAX, false)) {
            print_error(ST_BAD_ARG);
            return;
        }
        Criteria criteria;
        memset(&criteria, 0, sizeof(criteria));
        criteria.has_category = true;
        snprintf(criteria.category, sizeof(criteria.category), "%s", category);
        total = srch_filter(all, total, &criteria, scoped, QS_REG_CAP);
        ReportStats stats = met_compute(scoped, total);
        char line[256];
        met_report_text(&stats, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    ReportStats stats = met_compute(all, total);
    char line[256];
    met_report_text(&stats, line, sizeof(line));
    printf("%s\n", line);
}

static bool dispatch(OperationEngine *engine, const char *line)
{
    char words[QS_MAX_WORDS][QS_WORD_MAX];
    int count = lex_split_words(line, words, QS_MAX_WORDS);
    if (count < 0) {
        print_error(ST_SYNTAX);
        return false;
    }
    if (count == 0) {
        return false;
    }
    char command[16];
    lex_upper(words[0], command, sizeof(command));
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return true;
    }
    PairList pairs;
    if (!lex_parse_pairs(&words[1], count - 1, &pairs)) {
        print_error(ST_SYNTAX);
        return false;
    }
    if (strcmp(command, "ADD") == 0) {
        handle_add(engine, &pairs);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(engine, &pairs);
    } else if (strcmp(command, "REMOVE") == 0) {
        handle_remove(engine, &pairs);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        handle_rollback(engine, &pairs);
    } else if (strcmp(command, "FILTER") == 0) {
        handle_filter(engine, &pairs);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(engine, &pairs);
    } else if (strcmp(command, "REPORT") == 0) {
        handle_report(engine, &pairs);
    } else {
        print_error(ST_BAD_CMD);
    }
    return false;
}

int main(void)
{
    static OperationEngine engine;
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (dispatch(&engine, line)) {
            break;
        }
    }
    return 0;
}
