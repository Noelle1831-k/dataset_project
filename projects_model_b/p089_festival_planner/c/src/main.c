#include "common.h"

static bool blank_line(const char *text)
{
    size_t i;
    for (i = 0; text[i] != '\0'; ++i) {
        if (!isspace((unsigned char) text[i])) {
            return false;
        }
    }
    return true;
}

static void lower_copy(char *out, const char *raw, size_t size)
{
    size_t i;
    for (i = 0; raw[i] != '\0' && i + 1 < size; ++i) {
        out[i] = (char) tolower((unsigned char) raw[i]);
    }
    out[i] = '\0';
}

static StatusCode print_report(const Registry *reg, const Journal *journal, const ParsedLine *line)
{
    const char *raw_mode = lex_get(line, "mode");
    char mode[16];
    const char *allowed_mode[] = {"mode"};
    const char *allowed_lineup[] = {"mode", "genre", "sort", "limit"};
    const char *allowed_leader[] = {"mode", "limit"};
    StatusCode status;
    if (raw_mode == NULL) {
        strcpy(mode, "summary");
    } else {
        lower_copy(mode, raw_mode, sizeof(mode));
    }
    if (strcmp(mode, "summary") == 0) {
        status = lex_reject(line, allowed_mode, 1);
        if (status != ST_OK) return status;
        met_print_summary(reg);
        return ST_OK;
    }
    if (strcmp(mode, "lineup") == 0) {
        status = lex_reject(line, allowed_lineup, 4);
        if (status != ST_OK) return status;
        return srch_print_lineup(reg, line);
    }
    if (strcmp(mode, "leaderboard") == 0) {
        status = lex_reject(line, allowed_leader, 2);
        if (status != ST_OK) return status;
        return srch_print_leaderboard(reg, line);
    }
    if (strcmp(mode, "journal") == 0) {
        int64_t limit = 10;
        status = lex_reject(line, allowed_leader, 2);
        if (status != ST_OK) return status;
        if (lex_get(line, "limit") != NULL
            && lex_int(line, "limit", 1, 50, &limit) != ST_OK) {
            return ST_BAD_ARG;
        }
        jrn_print_entries(journal, limit);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

static StatusCode dispatch(Registry *reg, Journal *journal, const ParsedLine *line)
{
    if (strcmp(line->command, "INIT") == 0) return ops_init(reg, journal, line);
    if (strcmp(line->command, "BOOK") == 0) return ops_book(reg, journal, line);
    if (strcmp(line->command, "UPDATE") == 0) return ops_update(reg, journal, line);
    if (strcmp(line->command, "REMOVE") == 0) return ops_remove(reg, journal, line);
    if (strcmp(line->command, "RUN") == 0) return ops_run(reg, journal, line);
    if (strcmp(line->command, "ROLLBACK") == 0) return ops_rollback(reg, journal, line);
    if (strcmp(line->command, "REPORT") == 0) {
        if (!reg->initialized) return ST_STATE;
        return print_report(reg, journal, line);
    }
    return ST_COMMAND;
}

int main(void)
{
    char buffer[MAX_LINE];
    Registry reg;
    Journal journal;
    StatusCode status = jrn_init(&journal);
    if (status != ST_OK) {
        printf("ERR INTERNAL\n");
        return 0;
    }
    memset(&reg, 0, sizeof(reg));
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        ParsedLine line;
        if (blank_line(buffer)) {
            continue;
        }
        status = lex_parse(buffer, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        status = dispatch(&reg, &journal, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
