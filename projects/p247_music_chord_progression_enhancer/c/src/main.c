/* Command router and the stdin -> stdout execution loop. */

#include "app.h"

static App g_app;

static int dispatch(const char *cmd, char **args, int nargs) {
    if (strcmp(cmd, "LOAD") == 0) {
        op_load(&g_app, args, nargs);
    } else if (strcmp(cmd, "ADD") == 0) {
        op_add(&g_app, args, nargs);
    } else if (strcmp(cmd, "SET") == 0) {
        op_set(&g_app, args, nargs);
    } else if (strcmp(cmd, "DEL") == 0) {
        op_del(&g_app, args, nargs);
    } else if (strcmp(cmd, "SUGGEST") == 0) {
        op_suggest(&g_app, args, nargs);
    } else if (strcmp(cmd, "ANALYZE") == 0) {
        op_analyze(&g_app, args, nargs);
    } else if (strcmp(cmd, "SHOW") == 0) {
        op_show(&g_app, args, nargs);
    } else if (strcmp(cmd, "RANK") == 0) {
        op_rank(&g_app, args, nargs);
    } else if (strcmp(cmd, "STATS") == 0) {
        op_stats(&g_app, args, nargs);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (nargs != 0) {
            printf("ERR SYNTAX\n");
        } else {
            hist_undo(&g_app);
        }
    } else if (strcmp(cmd, "QUIT") == 0) {
        return 0;
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return 1;
}

int main(void) {
    char line[2048];
    memset(&g_app, 0, sizeof(g_app));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *args[32];
        char *cmd;
        int nargs = 0;
        line[strcspn(line, "\r\n")] = '\0';
        cmd = strtok(line, " \t");
        if (cmd == NULL) {
            continue;
        }
        while (nargs < 32) {
            char *tok = strtok(NULL, " \t");
            if (tok == NULL) {
                break;
            }
            args[nargs] = tok;
            nargs += 1;
        }
        if (dispatch(cmd, args, nargs) == 0) {
            break;
        }
    }
    return 0;
}
