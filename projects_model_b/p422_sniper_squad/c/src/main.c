#include "common.h"

static void lower_copy(const char *source, char *out, size_t capacity) {
    size_t index = 0;
    for (; source[index] != '\0' && index + 1 < capacity; ++index) {
        out[index] = (char)tolower((unsigned char)source[index]);
    }
    out[index] = '\0';
}

static const char *code_text(StatusCode code) {
    switch (code) {
    case ST_BAD_ARG: return "SYNTAX";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_RANGE: return "RANGE";
    case ST_NO_INIT: return "NO_INIT";
    case ST_DUP: return "DUP";
    case ST_BUDGET: return "BUDGET";
    case ST_CONFLICT: return "CONFLICT";
    case ST_STATE: return "STATE";
    case ST_ROLLBACK: return "ROLLBACK";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    default: return "STATE";
    }
}

static void print_error(StatusCode code) {
    printf("ERR %s\n", code_text(code));
}

static const char *fallback(const KeyMap *pairs, const char *key, const char *value) {
    const char *found = lex_get(pairs, key);
    return found == NULL ? value : found;
}

static StatusCode print_report(const KeyMap *pairs, const Registry *registry) {
    if (lex_get(pairs, "mode") == NULL) {
        if (!lex_keys(pairs, "", "")) return ST_BAD_ARG;
        char line[MAX_LINE_OUT];
        met_summary(registry, line);
        printf("%s\n", line);
        return ST_OK;
    }
    char mode[32];
    lower_copy(lex_get(pairs, "mode"), mode, sizeof(mode));
    if (strcmp(mode, "summary") == 0) {
        if (!lex_keys(pairs, "mode", "")) return ST_BAD_ARG;
        char line[MAX_LINE_OUT];
        met_summary(registry, line);
        printf("%s\n", line);
        return ST_OK;
    }
    if (strcmp(mode, "filter") == 0) {
        if (!lex_keys(pairs, "mode field", "min max order limit")) return ST_BAD_ARG;
        int64_t low = 0;
        int64_t high = 0;
        int64_t limit = 0;
        StatusCode issue = lex_int(fallback(pairs, "min", "0"), -1, 1000, &low);
        if (issue == ST_OK) issue = lex_int(fallback(pairs, "max", "100"), -1, 1000, &high);
        if (issue != ST_OK) return issue;
        char order[8];
        lower_copy(fallback(pairs, "order", "desc"), order, sizeof(order));
        if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) return ST_RANGE;
        issue = lex_int(fallback(pairs, "limit", "5"), 1, 20, &limit);
        if (issue != ST_OK) return issue;
        Selection selection;
        issue = srch_select(registry, lex_get(pairs, "field"), (int)low, (int)high,
                            strcmp(order, "desc") == 0, (int)limit, &selection);
        if (issue != ST_OK) return issue;
        printf("REPORT mode=filter count=%d\n", selection.total);
        for (int index = 0; index < selection.count; ++index) {
            char line[MAX_LINE_OUT];
            met_render_sniper(&selection.items[index], line);
            printf("%s\n", line);
        }
        return ST_OK;
    }
    if (strcmp(mode, "leaderboard") == 0) {
        if (!lex_keys(pairs, "mode", "field limit")) return ST_BAD_ARG;
        int64_t limit = 0;
        StatusCode issue = lex_int(fallback(pairs, "limit", "3"), 1, 20, &limit);
        if (issue != ST_OK) return issue;
        Selection selection;
        issue = srch_leaderboard(registry, fallback(pairs, "field", "skill"),
                                 (int)limit, &selection);
        if (issue != ST_OK) return issue;
        printf("REPORT mode=leaderboard count=%d\n", selection.total);
        for (int index = 0; index < selection.count; ++index) {
            char line[MAX_LINE_OUT];
            met_render_sniper(&selection.items[index], line);
            printf("%s\n", line);
        }
        return ST_OK;
    }
    if (strcmp(mode, "query") == 0) {
        if (!lex_keys(pairs, "mode id", "")) return ST_BAD_ARG;
        char id[MAX_ID];
        StatusCode issue = lex_id(lex_get(pairs, "id"), id);
        if (issue != ST_OK) return issue;
        Sniper *sniper = reg_find_sniper((Registry *)registry, id);
        if (sniper == NULL) return ST_NOT_FOUND;
        char line[MAX_LINE_OUT];
        met_render_sniper(sniper, line);
        printf("%s\n", line);
        return ST_OK;
    }
    if (strcmp(mode, "mission") == 0) {
        if (!lex_keys(pairs, "mode id", "")) return ST_BAD_ARG;
        char id[MAX_ID];
        StatusCode issue = lex_id(lex_get(pairs, "id"), id);
        if (issue != ST_OK) return issue;
        Mission *mission = reg_find_mission((Registry *)registry, id);
        if (mission == NULL) return ST_NOT_FOUND;
        char line[MAX_LINE_OUT];
        met_render_mission(mission, line);
        printf("%s\n", line);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

static void handle_rollback(const KeyMap *pairs, Registry *registry, JournalLog *journal) {
    if (!lex_keys(pairs, "", "steps")) {
        print_error(ST_BAD_ARG);
        return;
    }
    int64_t steps = 0;
    StatusCode parse_issue = lex_int(fallback(pairs, "steps", "1"), 1, 1000000, &steps);
    if (parse_issue != ST_OK) {
        print_error(parse_issue);
        return;
    }
    Registry restored;
    int remaining = 0;
    StatusCode issue = jrn_rollback(journal, steps, &restored, &remaining);
    if (issue != ST_OK) {
        print_error(issue);
        return;
    }
    reg_restore(registry, &restored);
    printf("OK ROLLBACK steps=%" PRId64 " budget=%" PRId64 " snipers=%d missions=%d history=%d\n",
           steps, registry->budget, registry->sniper_count, registry->mission_count, remaining);
}

int main(void) {
    Registry registry;
    reg_clear(&registry);
    JournalLog journal;
    if (!jrn_init(&journal)) {
        print_error(ST_STATE);
        return 0;
    }
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') line[length - 1] = '\0';
        if (line[0] == '\0' || strspn(line, " \t\r") == strlen(line)) continue;
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int token_count = 0;
        if (lex_tokenize(line, tokens, &token_count) != ST_OK || token_count == 0) {
            print_error(ST_BAD_ARG);
            continue;
        }
        char command[32];
        lower_copy(tokens[0], command, sizeof(command));
        if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0) break;
        KeyMap pairs;
        if (lex_parse_kv(tokens + 1, token_count - 1, &pairs) != ST_OK) {
            print_error(ST_BAD_ARG);
            continue;
        }
        if (strcmp(command, "report") == 0) {
            if (!registry.initialized) {
                print_error(ST_NO_INIT);
                continue;
            }
            StatusCode issue = print_report(&pairs, &registry);
            if (issue != ST_OK) print_error(issue);
        } else if (strcmp(command, "rollback") == 0) {
            if (!registry.initialized) {
                print_error(ST_NO_INIT);
                continue;
            }
            handle_rollback(&pairs, &registry, &journal);
        } else if (strcmp(command, "init") == 0) {
            OpResult result = ops_init(&registry, &journal, &pairs);
            if (result.code != ST_OK) print_error(result.code);
            else printf("%s\n", result.lines[0]);
        } else if (strcmp(command, "recruit") == 0) {
            OpResult result = ops_recruit(&registry, &journal, &pairs);
            if (result.code != ST_OK) print_error(result.code);
            else printf("%s\n", result.lines[0]);
        } else if (strcmp(command, "mission") == 0) {
            OpResult result = ops_mission(&registry, &journal, &pairs);
            if (result.code != ST_OK) print_error(result.code);
            else printf("%s\n", result.lines[0]);
        } else if (strcmp(command, "assign") == 0) {
            OpResult result = ops_assign(&registry, &journal, &pairs);
            if (result.code != ST_OK) print_error(result.code);
            else printf("%s\n", result.lines[0]);
        } else if (strcmp(command, "fire") == 0) {
            OpResult result = ops_fire(&registry, &journal, &pairs);
            if (result.code != ST_OK) print_error(result.code);
            else printf("%s\n", result.lines[0]);
        } else {
            print_error(ST_UNKNOWN);
        }
    }
    jrn_free(&journal);
    return 0;
}
