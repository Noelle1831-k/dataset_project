#include "app.h"

static int handle_new(State *st, char (*args)[MAX_TOKEN], int nargs) {
    Canvas header;
    const char *err = parse_canvas_header(args, nargs, &header);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    if (canvas_count(st) >= MAX_CANVASES) {
        printf("ERR LIMIT\n");
        return 0;
    }
    if (find_canvas(st, header.id) != NULL) {
        printf("ERR EXISTS\n");
        return 0;
    }
    record_history(st, header.id);
    add_canvas(st, header.id, header.w, header.h, header.bg);
    printf("OK %s\n", header.id);
    return 0;
}

static int handle_subject(State *st, char (*args)[MAX_TOKEN], int nargs) {
    char cid[16];
    int x = 0;
    int y = 0;
    int rw = 0;
    int rh = 0;
    const char *err = parse_rect(args, nargs, cid, &x, &y, &rw, &rh);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    err = cmd_subject(st, cid, x, y, rw, rh);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    const Canvas *canvas = find_canvas_const(st, cid);
    printf("OK %d\n", canvas->subject);
    return 0;
}

static int handle_refine(State *st, char (*args)[MAX_TOKEN], int nargs) {
    char cid[16];
    char mode[9];
    int steps = 0;
    const char *err = parse_refine(args, nargs, cid, mode, &steps);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    err = cmd_refine(st, cid, mode, steps);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    const Canvas *canvas = find_canvas_const(st, cid);
    printf("OK %d\n", canvas->subject);
    return 0;
}

static int handle_apply(State *st, char (*args)[MAX_TOKEN], int nargs) {
    char cid[16];
    char color[9];
    if (nargs != 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_id_token(args[0], cid)) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (!parse_color_token(args[1], color)) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    const char *err = cmd_apply(st, cid, color);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    printf("OK %s %s\n", cid, color);
    return 0;
}

static int handle_show(State *st, char (*args)[MAX_TOKEN], int nargs) {
    char cid[16];
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_id_token(args[0], cid)) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    cmd_show(st, cid);
    return 0;
}

static int handle_rank(State *st, char (*args)[MAX_TOKEN], int nargs) {
    int limit = 0;
    int floor = 0;
    const char *err = parse_rank(args, nargs, &limit, &floor);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    rank_print(st, limit, floor);
    return 0;
}

static int handle_drop(State *st, char (*args)[MAX_TOKEN], int nargs) {
    char cid[16];
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_id_token(args[0], cid)) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    const char *err = cmd_drop(st, cid);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    printf("OK %s\n", cid);
    return 0;
}

static int handle_undo(State *st, int nargs) {
    char cid[16];
    if (nargs != 0) {
        printf("ERR ARGS\n");
        return 0;
    }
    const char *err = undo_history(st, cid);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return 0;
    }
    printf("OK %s\n", cid);
    return 0;
}

int dispatch(State *st, const char *line) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count = 0;
    split_line(line, tokens, &count);
    if (count == 0) {
        return 0;
    }
    char cmd[MAX_TOKEN];
    copy_token(cmd, tokens[0], sizeof(cmd));
    for (size_t i = 0; cmd[i] != '\0'; i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 'a' + 'A');
        }
    }
    int nargs = count - 1;
    char (*args)[MAX_TOKEN] = tokens + 1;
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "NEW") == 0) {
        return handle_new(st, args, nargs);
    }
    if (strcmp(cmd, "SUBJECT") == 0) {
        return handle_subject(st, args, nargs);
    }
    if (strcmp(cmd, "REFINE") == 0) {
        return handle_refine(st, args, nargs);
    }
    if (strcmp(cmd, "APPLY") == 0) {
        return handle_apply(st, args, nargs);
    }
    if (strcmp(cmd, "SHOW") == 0) {
        return handle_show(st, args, nargs);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return handle_rank(st, args, nargs);
    }
    if (strcmp(cmd, "DROP") == 0) {
        return handle_drop(st, args, nargs);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return handle_undo(st, nargs);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nargs != 0) {
            printf("ERR ARGS\n");
            return 0;
        }
        stats_print(st);
        return 0;
    }
    printf("ERR SYNTAX\n");
    return 0;
}

int main(void) {
    State st;
    state_init(&st);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (dispatch(&st, line) != 0) {
            break;
        }
    }
    return 0;
}
