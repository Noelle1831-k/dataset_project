#include "app.h"

static Store g_store;
static char g_out[OUT_MAX];

static void handle_line(char *cmd, char **args, int argc) {
    if (strcmp(cmd, "UNDO") == 0) {
        undo(&g_store, g_out);
        return;
    }
    if (strcmp(cmd, "NOW") == 0) {
        int day = 0;
        if (argc != 1) {
            copy_text(g_out, OUT_MAX, "ERR ARG");
            return;
        }
        if (!parse_int(args[0], &day)) {
            copy_text(g_out, OUT_MAX, "ERR ARG");
            return;
        }
        if (!in_range(day, 0, 100000)) {
            copy_text(g_out, OUT_MAX, "ERR RANGE");
            return;
        }
        g_store.now = day;
        copy_text(g_out, OUT_MAX, "OK NOW ");
        append_int(g_out, OUT_MAX, day);
        return;
    }
    if (strcmp(cmd, "MEMBER") == 0) {
        cmd_member(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "TASK") == 0) {
        cmd_task(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "ASSIGN") == 0) {
        cmd_assign(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "LOG") == 0) {
        cmd_log(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "STATUS") == 0) {
        cmd_status(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        cmd_list(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(&g_store, args, argc, g_out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(&g_store, args, argc, g_out);
        return;
    }
    copy_text(g_out, OUT_MAX, "ERR CMD");
}

int main(void) {
    char line[512];
    char *tokens[64];
    int count;
    init_store(&g_store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        count = tokenize(line, tokens, 64);
        if (count == 0) {
            continue;
        }
        to_upper(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle_line(tokens[0], &tokens[1], count - 1);
        fputs(g_out, stdout);
        fputc('\n', stdout);
    }
    return 0;
}
