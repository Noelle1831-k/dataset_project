#include "common.h"

static void print_error(StatusCode status)
{
    printf("ERR %s\n", st_name(status));
}

int main(void)
{
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        bool blank = true;
        for (int i = 0; line[i] != '\0'; i += 1) if (!isspace((unsigned char)line[i])) blank = false;
        if (blank) continue;
        ParsedLine parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.args.count != 0) {
                print_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        char out[MAX_OUTPUT];
        bool announce = false;
        if (strcmp(parsed.command, "DEFINE") == 0) { announce = true; status = ops_define(&registry, &journal, &parsed.args, out, sizeof(out)); }
        else if (strcmp(parsed.command, "UPDATE") == 0) { announce = true; status = ops_update(&registry, &journal, &parsed.args, out, sizeof(out)); }
        else if (strcmp(parsed.command, "REMOVE") == 0) { announce = true; status = ops_remove(&registry, &journal, &parsed.args, out, sizeof(out)); }
        else if (strcmp(parsed.command, "ROLLBACK") == 0) { announce = true; status = ops_rollback(&registry, &journal, &parsed.args, out, sizeof(out)); }
        else if (strcmp(parsed.command, "FILTER") == 0) {
            Selection selection;
            status = srch_select(&registry, &parsed.args, &selection);
            if (status == ST_OK) {
                printf("FILTER count=%d\n", selection.count);
                int shown = selection.limit < selection.count ? selection.limit : selection.count;
                for (int i = 0; i < shown; i += 1) {
                    met_item(&selection.items[i], out, sizeof(out));
                    printf("%s\n", out);
                }
            }
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            Pattern ranked[MAX_PATTERNS];
            int count = 0;
            status = srch_leaderboard(&registry, &parsed.args, ranked, &count);
            if (status == ST_OK) {
                printf("LEADERBOARD count=%d\n", count);
                for (int i = 0; i < count; i += 1) {
                    printf("RANK pos=%d id=%s score=%" PRId64 "\n", i + 1, ranked[i].id, ranked[i].score);
                }
            }
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            if (parsed.args.count != 0) status = ST_BAD_ARG;
            else {
                Pattern all[MAX_PATTERNS];
                int count = reg_all(&registry, all);
                char report[3][MAX_OUTPUT];
                met_report(all, count, report);
                for (int i = 0; i < 3; i += 1) printf("%s\n", report[i]);
            }
        } else status = ST_SYNTAX;
        if (status != ST_OK) print_error(status);
        else if (announce) printf("%s\n", out);
    }
    jrn_free(&journal);
    return 0;
}
