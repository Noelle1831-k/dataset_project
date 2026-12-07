#include "app.h"

void dispatch_command(Canvas *canvas, History *history, const char *cmd,
                      char args[][MAX_TOKEN], int nargs, Out *out) {
    if (strcmp(cmd, "CANVAS") == 0) {
        cmd_canvas(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        cmd_move(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "STYLE") == 0) {
        cmd_style(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "LINK") == 0) {
        cmd_link(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(canvas, args, nargs, history, out);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        query_dispatch(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(canvas, args, nargs, out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nargs != 0) {
            out_add(out, "ERR BAD_ARG");
            return;
        }
        if (!canvas_ready(canvas)) {
            out_add(out, "ERR NO_CANVAS");
            return;
        }
        stats_lines(canvas, out);
        return;
    }
    if (strcmp(cmd, "EXPORT") == 0) {
        if (nargs != 0) {
            out_add(out, "ERR BAD_ARG");
            return;
        }
        export_lines(canvas, out);
        return;
    }
    out_add(out, "ERR BAD_CMD");
}

int main(void) {
    static Canvas canvas;
    static History history;
    static Out out;
    static char tokens[MAX_TOKENS][MAX_TOKEN];
    static char line[MAX_LINE_LEN * 4];
    canvas_init(&canvas);
    history_init(&history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        char cmd[MAX_TOKEN];
        int i = 0;
        while (tokens[0][i] != '\0' && i < MAX_TOKEN - 1) {
            char ch = tokens[0][i];
            cmd[i] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
            i++;
        }
        cmd[i] = '\0';
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        out_reset(&out);
        if (should_record(cmd)) {
            history_snapshot(&history, &canvas, cmd);
            dispatch_command(&canvas, &history, cmd, tokens + 1, count - 1, &out);
            if (out.count > 0 && strncmp(out.lines[0], "OK", 2) == 0) {
                history_push(&history);
            }
        } else {
            dispatch_command(&canvas, &history, cmd, tokens + 1, count - 1, &out);
        }
        i = 0;
        while (i < out.count) {
            printf("%s\n", out.lines[i]);
            i++;
        }
    }
    return 0;
}
