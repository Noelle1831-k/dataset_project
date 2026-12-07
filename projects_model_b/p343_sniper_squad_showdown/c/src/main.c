#include "common.h"

typedef struct {
    Registry reg;
    Journal jrn;
} Context;

typedef StatusCode (*Handler)(Context *ctx, const Fields *fields);

static const char *const ENLIST_KEYS[] = {"id", "rifle", "skill", "stealth",
                                          "range"};
static const char *const LOADOUT_KEYS[] = {"id", "rifle", "skill", "stealth",
                                           "range"};
static const char *const FILTER_KEYS[] = {"status", "min_skill", "sort",
                                          "limit"};

static StatusCode handle_enlist(Context *ctx, const Fields *fields) {
    const char *oid = NULL;
    const char *rifle = NULL;
    const char *skill_text = NULL;
    const char *stealth_text = NULL;
    const char *range_text = NULL;
    int64_t skill = 0;
    int64_t stealth = 0;
    int64_t range = 0;
    Operative operative;
    StatusCode status = ST_OK;

    if (!lex_has(fields, "id") || !lex_has(fields, "rifle") ||
        !lex_has(fields, "skill") || !lex_has(fields, "stealth") ||
        !lex_has(fields, "range")) {
        return ST_BAD_ARG;
    }
    if (!lex_only(fields, ENLIST_KEYS, 5)) {
        return ST_BAD_ARG;
    }
    oid = lex_get(fields, "id");
    if (!lex_is_identifier(oid)) {
        return ST_BAD_ARG;
    }
    rifle = lex_get(fields, "rifle");
    if (!dom_rifle_valid(rifle)) {
        return ST_UNKNOWN_RIFLE;
    }
    skill_text = lex_get(fields, "skill");
    stealth_text = lex_get(fields, "stealth");
    range_text = lex_get(fields, "range");
    if (!lex_bounded(skill_text, 1, 100, &skill)) {
        return ST_BAD_ARG;
    }
    if (!lex_bounded(stealth_text, 0, 100, &stealth)) {
        return ST_BAD_ARG;
    }
    if (!lex_bounded(range_text, 100, 2000, &range)) {
        return ST_BAD_ARG;
    }
    if (!dom_build_operative(fields, oid, &operative)) {
        return ST_BAD_ARG;
    }
    status = ops_enlist(&ctx->reg, &operative);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&ctx->jrn, "ENLIST", operative.oid);
    printf("OK ENLIST %s\n", operative.oid);
    return ST_OK;
}

static StatusCode handle_loadout(Context *ctx, const Fields *fields) {
    const char *oid = NULL;
    const char *text = NULL;
    LoadoutPatch patch;
    Operative *operative = NULL;
    StatusCode status = ST_OK;

    if (!lex_has(fields, "id") || !lex_only(fields, LOADOUT_KEYS, 5)) {
        return ST_BAD_ARG;
    }
    oid = lex_get(fields, "id");
    if (!lex_is_identifier(oid)) {
        return ST_BAD_ARG;
    }
    memset(&patch, 0, sizeof(patch));
    text = lex_get(fields, "rifle");
    if (text != NULL) {
        if (!dom_rifle_valid(text)) {
            return ST_UNKNOWN_RIFLE;
        }
        patch.set_rifle = true;
        snprintf(patch.rifle, sizeof(patch.rifle), "%s", text);
    }
    text = lex_get(fields, "skill");
    if (text != NULL) {
        if (!lex_bounded(text, 1, 100, &patch.skill)) {
            return ST_BAD_ARG;
        }
        patch.set_skill = true;
    }
    text = lex_get(fields, "stealth");
    if (text != NULL) {
        if (!lex_bounded(text, 0, 100, &patch.stealth)) {
            return ST_BAD_ARG;
        }
        patch.set_stealth = true;
    }
    text = lex_get(fields, "range");
    if (text != NULL) {
        if (!lex_bounded(text, 100, 2000, &patch.range)) {
            return ST_BAD_ARG;
        }
        patch.set_range = true;
    }
    if (!patch.set_rifle && !patch.set_skill && !patch.set_stealth &&
        !patch.set_range) {
        return ST_BAD_ARG;
    }
    operative = reg_find(&ctx->reg, oid);
    status = ops_reload(operative, &patch);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&ctx->jrn, "LOADOUT", oid);
    printf("OK LOADOUT %s\n", oid);
    return ST_OK;
}

