#include "app.h"

static void dispatch(Vault *vault, History *history, char tokens[][TOKEN_SIZE], int count) {
    char out[512];
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        add_account(vault, history, tokens, count, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        update_account(vault, history, tokens, count, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        delete_account(vault, history, tokens, count, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "SHOW") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int id = 0;
        if (!parse_int_token(tokens[1], 1, MAX_ID, &id)) {
            printf("ERR ARG\n");
            return;
        }
        show_account(vault, id, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (count > 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        int min_score = 0;
        if (count >= 2 && !parse_int_token(tokens[1], 0, 100, &min_score)) {
            printf("ERR ARG\n");
            return;
        }
        const char *prefix = NULL;
        if (count == 3) {
            if (!is_token(tokens[2])) {
                printf("ERR ARG\n");
                return;
            }
            prefix = tokens[2];
        }
        list_accounts(vault, min_score, prefix);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        rank_report(vault, tokens, count);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        stats_report(vault, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        rollback(vault, history, tokens, count, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Vault vault;
    History history;
    vault_init(&vault);
    history_init(&history);
    char line[4096];
    char tokens[MAX_FIELDS][TOKEN_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_fields(line, tokens, MAX_FIELDS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&vault, &history, tokens, count);
    }
    vault_free(&vault);
    history_free(&history);
    return 0;
}
