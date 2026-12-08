#include "common.h"

const char *st_code(StatusCode code) {
    switch (code) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_SYNTAX: return "SYNTAX";
    case ST_EXISTS: return "EXISTS";
    case ST_CAPACITY: return "CAPACITY";
    case ST_FUNDS: return "FUNDS";
    case ST_RANGE: return "RANGE";
    case ST_SKU: return "SKU";
    case ST_ID: return "ID";
    case ST_REGION: return "REGION";
    case ST_PRICE: return "PRICE";
    default: return "STATE";
    }
}

static bool is_mutation(const char *cmd) {
    return strcmp(cmd, "OPEN") == 0 || strcmp(cmd, "BUY") == 0 ||
           strcmp(cmd, "PRICE") == 0 || strcmp(cmd, "CAMPAIGN") == 0 ||
           strcmp(cmd, "STEP") == 0;
}

static bool handle_report(Registry *reg, const Parsed *parsed, Lines *out) {
    char mode[32];
    out->count = 0;
    if (parsed->argc == 0) {
        lines_add(out, "ERR ARG");
        return true;
    }
    snprintf(mode, sizeof(mode), "%s", parsed->args[0]);
    lex_upper(mode);
    if (strcmp(mode, "ALL") == 0 && parsed->argc == 1) {
        srch_all_report(reg, out);
        return true;
    }
    if (strcmp(mode, "STATS") == 0 && parsed->argc == 1) {
        char text[LINE_CAP];
        met_stats_line(reg, text, sizeof(text));
        lines_add(out, text);
        return true;
    }
    if (strcmp(mode, "STORE") == 0 && parsed->argc == 2) {
        Store *store = reg_find(reg, parsed->args[1]);
        char text[LINE_CAP];
        Lines inventory;
        if (store == NULL) {
            lines_add(out, "ERR NOT_FOUND");
            return true;
        }
        met_store_line(store, text, sizeof(text));
        lines_add(out, text);
        srch_inventory_lines(store, &inventory);
        for (int i = 0; i < inventory.count; ++i) {
            lines_add(out, inventory.items[i].text);
        }
        return true;
    }
    if (strcmp(mode, "REGION") == 0 && parsed->argc == 2) {
        srch_region_report(reg, parsed->args[1], out);
        return true;
    }
    if (strcmp(mode, "RANK") == 0 && (parsed->argc == 1 || parsed->argc == 2)) {
        int64_t limit = 3;
        if (parsed->argc == 2 &&
            !lex_parse_i64(parsed->args[1], 1, 20, &limit)) {
            lines_add(out, "ERR ARG");
            return true;
        }
        srch_rank_report(reg, (int)limit, out);
        return true;
    }
    lines_add(out, "ERR ARG");
    return true;
}

static bool handle_undo(Registry *reg, Journal *journal,
                        const Parsed *parsed, Lines *out) {
    int64_t count = 1;
    char text[LINE_CAP];
    out->count = 0;
    if (parsed->argc > 1) {
        lines_add(out, "ERR ARG");
        return true;
    }
    if (parsed->argc == 1 && !lex_parse_i64(parsed->args[0], 1, 100, &count)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    if (journal->count == 0) {
        lines_add(out, "ERR EMPTY");
        return true;
    }
    if (count > journal->count) {
        lines_add(out, "ERR RANGE");
        return true;
    }
    StatusCode rollback = jrn_rollback(journal, (int)count);
    if (rollback != ST_OK ||
        !ops_rebuild(reg, journal->entries, journal->count)) {
        lines_add(out, "ERR STATE");
        return true;
    }
    snprintf(text, sizeof(text), "OK UNDO REMOVED=%" PRId64 " HISTORY=%d",
             count, journal->count);
    lines_add(out, text);
    return true;
}

static bool route(Registry *reg, Journal *journal, const char *line,
                  Lines *out, bool *stop) {
    Parsed parsed;
    StatusCode code = lex_parse_line(line, &parsed);
    out->count = 0;
    *stop = false;
    if (code != ST_OK) {
        char text[LINE_CAP];
        snprintf(text, sizeof(text), "ERR %s", st_code(code));
        lines_add(out, text);
        return true;
    }
    if (strcmp(parsed.cmd, "EXIT") == 0 || strcmp(parsed.cmd, "QUIT") == 0) {
        if (parsed.argc != 0) {
            lines_add(out, "ERR ARG");
            return true;
        }
        *stop = true;
        return true;
    }
    if (is_mutation(parsed.cmd)) {
        Result result = ops_apply(reg, &parsed, journal, true);
        if (result.ok) lines_add(out, result.line);
        else {
            char text[LINE_CAP];
            snprintf(text, sizeof(text), "ERR %s", st_code(result.code));
            lines_add(out, text);
        }
        return true;
    }
    if (strcmp(parsed.cmd, "UNDO") == 0) return handle_undo(reg, journal, &parsed, out);
    if (strcmp(parsed.cmd, "REPORT") == 0) return handle_report(reg, &parsed, out);
    lines_add(out, "ERR STATE");
    return true;
}

int main(void) {
    Registry reg;
    Journal journal;
    char line[512];
    memset(&reg, 0, sizeof(reg));
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && isspace((unsigned char)line[length - 1])) {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (length == 0) continue;
        Lines out;
        bool stop = false;
        route(&reg, &journal, line, &out, &stop);
        for (int i = 0; i < out.count; ++i) printf("%s\n", out.items[i].text);
        if (stop) break;
    }
    return 0;
}
