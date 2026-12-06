#include "app.h"

void command_stats(Vault *vault, TokenList *tokens, Out *out) {
    if (tokens->count != 1) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    Volume *sorted[MAX_VOLUMES];
    int n = sorted_volumes(vault, sorted, MAX_VOLUMES);
    long long logical = 0;
    long long stored = 0;
    vault_totals(sorted, n, &logical, &stored);
    Volume *best = rank_best(sorted, n);
    const char *best_id = "-";
    if (best != NULL) {
        best_id = best->vid;
    }
    out_add(out, "STATS volumes=%d snaps=%d logical=%lld stored=%lld best=%s",
            n, vault_count_snaps(vault), logical, stored, best_id);
    for (int i = 0; i < n; i += 1) {
        char line[OUT_LINE_LEN];
        volume_line(sorted[i], best, line, sizeof(line));
        out_add(out, "%s", line);
    }
}

void dispatch_command(Vault *vault, History *history, TokenList *tokens, Out *out) {
    char *cmd = command_of(tokens);
    if (strcmp(cmd, "CREATE") == 0) {
        command_create(vault, history, tokens, out);
        return;
    }
    if (strcmp(cmd, "BACKUP") == 0) {
        command_backup(vault, history, tokens, out);
        return;
    }
    if (strcmp(cmd, "SNAP") == 0) {
        command_snap(vault, history, tokens, out);
        return;
    }
    if (strcmp(cmd, "RESTORE") == 0) {
        command_restore(vault, tokens, out);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        command_undo(vault, history, tokens, out);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        command_list(vault, tokens, out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        command_stats(vault, tokens, out);
        return;
    }
    out_add(out, "%s", ERR_CMD);
}

int main(void) {
    Vault vault;
    History history;
    vault_init(&vault);
    history_init(&history);
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        TokenList tokens;
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(command_of(&tokens), "QUIT") == 0) {
            break;
        }
        Out out;
        out_init(&out);
        dispatch_command(&vault, &history, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    vault_free(&vault);
    return 0;
}
