#include "common.h"

static Registry g_registry;
static Journal g_journal;
static DomEntry g_entries[MAX_ENTRIES];
static RankRow g_rows[MAX_ENTRIES];

static void emit(const LineBuf *out)
{
    for (int i = 0; i < out->count; i += 1) {
        printf("%s\n", out->lines[i]);
    }
}

static StatusCode handle_filter(const LexParsed *parsed, LineBuf *out)
{
    SearchCriteria criteria;
    StatusCode code = srch_parse_filter(parsed, &criteria);
    if (code != ST_OK) {
        return code;
    }
    int n = srch_filter(&g_registry, &criteria, g_entries, MAX_ENTRIES);
    srch_render_filter(g_entries, n, out);
    return ST_OK;
}

static StatusCode handle_report(const LexParsed *parsed, LineBuf *out)
{
    char key[MAX_KEY_LEN];
    char value[MAX_NAME_LEN + 1];
    StatusCode code = met_parse_report(parsed, key, sizeof(key), value, sizeof(value));
    if (code != ST_OK) {
        return code;
    }
    int total = reg_all(&g_registry, g_entries, MAX_ENTRIES);
    int keep = 0;
    for (int i = 0; i < total; i += 1) {
        const char *field = strcmp(key, "patient") == 0
            ? g_entries[i].patient : g_entries[i].symptom;
        if (strcmp(field, value) == 0) {
            g_entries[keep] = g_entries[i];
            keep += 1;
        }
    }
    ReportStats stats;
    met_rollup(g_entries, keep, &stats);
    if (!stats.valid) {
        out_add(out, "ERR EMPTY");
        return ST_OK;
    }
    met_render_report(key, value, &stats, out);
    return ST_OK;
}

static StatusCode handle_leaderboard(const LexParsed *parsed, LineBuf *out)
{
    RankOptions options;
    StatusCode code = srch_parse_leaderboard(parsed, &options);
    if (code != ST_OK) {
        return code;
    }
    int n = srch_leaderboard(&g_registry, &options, g_rows, MAX_ENTRIES);
    srch_render_leaderboard(g_rows, n, out);
    return ST_OK;
}

static StatusCode dispatch(const LexParsed *parsed, LineBuf *out)
{
    if (strcmp(parsed->command, "LOG") == 0) {
        return ops_log(&g_registry, &g_journal, parsed, out);
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        return ops_update(&g_registry, &g_journal, parsed, out);
    }
    if (strcmp(parsed->command, "REMOVE") == 0) {
        return ops_remove(&g_registry, &g_journal, parsed, out);
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        return ops_rollback(&g_registry, &g_journal, parsed, out);
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        return handle_filter(parsed, out);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        return handle_report(parsed, out);
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        return handle_leaderboard(parsed, out);
    }
    return ST_SYNTAX;
}

int main(void)
{
    reg_init(&g_registry);
    jrn_init(&g_journal);

    char raw[512];
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        size_t len = strlen(raw);
        while (len > 0 && isspace((unsigned char)raw[len - 1])) {
            raw[len - 1] = '\0';
            len -= 1;
        }
        if (len == 0) {
            continue;
        }
        LexParsed parsed;
        StatusCode code = lex_parse_line(raw, &parsed);
        if (code != ST_OK) {
            printf("ERR %s\n", dom_status_name(code));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.nfields > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("BYE\n");
            return 0;
        }
        LineBuf out;
        out_init(&out);
        code = dispatch(&parsed, &out);
        if (code != ST_OK) {
            printf("ERR %s\n", dom_status_name(code));
            continue;
        }
        emit(&out);
    }
    return 0;
}
