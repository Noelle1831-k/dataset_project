#include "common.h"

static bool blank_line(const char *line) {
    for (const char *p = line; *p != '\0'; ++p) {
        if (!isspace((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

static void print_error(const char *error) {
    printf("ERR %s\n", error);
}

int main(void) {
    OperationEngine engine;
    memset(&engine, 0, sizeof(engine));
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        ParsedLine parsed;
        const char *error = "SYNTAX";
        if (!lex_tokenize(line, &parsed, &error)) {
            print_error(error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            const char *allowed[] = {NULL};
            const char *required[] = {NULL};
            if (!lex_check_keys(&parsed, allowed, 0, required, 0, &error)) {
                print_error(error);
                continue;
            }
            printf("OK EXIT\n");
            break;
        }
        if (strcmp(parsed.command, "REGISTER") == 0) {
            OpResult result;
            ops_register(&engine, &parsed, &result);
            if (result.ok) {
                printf("%s\n", result.output);
            } else {
                print_error(result.error);
            }
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            OpResult result;
            ops_update(&engine, &parsed, &result);
            if (result.ok) {
                printf("%s\n", result.output);
            } else {
                print_error(result.error);
            }
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            OpResult result;
            ops_remove(&engine, &parsed, &result);
            if (result.ok) {
                printf("%s\n", result.output);
            } else {
                print_error(result.error);
            }
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            OpResult result;
            ops_rollback(&engine, &parsed, &result);
            if (result.ok) {
                printf("%s\n", result.output);
            } else {
                print_error(result.error);
            }
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            const char *allowed[] = {"metric", "min", "limit", "sport"};
            const char *required[] = {"metric"};
            char metric[MAX_WORD + 1];
            char sport[MAX_WORD + 1] = "*";
            int64_t minimum = 0;
            int64_t limit = 0;
            if (!lex_check_keys(&parsed, allowed, 4, required, 1, &error) ||
                !lex_metric_name(&parsed, metric) ||
                !lex_bounded_default(&parsed, "min", 0, 100, 0, &minimum, &error) ||
                !lex_bounded_default(&parsed, "limit", 1, 50, 10, &limit, &error)) {
                print_error("ARG");
            } else if (lex_has_arg(&parsed, "sport") &&
                       !lex_decode_word(lex_arg(&parsed, "sport"), MAX_WORD, sport)) {
                print_error("ARG");
            } else {
                SearchResult found;
                srch_filter(&engine.registry, metric, minimum, sport, (int)limit, &found);
                char entries[OUT_CAP];
                char output[OUT_CAP];
                srch_entry_text(&found, metric, entries, sizeof(entries));
                met_render_filter(metric, minimum, sport, limit, found.matched,
                                  entries, output, sizeof(output));
                printf("%s\n", output);
            }
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            const char *allowed[] = {"metric", "top"};
            const char *required[] = {"metric", "top"};
            char metric[MAX_WORD + 1];
            int64_t top = 0;
            if (!lex_check_keys(&parsed, allowed, 2, required, 2, &error) ||
                !lex_metric_name(&parsed, metric) ||
                !lex_bounded(&parsed, "top", 1, 20, &top, &error)) {
                print_error("ARG");
            } else {
                SearchResult found;
                srch_leaderboard(&engine.registry, metric, (int)top, &found);
                char entries[OUT_CAP];
                char output[OUT_CAP];
                srch_entry_text(&found, metric, entries, sizeof(entries));
                met_render_leaderboard(metric, top, found.matched, entries,
                                       output, sizeof(output));
                printf("%s\n", output);
            }
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            const char *allowed[] = {"player"};
            const char *required[] = {"player"};
            char name[MAX_WORD + 1];
            if (!lex_check_keys(&parsed, allowed, 1, required, 1, &error) ||
                !lex_decode_word(lex_arg(&parsed, "player"), MAX_WORD, name)) {
                print_error("ARG");
            } else {
                Player *player = reg_get(&engine.registry, name);
                if (player == NULL) {
                    print_error("NOT_FOUND");
                } else {
                    ReportStats stats;
                    char output[OUT_CAP];
                    met_report(player, jrn_depth(&engine.journal, name), &stats);
                    met_render_report(player, &stats, output, sizeof(output));
                    printf("%s\n", output);
                }
            }
        } else {
            print_error("SYNTAX");
        }
    }
    return 0;
}
