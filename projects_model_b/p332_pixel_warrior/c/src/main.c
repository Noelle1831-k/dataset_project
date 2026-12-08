#include "common.h"

static int route_read(char *buffer, size_t size) {
    size_t len = 0;
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] != '\n' && !feof(stdin)) {
        int ch = 0;
        while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
            /* drain an overlong physical line */
        }
        return 2;
    }
    return 1;
}

static void route_filter(OperationEngine *game, const ParsedLine *line, Output *out) {
    static const char *optional[4] = {"min_hp", "status", "sort", "limit"};
    FilterSpec spec;
    const Enemy *picked[MAX_ENEMIES];
    int count = 0;
    if (!game->armed) {
        out_error(out, "NO_RUN");
        return;
    }
    if (!lex_exactly(line, NULL, 0, optional, 4)) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (!srch_parse_filter(line, &spec)) {
        out_error(out, "BAD_ARG");
        return;
    }
    count = srch_select(&game->registry, &spec, picked, MAX_ENEMIES);
    out_add(out, "FILTER count=%d", count);
    for (int i = 0; i < count; i += 1) {
        out_add(out, "ENEMY id=%" PRId64 " name=%s hp=%" PRId64 " max=%" PRId64
                " def=%" PRId64 " alive=%d dmg=%" PRId64,
                picked[i]->id, picked[i]->name, picked[i]->hp, picked[i]->max_hp,
                picked[i]->def, picked[i]->alive ? 1 : 0, picked[i]->damage);
    }
}

static void route_report(OperationEngine *game, const ParsedLine *line, Output *out) {
    const Enemy *ranked[3];
    int count = 0;
    if (!game->armed) {
        out_error(out, "NO_RUN");
        return;
    }
    if (line->argc != 0) {
        out_error(out, "BAD_ARG");
        return;
    }
    count = srch_leaderboard(&game->registry, ranked, 3);
    met_report(game, ranked, count, out);
}

static void route_dispatch(OperationEngine *game, const ParsedLine *line, Output *out) {
    const char *command = line->command;
    if (strcmp(command, "INIT") == 0) {
        ops_init_run(game, line, out);
        return;
    }
    if (strcmp(command, "ENGAGE") == 0) {
        ops_engage(game, line, out);
        return;
    }
    if (strcmp(command, "UPGRADE") == 0) {
        ops_upgrade(game, line, out);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(game, line, out);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        route_filter(game, line, out);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        route_report(game, line, out);
        return;
    }
    out_error(out, "UNKNOWN_CMD");
}

int main(void) {
    OperationEngine game;
    char buffer[MAX_LINE];
    int status = 0;
    ops_init(&game);
    while ((status = route_read(buffer, sizeof(buffer))) != 0) {
        ParsedLine line;
        Output out;
        if (status == 2) {
            printf("ERR BAD_SYNTAX\n");
            continue;
        }
        lex_split(buffer, &line);
        if (line.empty) {
            continue;
        }
        if (line.bad_syntax) {
            printf("ERR BAD_SYNTAX\n");
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            printf("BYE score=%" PRId64 " kills=%" PRId64 "\n",
                   game.armed ? game.state.score : 0,
                   game.armed ? game.state.kills : 0);
            break;
        }
        out_init(&out);
        route_dispatch(&game, &line, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    ops_dispose(&game);
    return 0;
}
