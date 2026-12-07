#include "app.h"

static bool is_exit_word(const char *word) {
    return strcmp(word, "QUIT") == 0 || strcmp(word, "EOF") == 0;
}

static void upper_word(char *word) {
    for (size_t i = 0; word[i] != '\0'; i += 1) {
        char ch = word[i];
        if (ch >= 'a' && ch <= 'z') {
            word[i] = (char)(ch - 32);
        }
    }
}

int dispatch(Vault *vault, char toks[][MAX_TOK], int n) {
    char head[MAX_TOK];
    copy_str(head, MAX_TOK, toks[0]);
    upper_word(head);
    if (strcmp(head, "BOOK") == 0) {
        return op_book(vault, toks, n);
    }
    if (strcmp(head, "ADD") == 0) {
        return op_add(vault, toks, n);
    }
    if (strcmp(head, "EDIT") == 0) {
        return op_edit(vault, toks, n);
    }
    if (strcmp(head, "DEL") == 0) {
        return op_del(vault, toks, n);
    }
    if (strcmp(head, "FIND") == 0) {
        return op_find(vault, toks, n);
    }
    if (strcmp(head, "RANK") == 0) {
        return op_rank(vault, toks, n);
    }
    if (strcmp(head, "STATS") == 0) {
        return op_stats(vault, toks, n);
    }
    if (strcmp(head, "UNDO") == 0) {
        if (n != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return undo_last(vault);
    }
    printf("ERR CMD\n");
    return 0;
}

int main(void) {
    Vault vault;
    char line[LINE_CAP];
    char toks[MAX_TOKENS + 4][MAX_TOK];
    vault_init(&vault);
    while (fgets(line, LINE_CAP, stdin) != NULL) {
        int n = split_tokens(line, toks, MAX_TOKENS + 4);
        if (n < 0) {
            printf("ERR ARG\n");
            continue;
        }
        if (n == 0) {
            continue;
        }
        if (is_exit_word(toks[0])) {
            break;
        }
        dispatch(&vault, toks, n);
    }
    return 0;
}
