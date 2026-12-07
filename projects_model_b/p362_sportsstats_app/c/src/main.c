#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s", status_name(status));
    if (g_error_detail[0] != '\0') {
        printf(" %s", g_error_detail);
    }
    printf("\n");
}

static StatusCode run_leaderboard(Registry *registry, const Parsed *parsed) {
    LeaderboardQuery query;
    StatusCode status = srch_parse_leaderboard(parsed, &query);
    if (status != ST_OK) {
        return status;
    }
    PlayerList list;
    srch_filter(registry, query.has_sport, query.sport, query.min_games, &list);
    if (list.count == 0) {
        return err_status(ST_EMPTY, "leaderboard");
    }
    srch_rank(&list, query.metric, query.top);
    printf("LEADERBOARD metric=%s top=%" PRId64 "\n", query.metric, query.top);
    met_print_ranking(&list, query.metric);
    printf("END count=%d\n", list.count);
    return ST_OK;
}

static StatusCode run_report(Registry *registry, const Parsed *parsed) {
    ReportQuery query;
    StatusCode status = srch_parse_report(parsed, &query);
    if (status != ST_OK) {
        return status;
    }
    if (query.player_report) {
        Player *player = reg_find(registry, query.id);
        if (player == NULL) {
            return err_status(ST_NOT_FOUND, "id=%s", query.id);
        }
        met_print_player(player);
        return ST_OK;
    }
    PlayerList list;
    srch_filter(registry, query.has_sport, query.sport, query.min_games, &list);
    Summary summary;
    if (!met_summarize(&list, &summary)) {
        return err_status(ST_EMPTY, "report");
    }
    met_print_summary(&summary);
    return ST_OK;
}

static StatusCode execute(Engine *engine, Registry *registry, const Parsed *parsed,
                          char *out, size_t cap) {
    if (strcmp(parsed->command, "REGISTER") == 0) {
        StatusCode status = eng_register(engine, parsed, out, cap);
        if (status == ST_OK) {
            printf("%s\n", out);
        }
        return status;
    }
    if (strcmp(parsed->command, "RECORD") == 0) {
        StatusCode status = eng_record(engine, parsed, out, cap);
        if (status == ST_OK) {
            printf("%s\n", out);
        }
        return status;
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        StatusCode status = eng_update(engine, parsed, out, cap);
        if (status == ST_OK) {
            printf("%s\n", out);
        }
        return status;
    }
    if (strcmp(parsed->command, "REMOVE") == 0) {
        StatusCode status = eng_remove(engine, parsed, out, cap);
        if (status == ST_OK) {
            printf("%s\n", out);
        }
        return status;
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        StatusCode status = eng_rollback(engine, parsed, out, cap);
        if (status == ST_OK) {
            printf("%s\n", out);
        }
        return status;
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        return run_leaderboard(registry, parsed);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        return run_report(registry, parsed);
    }
    return err_status(ST_SYNTAX, "command=%s", parsed->command);
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    char line[512];
    char out[256];
    reg_init(&registry);
    jrn_init(&journal);
    eng_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const char *cursor = line;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            continue;
        }
        error_clear();
        Parsed parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status == ST_OK && parsed.command[0] == '\0') {
            continue;
        }
        if (status == ST_OK &&
            (strcmp(parsed.command, "EXIT") == 0 ||
             strcmp(parsed.command, "QUIT") == 0)) {
            if (parsed.field_count > 0) {
                status = err_status(ST_SYNTAX, "exit_fields");
            } else {
                break;
            }
        }
        if (status == ST_OK) {
            status = execute(&engine, &registry, &parsed, out, sizeof(out));
        }
        if (status != ST_OK) {
            print_error(status);
        }
    }
    jrn_free(&journal);
    return 0;
}