static StatusCode handle_engage(Context *ctx, const Fields *fields) {
    const char *oid = NULL;
    const char *distance_text = NULL;
    int64_t distance = 0;
    int64_t hit = 0;
    int64_t points = 0;
    int64_t total = 0;
    Operative *operative = NULL;
    char line[512];
    StatusCode status = ST_OK;

    if (!lex_has(fields, "id") || !lex_has(fields, "distance")) {
        return ST_BAD_ARG;
    }
    if (!lex_only(fields, (const char *const[]){ "id", "distance" }, 2)) {
        return ST_BAD_ARG;
    }
    oid = lex_get(fields, "id");
    if (!lex_is_identifier(oid)) {
        return ST_BAD_ARG;
    }
    distance_text = lex_get(fields, "distance");
    if (!lex_bounded(distance_text, 50, 2500, &distance)) {
        return ST_BAD_ARG;
    }
    operative = reg_find(&ctx->reg, oid);
    status = ops_engage(operative, distance, &hit, &points, &total);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&ctx->jrn, "ENGAGE", oid);
    met_render_engage(operative, hit, points, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode handle_standdown(Context *ctx, const Fields *fields) {
    const char *oid = NULL;
    int64_t shots = 0;
    int64_t hits = 0;
    Operative *operative = NULL;
    StatusCode status = ST_OK;

    if (!lex_has(fields, "id")) {
        return ST_BAD_ARG;
    }
    if (!lex_only(fields, (const char *const[]){ "id" }, 1)) {
        return ST_BAD_ARG;
    }
    oid = lex_get(fields, "id");
    if (!lex_is_identifier(oid)) {
        return ST_BAD_ARG;
    }
    operative = reg_find(&ctx->reg, oid);
    status = ops_standdown(operative, &shots, &hits);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&ctx->jrn, "STANDDOWN", oid);
    printf("OK STANDDOWN %s shots=%" PRId64 " hits=%" PRId64 "\n", oid, shots,
           hits);
    return ST_OK;
}

