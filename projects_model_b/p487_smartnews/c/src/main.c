#include "common.h"

static StatusCode dispatch(App *app, const Line *line)
{
    if (strcmp(line->command, "REGISTER") == 0) return ops_register(app, line);
    if (strcmp(line->command, "UPDATE") == 0) return ops_update(app, line);
    if (strcmp(line->command, "REMOVE") == 0) return ops_remove(app, line);
    if (strcmp(line->command, "PREF") == 0) return ops_pref(app, line);
    if (strcmp(line->command, "RECOMMEND") == 0) return ops_recommend(app, line);
    if (strcmp(line->command, "FILTER") == 0) return ops_filter(app, line);
    if (strcmp(line->command, "INSPECT") == 0) return ops_inspect(app, line);
    if (strcmp(line->command, "REPORT") == 0) return ops_report(app, line);
    if (strcmp(line->command, "ROLLBACK") == 0) return ops_rollback(app, line);
    return ST_SYNTAX;
}

static bool is_stop(const char *command)
{
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0 ||
           strcmp(command, "EOF") == 0;
}

int main(void)
{
    App *app = (App *)calloc(1, sizeof(App));
    if (app == NULL) return 1;
    reg_init(&app->registry);
    if (!jrn_init(&app->journal, SN_JOURNAL_CAPACITY)) {
        free(app);
        return 1;
    }
    char raw[16384];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Line line;
        bool empty = false;
        StatusCode status = lex_parse(raw, &line, &empty);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
            continue;
        }
        if (empty) continue;
        const char *none[] = { NULL };
        if (is_stop(line.command)) {
            if (lex_check(&line, none, none) != ST_OK) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        status = dispatch(app, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        }
    }
    jrn_destroy(&app->journal);
    free(app);
    return 0;
}
