#include "common.h"

static const char *main_status_name(StatusCode status)
{
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE_ID";
        case ST_OVERFLOW: return "STAT_OVERFLOW";
        case ST_RANGE: return "ROLLBACK_RANGE";
        case ST_BAD_RANGE: return "BAD_RANGE";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_EMPTY: return "EMPTY";
        case ST_OK: break;
    }
    return "BAD_ARG";
}

static void main_report(StatusCode status)
{
    if (status != ST_OK) {
        printf("ERR %s\n", main_status_name(status));
    }
}

static void main_filter(Registry *reg, const ParsedLine *parsed)
{
    FilterResult result;
    Summary summary;
    char buffer[256];
    int index;
    StatusCode status = search_filter(reg, parsed, &result);
    if (status != ST_OK) {
        main_report(status);
        return;
    }
    printf("OK FILTER matched=%d shown=%d\n",
           result.matched_count, result.shown_count);
    for (index = 0; index < result.shown_count; ++index) {
        met_format_player(result.shown[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    summary = met_summarize(result.matched, result.matched_count);
    met_format_summary(&summary, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void main_leaderboard(Registry *reg, const ParsedLine *parsed)
{
    LeaderResult result;
    Summary summary;
    char buffer[256];
    int index;
    StatusCode status = search_leaderboard(reg, parsed, &result);
    if (status != ST_OK) {
        main_report(status);
        return;
    }
    printf("OK LEADERBOARD metric=%s count=%d\n",
           result.metric, result.shown_count);
    for (index = 0; index < result.shown_count; ++index) {
        met_format_rank(index + 1, result.shown[index], result.metric,
                        buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    summary = met_summarize(result.pool, result.pool_count);
    met_format_summary(&summary, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void main_dispatch(Registry *reg, Journal *journal,
                          const ParsedLine *parsed)
{
    StatusCode status;
    if (strcmp(parsed->command, "REGISTER") == 0) {
        status = ops_register(reg, journal, parsed);
        main_report(status);
    } else if (strcmp(parsed->command, "UPDATE") == 0) {
        status = ops_update(reg, journal, parsed);
        main_report(status);
    } else if (strcmp(parsed->command, "RECORD") == 0) {
        status = ops_record(reg, journal, parsed);
        main_report(status);
    } else if (strcmp(parsed->command, "REMOVE") == 0) {
        status = ops_remove(reg, journal, parsed);
        main_report(status);
    } else if (strcmp(parsed->command, "ROLLBACK") == 0) {
        status = ops_rollback(reg, journal, parsed);
        main_report(status);
    } else if (strcmp(parsed->command, "FILTER") == 0) {
        main_filter(reg, parsed);
    } else if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        main_leaderboard(reg, parsed);
    } else {
        main_report(ST_UNKNOWN_CMD);
    }
}

int main(void)
{
    Registry reg;
    Journal *journal;
    char line[1024];

    reg_init(&reg);
    journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) {
        return 1;
    }
    jrn_init(journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            main_report(status);
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        main_dispatch(&reg, journal, &parsed);
    }
    free(journal);
    return 0;
}
