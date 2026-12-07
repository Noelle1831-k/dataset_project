#include "common.h"

static DomEntry search_scratch[MAX_ENTRIES];
static RankRow rank_rows[MAX_ENTRIES];

static int compare_entries(const void *left, const void *right)
{
    const DomEntry *a = (const DomEntry *)left;
    const DomEntry *b = (const DomEntry *)right;
    if (a->severity != b->severity) {
        return a->severity > b->severity ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration > b->duration ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

static int compare_rank(const void *left, const void *right)
{
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->avg_bp != b->avg_bp) {
        return a->avg_bp > b->avg_bp ? -1 : 1;
    }
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    return strcmp(a->patient, b->patient);
}

StatusCode srch_parse_filter(const LexParsed *parsed, SearchCriteria *criteria)
{
    static const char *const OPT[] = {"patient", "symptom", "min_sev", "max_sev"};
    StatusCode code = lex_require(parsed, NULL, 0, OPT, 4);
    if (code != ST_OK) {
        return code;
    }
    memset(criteria, 0, sizeof(*criteria));
    criteria->min_sev = SEV_MIN;
    criteria->max_sev = SEV_MAX;
    if (lex_has(parsed, "patient")) {
        criteria->has_patient = true;
        code = lex_decode_name(lex_field(parsed, "patient"), criteria->patient);
        if (code != ST_OK) {
            return code;
        }
    }
    if (lex_has(parsed, "symptom")) {
        criteria->has_symptom = true;
        code = lex_decode_name(lex_field(parsed, "symptom"), criteria->symptom);
        if (code != ST_OK) {
            return code;
        }
    }
    if (lex_has(parsed, "min_sev")) {
        code = lex_decode_int(lex_field(parsed, "min_sev"), SEV_MIN, SEV_MAX, &criteria->min_sev);
        if (code != ST_OK) {
            return code;
        }
    }
    if (lex_has(parsed, "max_sev")) {
        code = lex_decode_int(lex_field(parsed, "max_sev"), SEV_MIN, SEV_MAX, &criteria->max_sev);
        if (code != ST_OK) {
            return code;
        }
    }
    if (criteria->min_sev > criteria->max_sev) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

bool srch_match(const DomEntry *entry, const SearchCriteria *criteria)
{
    if (criteria->has_patient && strcmp(entry->patient, criteria->patient) != 0) {
        return false;
    }
    if (criteria->has_symptom && strcmp(entry->symptom, criteria->symptom) != 0) {
        return false;
    }
    if (entry->severity < criteria->min_sev) {
        return false;
    }
    if (entry->severity > criteria->max_sev) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *reg, const SearchCriteria *criteria, DomEntry *out, int cap)
{
    int total = reg_all(reg, search_scratch, MAX_ENTRIES);
    int n = 0;
    for (int i = 0; i < total; i += 1) {
        if (srch_match(&search_scratch[i], criteria)) {
            search_scratch[n] = search_scratch[i];
            n += 1;
        }
    }
    qsort(search_scratch, (size_t)n, sizeof(DomEntry), compare_entries);
    if (n > cap) {
        n = cap;
    }
    for (int i = 0; i < n; i += 1) {
        out[i] = search_scratch[i];
    }
    return n;
}

void srch_render_filter(const DomEntry *rows, int n, LineBuf *out)
{
    char buffer[MAX_LINE_LEN];
    out_add(out, "FILTER %d", n);
    for (int i = 0; i < n; i += 1) {
        dom_render_entry(&rows[i], buffer, sizeof(buffer));
        out_add(out, "%s", buffer);
    }
}

StatusCode srch_parse_leaderboard(const LexParsed *parsed, RankOptions *options)
{
    static const char *const OPT[] = {"symptom", "k"};
    StatusCode code = lex_require(parsed, NULL, 0, OPT, 2);
    if (code != ST_OK) {
        return code;
    }
    memset(options, 0, sizeof(*options));
    options->rank = DEFAULT_RANK;
    if (lex_has(parsed, "symptom")) {
        options->has_symptom = true;
        code = lex_decode_name(lex_field(parsed, "symptom"), options->symptom);
        if (code != ST_OK) {
            return code;
        }
    }
    if (lex_has(parsed, "k")) {
        code = lex_decode_int(lex_field(parsed, "k"), 1, MAX_RANK, &options->rank);
        if (code != ST_OK) {
            return code;
        }
    }
    return ST_OK;
}

int srch_leaderboard(const Registry *reg, const RankOptions *options, RankRow *out, int cap)
{
    int total = reg_all(reg, search_scratch, MAX_ENTRIES);
    int used = 0;
    for (int i = 0; i < total; i += 1) {
        const DomEntry *entry = &search_scratch[i];
        if (options->has_symptom && strcmp(entry->symptom, options->symptom) != 0) {
            continue;
        }
        int slot = -1;
        for (int j = 0; j < used; j += 1) {
            if (strcmp(rank_rows[j].patient, entry->patient) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = used;
            used += 1;
            strcpy(rank_rows[slot].patient, entry->patient);
            rank_rows[slot].avg_bp = 0;
            rank_rows[slot].count = 0;
        }
        rank_rows[slot].avg_bp += entry->severity;
        rank_rows[slot].count += 1;
    }
    for (int i = 0; i < used; i += 1) {
        rank_rows[i].avg_bp = rank_rows[i].avg_bp * 1000 / rank_rows[i].count;
    }
    qsort(rank_rows, (size_t)used, sizeof(RankRow), compare_rank);
    int n = used;
    if (n > cap) {
        n = cap;
    }
    if (n > options->rank) {
        n = (int)options->rank;
    }
    for (int i = 0; i < n; i += 1) {
        out[i] = rank_rows[i];
    }
    return n;
}

void srch_render_leaderboard(const RankRow *rows, int n, LineBuf *out)
{
    out_add(out, "LEADERBOARD %d", n);
    for (int i = 0; i < n; i += 1) {
        out_add(out, "RANK %d %s %" PRId64 " %" PRId64,
                i + 1, rows[i].patient, rows[i].avg_bp, rows[i].count);
    }
}
