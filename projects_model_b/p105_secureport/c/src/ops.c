#include "common.h"

void ops_init(OperationEngine *engine, Registry *reg, Journal *journal) {
    engine->reg = reg;
    engine->journal = journal;
}

void ops_format_entry(const DomEntry *entry, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "ENTRY id=%s port=%lld proto=%s peer=%s tier=%s risk=%lld status=%s",
             entry->ident, (long long)entry->port, entry->proto, entry->peer,
             entry->tier, (long long)entry->risk, entry->active ? "active" : "removed");
}

static void ops_error(const char *code) {
    printf("ERR %s\n", code);
}

static void ops_register(OperationEngine *engine, const LexLine *args) {
    if (args->count != 6) {
        ops_error("SYNTAX");
        return;
    }
    bool port_ok = false;
    bool risk_ok = false;
    int64_t port = lex_parse_int(args->tok[1], 0, 65535, &port_ok);
    int64_t risk = lex_parse_int(args->tok[5], 0, 1000, &risk_ok);
    DomEntry entry;
    if (!port_ok || !risk_ok || !dom_make_entry(args->tok[0], port, args->tok[2],
            args->tok[3], args->tok[4], risk, &entry)) {
        ops_error("BAD_ARG");
        return;
    }
    if (reg_contains(engine->reg, entry.ident)) {
        ops_error("DUPLICATE");
        return;
    }
    if (!jrn_record(engine->journal, "REGISTER", engine->reg) || !reg_add(engine->reg, &entry)) {
        ops_error("SYNTAX");
        return;
    }
    printf("OK REGISTER id=%s\n", entry.ident);
}

static void ops_update(OperationEngine *engine, const LexLine *args) {
    if (args->count != 3) {
        ops_error("SYNTAX");
        return;
    }
    DomEntry *entry = reg_get(engine->reg, args->tok[0]);
    if (entry == NULL || !entry->active) {
        ops_error("NOT_FOUND");
        return;
    }
    char field[DOM_ENUM_CAP];
    snprintf(field, sizeof(field), "%s", args->tok[1]);
    lex_upper(field);
    DomEntry candidate = *entry;
    if (!dom_update_entry(&candidate, field, args->tok[2])) {
        ops_error("BAD_ARG");
        return;
    }
    if (!jrn_record(engine->journal, "UPDATE", engine->reg)) {
        ops_error("SYNTAX");
        return;
    }
    *entry = candidate;
    char value[DOM_PEER_CAP];
    if (strcmp(field, "PEER") == 0) snprintf(value, sizeof(value), "%s", entry->peer);
    else if (strcmp(field, "PROTO") == 0) snprintf(value, sizeof(value), "%s", entry->proto);
    else if (strcmp(field, "TIER") == 0) snprintf(value, sizeof(value), "%s", entry->tier);
    else {
        int64_t number = strcmp(field, "PORT") == 0 ? entry->port : entry->risk;
        snprintf(value, sizeof(value), "%lld", (long long)number);
    }
    printf("OK UPDATE id=%s %s=%s\n", entry->ident, field, value);
}

static void ops_remove(OperationEngine *engine, const LexLine *args) {
    if (args->count != 1) {
        ops_error("SYNTAX");
        return;
    }
    DomEntry *entry = reg_get(engine->reg, args->tok[0]);
    if (entry == NULL || !entry->active) {
        ops_error("NOT_FOUND");
        return;
    }
    if (!jrn_record(engine->journal, "REMOVE", engine->reg) || !reg_remove(engine->reg, args->tok[0])) {
        ops_error("SYNTAX");
        return;
    }
    printf("OK REMOVE id=%s\n", args->tok[0]);
}

static void ops_rollback(OperationEngine *engine, const LexLine *args) {
    int64_t steps = 0;
    int64_t applied = 0;
    if (!lex_parse_rollback(args, &steps)) {
        ops_error("BAD_ARG");
        return;
    }
    if (!jrn_rollback(engine->journal, engine->reg, steps, &applied)) {
        ops_error("EMPTY");
        return;
    }
    printf("OK ROLLBACK applied=%lld\n", (long long)applied);
}

static void ops_filter(OperationEngine *engine, const LexLine *args) {
    if (args->count != 3) {
        ops_error("SYNTAX");
        return;
    }
    size_t count = 0;
    size_t matched = 0;
    DomEntry *rows = reg_all(engine->reg, &count);
    if (!srch_filter(rows, count, args->tok[0], args->tok[1], args->tok[2], &matched)) {
        free(rows);
        ops_error("BAD_ARG");
        return;
    }
    char buffer[256];
    for (size_t index = 0; index < matched; index++) {
        ops_format_entry(&rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    printf("FILTER count=%zu\n", matched);
    free(rows);
}

static void ops_leaderboard(OperationEngine *engine, const LexLine *args) {
    int64_t limit = 0;
    bool has_value = false;
    if (!lex_parse_limit(args, &limit, &has_value)) {
        ops_error("BAD_ARG");
        return;
    }
    size_t count = 0;
    DomEntry *rows = reg_active(engine->reg, &count);
    size_t shown = srch_leaderboard(rows, count, has_value ? limit : 5);
    for (size_t index = 0; index < shown; index++) {
        printf("RANK rank=%zu id=%s risk=%lld\n", index + 1, rows[index].ident,
               (long long)rows[index].risk);
    }
    printf("LEADERBOARD count=%zu\n", shown);
    free(rows);
}

static void ops_report(OperationEngine *engine, const LexLine *args) {
    if (args->count != 0) {
        ops_error("SYNTAX");
        return;
    }
    size_t count = 0;
    DomEntry *rows = reg_active(engine->reg, &count);
    met_print_report(rows, count);
    free(rows);
}

void ops_handle(OperationEngine *engine, const char *command, const LexLine *args) {
    if (strcmp(command, "REGISTER") == 0) ops_register(engine, args);
    else if (strcmp(command, "UPDATE") == 0) ops_update(engine, args);
    else if (strcmp(command, "REMOVE") == 0) ops_remove(engine, args);
    else if (strcmp(command, "ROLLBACK") == 0) ops_rollback(engine, args);
    else if (strcmp(command, "FILTER") == 0) ops_filter(engine, args);
    else if (strcmp(command, "LEADERBOARD") == 0) ops_leaderboard(engine, args);
    else if (strcmp(command, "REPORT") == 0) ops_report(engine, args);
    else ops_error("UNKNOWN_CMD");
}
