#include "common.h"

static void print_result(const OpsResult *result) {
    char text[256];
    if (!result->ok) {
        met_error_line(result->error, text, sizeof(text));
        printf("%s\n", text);
    } else if (result->data != NULL) {
        met_report_line(result->data, text, sizeof(text));
        printf("%s\n", text);
    } else {
        printf("%s\n", result->line);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OpsEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        lex_parse_line(line, &parsed);
        if (parsed.cmd[0] == '\0') continue;
        if (strcmp(parsed.cmd, "EXIT") == 0 || strcmp(parsed.cmd, "QUIT") == 0) break;
        if (parsed.error[0] != '\0') {
            char text[32];
            met_error_line(parsed.error, text, sizeof(text));
            printf("%s\n", text);
            continue;
        }
        OpsResult result;
        if (strcmp(parsed.cmd, "REGISTER") == 0) {
            ops_register(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "CAPTION") == 0) {
            ops_caption(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "REVISE") == 0) {
            ops_revise(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "REMOVE") == 0) {
            ops_remove(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "REPORT") == 0) {
            ops_report(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "ROLLBACK") == 0) {
            ops_rollback(&engine, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.cmd, "LEADERBOARD") == 0) {
            Selection selection;
            MetSummary summary;
            char metric[16];
            char error[16];
            if (!srch_decode(&parsed, &registry, &selection, metric, error)) {
                char text[32];
                met_error_line(error, text, sizeof(text));
                printf("%s\n", text);
                continue;
            }
            if (selection.count == 0) {
                printf("LEADERBOARD empty\n");
            } else {
                for (int index = 0; index < selection.count; ++index) {
                    char text[160];
                    met_rank_line((int64_t)index + 1, selection.items[index],
                                  text, sizeof(text));
                    printf("%s\n", text);
                }
                met_summary(selection.items, selection.count, &summary);
                printf("END count=%" PRId64 " mean_cov_bp=%" PRId64 "\n",
                       summary.count, summary.mean_cov_bp);
            }
            srch_free(&selection);
        } else {
            printf("ERR CMD\n");
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
