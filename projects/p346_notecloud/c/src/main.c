#include "app.h"

static bool dispatch(Store *st, History *hist, char **tokens, int nt, Out *out) {
    const char *command = tokens[0];
    char **args = tokens + 1;
    int argc = nt - 1;
    if (strcmp(command, "NB") == 0) {
        cmd_nb(st, args, argc, out);
        return false;
    }
    if (strcmp(command, "NOTE") == 0) {
        cmd_note(st, hist, args, argc, out);
        return false;
    }
    if (strcmp(command, "EDIT") == 0) {
        cmd_edit(st, hist, args, argc, out);
        return false;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_del(st, hist, args, argc, out);
        return false;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(st, hist, args, argc, out);
        return false;
    }
    if (strcmp(command, "SYNC") == 0) {
        cmd_sync(st, args, argc, out);
        return false;
    }
    if (strcmp(command, "LIST") == 0) {
        cmd_list(st, args, argc, out);
        return false;
    }
    if (strcmp(command, "TOP") == 0) {
        cmd_top(st, args, argc, out);
        return false;
    }
    if (strcmp(command, "STATS") == 0) {
        cmd_stats(st, args, argc, out);
        return false;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (argc != 0) {
            out_add(out, "ERR SYNTAX");
            return false;
        }
        return true;
    }
    out_add(out, "ERR SYNTAX");
    return false;
}

int main(void) {
    static Store st;
    static History hist;
    static Out out;
    char line[1024];
    st.nb_count = 0;
    st.note_count = 0;
    st.rev = 0;
    history_init(&hist);
    out_init(&out);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int nt = 0;
        char *tok = strtok(line, " \t\r\n\v\f");
        while (tok != NULL) {
            if (nt < MAX_TOKENS) {
                tokens[nt] = tok;
                nt += 1;
            }
            tok = strtok(NULL, " \t\r\n\v\f");
        }
        if (nt == 0) {
            continue;
        }
        bool stop = dispatch(&st, &hist, tokens, nt, &out);
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
        out_init(&out);
        if (stop) {
            break;
        }
    }
    return 0;
}
