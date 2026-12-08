#include "common.h"

static void dispatch(Engine *engine, const Line *line, LineBuf *out) {
    if (strcmp(line->cmd, "CREATE") == 0) {
        ops_create(engine, line, out);
    } else if (strcmp(line->cmd, "CONFIG") == 0) {
        ops_config(engine, line, out);
    } else if (strcmp(line->cmd, "MISSION") == 0) {
        ops_mission(engine, line, out);
    } else if (strcmp(line->cmd, "SCORE") == 0) {
        ops_score(engine, line, out);
    } else if (strcmp(line->cmd, "FILTER") == 0) {
        srch_filter(&engine->reg, line, out);
    } else if (strcmp(line->cmd, "LEADERBOARD") == 0) {
        srch_leaderboard(&engine->reg, line, out);
    } else if (strcmp(line->cmd, "ROLLBACK") == 0) {
        ops_rollback(engine, line, out);
    } else {
        lb_printf(out, "ERR %s", status_text(ST_UNKNOWN));
    }
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Line line;
        lex_tokenize(raw, &line);
        if (!line.ok) {
            if (line.code != ST_EMPTY) {
                printf("ERR %s\n", status_text(line.code));
            }
            continue;
        }
        if (strcmp(line.cmd, "EXIT") == 0 || strcmp(line.cmd, "QUIT") == 0) {
            break;
        }
        LineBuf out;
        out.count = 0;
        dispatch(&engine, &line, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.rows[i]);
        }
    }
    ops_free(&engine);
    return 0;
}
