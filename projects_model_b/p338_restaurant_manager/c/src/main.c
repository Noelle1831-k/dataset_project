#include "common.h"

static StatusCode main_report(const Game *game, const Tokens *tokens, char *out, size_t cap) {
    Tokens args;
    Pairs pairs;
    char mode[TOKEN_LEN];
    const char *kind, *key;
    const char *top_keys[] = {"n", "key"};
    const char *filter_keys[] = {"kind", "min", "max"};
    int64_t low = 0, high = 0, limit;
    StatusCode status;
    if (tokens->n == 1) return met_summary(game, out, cap);
    strcpy(mode, tokens->items[1]);
    lex_upper(mode);
    status = lex_slice(tokens, 2, &args);
    if (status != ST_OK) return status;
    status = lex_parse_pairs(&args, &pairs);
    if (status != ST_OK) return status;
    if (strcmp(mode, "TOP") == 0) {
        status = lex_only_keys(&pairs, top_keys, 2);
        if (status != ST_OK) return status;
        key = lex_value(&pairs, "key");
        status = lex_bounded(&pairs, "n", 1, 10, &limit);
        if (status != ST_OK) return status;
        return met_top(game, key, (int)limit, out, cap);
    }
    if (strcmp(mode, "FILTER") == 0) {
        status = lex_only_keys(&pairs, filter_keys, 3);
        if (status != ST_OK) return status;
        kind = lex_value(&pairs, "kind");
        if (strcmp(kind, "menu") == 0) {
            status = lex_bounded(&pairs, "min", 0, 1000, &low);
            if (status == ST_OK) status = lex_bounded(&pairs, "max", 0, 1000, &high);
        } else if (strcmp(kind, "staff") == 0) {
            status = lex_bounded(&pairs, "min", 0, 100, &low);
            if (status == ST_OK) status = lex_bounded(&pairs, "max", 0, 100, &high);
        } else return ST_BAD_ARG;
        if (status != ST_OK) return status;
        return met_filter(game, kind, low, high, out, cap);
    }
    return ST_BAD_ARG;
}

int main(void) {
    Game game = dom_make_game(0, 0, false);
    char line[1024], out[512], command[TOKEN_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        StatusCode status;
        line[strcspn(line, "\r\n")] = '\0';
        status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (tokens.n == 0) continue;
        strcpy(command, tokens.items[0]);
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return 0;
        out[0] = '\0';
        status = strcmp(command, "REPORT") == 0
            ? main_report(&game, &tokens, out, sizeof(out))
            : ops_handle(&game, &tokens, true, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        else printf("ERR %s\n", st_code(status));
    }
    return 0;
}
