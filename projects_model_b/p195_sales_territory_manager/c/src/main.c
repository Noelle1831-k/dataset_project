#include "common.h"

#define TOKEN_CAP 64

static const char *status_text(StatusCode code) {
    switch (code) {
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_DUPLICATE:
        return "DUPLICATE";
    case ST_EMPTY:
        return "EMPTY";
    case ST_CAPACITY:
        return "CAPACITY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_UNKNOWN:
        return "UNKNOWN";
    default:
        return "ARG";
    }
}

static void emit_status(StatusCode code, const char *line) {
    if (code == ST_OK) {
        printf("%s\n", line);
    } else {
        printf("ERR %s\n", status_text(code));
    }
}

static bool handle_leaderboard(char **args, int argc, Registry *reg) {
    if (argc < 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    int64_t limit = 0;
    if (!lex_parse_uint(args[0], &limit) || limit < 1 || limit > 100) {
        printf("ERR ARG\n");
        return true;
    }
    bool has_region = false;
    char region[9] = {0};
    char metric_text[10] = "score";
    char *seen[4];
    int seen_count = 0;
    for (int index = 1; index < argc; index++) {
        char *key = NULL;
        char *value = NULL;
        if (!lex_parse_kv(args[index], &key, &value) ||
            !(strcmp(key, "region") == 0 || strcmp(key, "metric") == 0)) {
            printf("ERR ARG\n");
            return true;
        }
        for (int prior = 0; prior < seen_count; prior++) {
            if (strcmp(seen[prior], key) == 0) {
                printf("ERR ARG\n");
                return true;
            }
        }
        if (seen_count >= 4) {
            printf("ERR ARG\n");
            return true;
        }
        seen[seen_count++] = key;
        if (strcmp(key, "region") == 0) {
            if (!lex_normalize_region(value, region, sizeof(region))) {
                printf("ERR ARG\n");
                return true;
            }
            has_region = true;
        } else {
            const char *allowed[] = {"score", "actual", "potential"};
            if (!lex_parse_enum(value, allowed, 3, metric_text, sizeof(metric_text))) {
                printf("ERR ARG\n");
                return true;
            }
        }
    }
    int metric = 0;
    if (strcmp(metric_text, "actual") == 0) {
        metric = 1;
    } else if (strcmp(metric_text, "potential") == 0) {
        metric = 2;
    }
    Territory pool[MAX_TERRITORIES];
    int pool_count = 0;
    for (size_t index = 0; index < MAX_TERRITORIES; index++) {
        Territory *territory = &reg->territories[index];
        if (!territory->used || strcmp(territory->status, "active") != 0) {
            continue;
        }
        if (has_region && strcmp(territory->region, region) != 0) {
            continue;
        }
        pool[pool_count++] = *territory;
    }
    met_leaderboard(stdout, pool, pool_count, (int)limit, metric);
    return true;
}

static bool handle_update(char **args, int argc, Registry *reg, Journal *journal) {
    if (argc < 2) {
        printf("ERR SYNTAX\n");
        return true;
    }
    Change changes[16];
    char *seen[16];
    int change_count = 0;
    if (argc - 1 > 16) {
        printf("ERR ARG\n");
        return true;
    }
    for (int index = 1; index < argc; index++) {
        char *key = NULL;
        char *value = NULL;
        if (!lex_parse_kv(args[index], &key, &value)) {
            printf("ERR ARG\n");
            return true;
        }
        for (int prior = 0; prior < change_count; prior++) {
            if (strcmp(seen[prior], key) == 0) {
                printf("ERR ARG\n");
                return true;
            }
        }
        seen[change_count] = key;
        changes[change_count].key = key;
        changes[change_count].value = value;
        change_count++;
    }
    char line[LINE_CAP];
    StatusCode code = ops_update(reg, journal, args[0], changes, change_count,
                                 line, sizeof(line));
    emit_status(code, line);
    return true;
}

static bool dispatch(char **tokens, int count, Registry *reg, Journal *journal) {
    char command[16];
    lex_upper(tokens[0], command, sizeof(command));
    char **args = &tokens[1];
    int argc = count - 1;
    char line[LINE_CAP];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        if (argc != 4) {
            printf("ERR SYNTAX\n");
        } else {
            emit_status(ops_register(reg, args[0], args[1], args[2], args[3],
                                     line, sizeof(line)), line);
        }
        return false;
    }
    if (strcmp(command, "ASSIGN") == 0) {
        if (argc != 5) {
            printf("ERR SYNTAX\n");
        } else {
            emit_status(ops_assign(reg, journal, args[0], args[1], args[2],
                                   args[3], args[4], line, sizeof(line)), line);
        }
        return false;
    }
    if (strcmp(command, "UPDATE") == 0) {
        handle_update(args, argc, reg, journal);
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
        } else {
            emit_status(ops_remove(reg, journal, args[0], line, sizeof(line)), line);
        }
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
        } else {
            int64_t steps = 0;
            if (!lex_parse_uint(args[0], &steps) || steps > 1000) {
                printf("ERR ARG\n");
            } else {
                emit_status(ops_rollback(reg, journal, steps, line, sizeof(line)), line);
            }
        }
        return false;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterSpec spec;
        if (!srch_parse_filter(args, argc, &spec)) {
            printf("ERR ARG\n");
        } else {
            Territory all[MAX_TERRITORIES];
            Territory shown[MAX_TERRITORIES];
            int all_count = reg_copy_all(reg, all, MAX_TERRITORIES);
            int shown_count = srch_select(all, all_count, &spec, shown, MAX_TERRITORIES);
            met_render_filter(stdout, shown, shown_count);
        }
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(args, argc, reg);
        return false;
    }
    printf("ERR UNKNOWN\n");
    return false;
}

int main(void) {
    Registry reg;
    Journal journal;
    memset(&reg, 0, sizeof(reg));
    memset(&journal, 0, sizeof(journal));
    char input[2048];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        char *tokens[TOKEN_CAP];
        int count = lex_split(input, tokens, TOKEN_CAP);
        if (count == 0) {
            continue;
        }
        if (dispatch(tokens, count, &reg, &journal)) {
            break;
        }
    }
    return 0;
}
