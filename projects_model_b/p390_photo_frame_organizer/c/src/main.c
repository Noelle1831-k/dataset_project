#include "common.h"

typedef StatusCode (*Handler)(OperationContext *, const PairList *, LineBuffer *);

typedef struct {
    const char *name;
    Handler handler;
} CommandEntry;

typedef struct {
    OperationContext context;
    TokenList tokens;
    PairList pairs;
    LineBuffer output;
    char command[LEX_MAX_TOKEN];
} Application;

static StatusCode app_dispatch(Application *app) {
    static const CommandEntry table[] = {
        {"register", ops_register},
        {"update", ops_update},
        {"remove", ops_remove},
        {"inspect", ops_inspect},
        {"filter", ops_filter},
        {"leaderboard", ops_leaderboard},
        {"rollback", ops_rollback},
    };
    size_t total = sizeof(table) / sizeof(table[0]);
    for (size_t index = 0; index < total; ++index) {
        if (strcmp(table[index].name, app->command) == 0) {
            met_clear(&app->output);
            return table[index].handler(&app->context, &app->pairs, &app->output);
        }
    }
    return ST_SYNTAX;
}

static void app_close(Application *app) {
    reg_free(&app->context.registry);
    jrn_free(&app->context.journal);
}

int main(void) {
    Application app;
    memset(&app, 0, sizeof(app));
    reg_init(&app.context.registry);
    jrn_init(&app.context.journal);
    if (app.context.journal.snapshots == NULL) {
        app_close(&app);
        return 0;
    }
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        StatusCode status = lex_tokenize(line, &app.tokens);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (app.tokens.count == 0) continue;
        status = lex_read_command(&app.tokens, app.command, sizeof(app.command));
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        if (strcmp(app.command, "exit") == 0 || strcmp(app.command, "quit") == 0) {
            if (app.tokens.count > 1) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        status = lex_read_pairs(&app.tokens, &app.pairs);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        status = app_dispatch(&app);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        for (int index = 0; index < app.output.count; ++index) {
            printf("%s\n", app.output.lines[index]);
        }
    }
    app_close(&app);
    return 0;
}
