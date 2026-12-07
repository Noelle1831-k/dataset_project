#include "common.h"

static void run_inspect(Registry *registry, const Parsed *parsed) {
    const char *keys[] = {"id"};
    const char *id, *cat, *state;
    char cat_value[NAME_LEN + 1] = "";
    char state_value[NAME_LEN + 1] = "";
    char out[OUT_LEN];
    Piece *found[MAX_PIECES];
    Piece *piece;
    int i, count;
    if (parsed->argc == 0) {
        met_summary(registry, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (lex_exact(parsed, keys, 1)) {
        id = lex_get(parsed, "id");
        if (!lex_name(id)) { printf("ERR ARG\n"); return; }
        piece = reg_find(registry, id);
        if (piece == NULL) { printf("ERR NOT_FOUND\n"); return; }
        met_piece_line(piece, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    for (i = 0; i < parsed->argc; ++i) {
        if (strcmp(parsed->args[i].key, "cat") != 0 && strcmp(parsed->args[i].key, "state") != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
    }
    cat = lex_get(parsed, "cat");
    state = lex_get(parsed, "state");
    if (cat != NULL) {
        if (!lex_name(cat)) { printf("ERR ARG\n"); return; }
        strcpy(cat_value, cat);
    }
    if (state != NULL) {
        if (!srch_state_allowed(state)) { printf("ERR ARG\n"); return; }
        strcpy(state_value, state);
    }
    count = srch_filter(registry, cat_value, state_value, found, MAX_PIECES);
    if (count == 0) { printf("NONE\n"); return; }
    for (i = 0; i < count; ++i) {
        met_piece_line(found[i], out, sizeof(out));
        printf("%s\n", out);
    }
}

static void run_leaderboard(Registry *registry, const Parsed *parsed) {
    const char *keys[] = {"n"};
    char out[OUT_LEN];
    Row rows[MAX_PIECES];
    int i, limit = 0, count;
    if (!lex_exact(parsed, keys, 1)) { printf("ERR SYNTAX\n"); return; }
    if (!lex_int(lex_get(parsed, "n"), 1, 100, &limit)) { printf("ERR ARG\n"); return; }
    if (registry->count == 0) { printf("ERR EMPTY\n"); return; }
    count = srch_leaderboard(registry, limit, rows, MAX_PIECES);
    for (i = 0; i < count; ++i) {
        met_rank_line(i + 1, &rows[i], out, sizeof(out));
        printf("%s\n", out);
    }
}

int main(void) {
    char line[LINE_LEN];
    char out[OUT_LEN];
    Parsed parsed;
    Registry registry;
    Journal journal;
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t i = 0;
        while (line[i] != '\0' && isspace((unsigned char)line[i])) i++;
        if (line[i] == '\0') continue;
        if (!lex_parse(line, &parsed)) { printf("ERR SYNTAX\n"); continue; }
        if (strcmp(parsed.cmd, "EXIT") == 0 || strcmp(parsed.cmd, "QUIT") == 0) break;
        if (ops_handle(&parsed, &registry, &journal, out, sizeof(out))) printf("%s\n", out);
        else if (strcmp(parsed.cmd, "INSPECT") == 0) run_inspect(&registry, &parsed);
        else if (strcmp(parsed.cmd, "LEADERBOARD") == 0) run_leaderboard(&registry, &parsed);
        else printf("ERR SYNTAX\n");
    }
    return 0;
}