static StatusCode handle_query(Context *ctx, const Fields *fields) {
    const char *oid = NULL;
    Operative *operative = NULL;
    char line[512];

    if (!lex_has(fields, "id")) {
        return ST_BAD_ARG;
    }
    if (!lex_only(fields, (const char *const[]){ "id" }, 1)) {
        return ST_BAD_ARG;
    }
    oid = lex_get(fields, "id");
    if (!lex_is_identifier(oid)) {
        return ST_BAD_ARG;
    }
    operative = reg_find(&ctx->reg, oid);
    if (operative == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record(&ctx->jrn, "QUERY", oid);
    met_render_query(operative, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode handle_replay(Context *ctx, const Fields *fields) {
    const char *text = NULL;
    int64_t steps = 0;
    Entry entries[MAX_JOURNAL];
    char line[512];
    char arg[32];
    int got = 0;
    int index = 0;

    if (!lex_has(fields, "steps")) {
        return ST_BAD_ARG;
    }
    if (!lex_only(fields, (const char *const[]){ "steps" }, 1)) {
        return ST_BAD_ARG;
    }
    text = lex_get(fields, "steps");
    if (!lex_bounded(text, 1, 4096, &steps)) {
        return ST_BAD_ARG;
    }
    got = jrn_tail(&ctx->jrn, steps, entries, MAX_JOURNAL);
    if (got == 0) {
        return ST_EMPTY;
    }
    for (; index < got; ++index) {
        met_render_history(&entries[index], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("OK REPLAY %d\n", got);
    snprintf(arg, sizeof(arg), "%" PRId64, steps);
    jrn_record(&ctx->jrn, "REPLAY", arg);
    return ST_OK;
}

static StatusCode handle_filter(Context *ctx, const Fields *fields) {
    const char *text = NULL;
    char status[16];
    char sort_key[16];
    int64_t min_skill = 0;
    int64_t limit = 0;
    bool has_limit = false;
    Operative *picked[MAX_PICK];
    char line[512];
    int count = 0;
    int index = 0;

    if (!lex_has(fields, "status") || !lex_only(fields, FILTER_KEYS, 4)) {
        return ST_BAD_ARG;
    }
    text = lex_get(fields, "status");
    snprintf(status, sizeof(status), "%s", text);
    lex_upper(status);
    if (!srch_status_valid(status)) {
        return ST_BAD_ARG;
    }
    text = lex_get(fields, "min_skill");
    if (text != NULL && !lex_bounded(text, 0, 100, &min_skill)) {
        return ST_BAD_ARG;
    }
    snprintf(sort_key, sizeof(sort_key), "id");
    text = lex_get(fields, "sort");
    if (text != NULL) {
        snprintf(sort_key, sizeof(sort_key), "%s", text);
        lex_lower(sort_key);
        if (strcmp(sort_key, "skill") != 0 && strcmp(sort_key, "score") != 0 &&
            strcmp(sort_key, "id") != 0) {
            return ST_BAD_ARG;
        }
    }
    text = lex_get(fields, "limit");
    if (text != NULL) {
        if (!lex_bounded(text, 1, 500, &limit)) {
            return ST_BAD_ARG;
        }
        has_limit = true;
    }
    count = srch_select(&ctx->reg, status, min_skill, sort_key, has_limit,
                        limit, picked, MAX_PICK);
    for (; index < count; ++index) {
        met_render_row(picked[index], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("OK FILTER %d\n", count);
    jrn_record(&ctx->jrn, "FILTER", status);
    return ST_OK;
}

static StatusCode handle_stats(Context *ctx, const Fields *fields) {
    Summary summary;
    char line[512];

    if (fields->count != 0) {
        return ST_BAD_ARG;
    }
    met_summary(&ctx->reg, &summary);
    jrn_record(&ctx->jrn, "STATS", "-");
    met_render_stats(&summary, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

typedef struct {
    const char *verb;
    Handler fn;
} CommandRow;

static const CommandRow TABLE[] = {
    {"ENLIST", handle_enlist},
    {"LOADOUT", handle_loadout},
    {"ENGAGE", handle_engage},
    {"STANDDOWN", handle_standdown},
    {"REPLAY", handle_replay},
    {"QUERY", handle_query},
    {"FILTER", handle_filter},
    {"STATS", handle_stats},
};

static bool dispatch(Context *ctx, char tokens[][MAX_TOKEN], int count) {
    char verb[MAX_TOKEN];
    Fields fields;
    size_t index = 0;
    size_t total = sizeof(TABLE) / sizeof(TABLE[0]);
    StatusCode status = ST_OK;

    snprintf(verb, sizeof(verb), "%s", tokens[0]);
    lex_upper(verb);
    if (count == 1 && (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0)) {
        return false;
    }
    for (; index < total; ++index) {
        if (strcmp(TABLE[index].verb, verb) == 0) {
            break;
        }
    }
    if (index == total) {
        printf("ERR %s\n", dom_status_code(ST_UNKNOWN_CMD));
        return true;
    }
    if (!lex_decode(tokens + 1, count - 1, &fields)) {
        printf("ERR %s\n", dom_status_code(ST_BAD_ARG));
        return true;
    }
    status = TABLE[index].fn(ctx, &fields);
    if (status != ST_OK) {
        printf("ERR %s\n", dom_status_code(status));
    }
    return true;
}

int main(void) {
    Context ctx;
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];

    memset(&ctx, 0, sizeof(ctx));
    reg_init(&ctx.reg);
    jrn_init(&ctx.jrn);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR %s\n", dom_status_code(ST_BAD_ARG));
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (!dispatch(&ctx, tokens, count)) {
            break;
        }
    }
    return 0;
}
