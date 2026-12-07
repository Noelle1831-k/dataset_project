#include "app.h"

static void upper_copy(char *dest, const char *src, size_t size)
{
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < size) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dest[i] = ch;
        i++;
    }
    dest[i] = '\0';
}

int run_command(Store *s, const Tokens *t, Output *o)
{
    char command[32];
    upper_copy(command, t->items[0], sizeof(command));
    if (strcmp(command, "NEW") == 0) {
        cmd_new(s, t, o);
    } else if (strcmp(command, "CUE") == 0) {
        cmd_cue(s, t, o);
    } else if (strcmp(command, "TR") == 0) {
        cmd_tr(s, t, o);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(s, t, o);
    } else if (strcmp(command, "VIEW") == 0) {
        cmd_view(s, t, o);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(s, t, o);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(s, t, o);
    } else {
        out_err(o, "SYNTAX");
    }
    return 0;
}

int main(void)
{
    char line[MAX_LINE];
    Store *store = store_init();
    Output out;
    if (store == NULL) {
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        char command[32];
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        upper_copy(command, tokens.items[0], sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        out_init(&out);
        run_command(store, &tokens, &out);
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
        fflush(stdout);
    }
    free(store);
    return 0;
}
