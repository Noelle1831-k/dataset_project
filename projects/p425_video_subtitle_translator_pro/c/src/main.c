#include "app.h"

void do_undo(AppState *state, char **args, int nargs) {
    if (nargs != 1) {
        printf("ERR ARGC\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (lookup_video(state, args[0]) == NULL) {
        printf("ERR NO_VIDEO\n");
        return;
    }
    char op[8];
    int affected = 0;
    if (!undo_video(state, args[0], op, &affected)) {
        printf("ERR NO_UNDO\n");
        return;
    }
    printf("OK UNDO %s %s %d\n", args[0], op, affected);
}

void dispatch(AppState *state, char **tokens, int ntok) {
    char **args = tokens + 1;
    int nargs = ntok - 1;
    const char *cmd = tokens[0];
    if (strcmp(cmd, "SETUP") == 0) {
        do_setup(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "ADD") == 0) {
        do_add(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "TRANS") == 0) {
        do_trans(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "AUTO") == 0) {
        do_auto(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "EDIT") == 0) {
        do_edit(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        do_del(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        do_undo(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        do_query(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        do_rank(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        do_stats(state, args, nargs);
        return;
    }
    if (strcmp(cmd, "EXPORT") == 0) {
        do_export(state, args, nargs);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int run_cli(void) {
    AppState state;
    state.videos = (Video *)calloc(MAX_VIDEOS, sizeof(Video));
    state.video_count = 0;
    state.record_count = 0;
    if (state.videos == NULL) {
        return 1;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, tokens, ntok);
    }
    free(state.videos);
    return 0;
}

int main(void) {
    return run_cli();
}
