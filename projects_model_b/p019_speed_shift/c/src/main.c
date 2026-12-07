#include "common.h"

static void upper_in_place(char *text)
{
    char *cursor = text;

    while (*cursor != '\0') {
        *cursor = (char)toupper((unsigned char)*cursor);
        cursor++;
    }
}

static StatusCode handle_filter(Registry *reg, char **tokens, int ntok, Lines *out)
{
    int64_t min_top = 0;
    int64_t min_grip = 0;

    if (ntok != 3) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    if (!lex_decode_bounded(tokens[1], 0, 400, &min_top) ||
        !lex_decode_bounded(tokens[2], 0, 100, &min_grip)) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    srch_render_filter(reg, min_top, min_grip, out);
    return ST_OK;
}

static StatusCode handle_board(Registry *reg, char **tokens, int ntok, Lines *out)
{
    Race *race;
    int64_t limit = -1;

    if (ntok != 2 && ntok != 3) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    race = reg_find_race(reg, tokens[1]);
    if (race == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (ntok == 3 && !lex_decode_bounded(tokens[2], 1, 64, &limit)) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    srch_render_board(race, limit, out);
    return ST_OK;
}

static StatusCode handle_stats(Registry *reg, char **tokens, int ntok, Lines *out)
{
    Race *race;

    if (ntok != 2) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    race = reg_find_race(reg, tokens[1]);
    met_render_stats(race, out);
    return race == NULL ? ST_NOT_FOUND : ST_OK;
}

StatusCode cli_dispatch(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out)
{
    const char *verb = tokens[0];

    if (strcmp(verb, "REGISTER") == 0) {
        return ops_register(reg, tokens, ntok, out);
    }
    if (strcmp(verb, "RACE") == 0) {
        return ops_race(reg, tokens, ntok, out);
    }
    if (strcmp(verb, "SHIFT") == 0) {
        return ops_shift(reg, jrn, tokens, ntok, out);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return ops_rollback(reg, jrn, tokens, ntok, out);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return handle_filter(reg, tokens, ntok, out);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return handle_board(reg, tokens, ntok, out);
    }
    if (strcmp(verb, "STATS") == 0) {
        return handle_stats(reg, tokens, ntok, out);
    }
    err_add(out, "ERR BAD_SYNTAX");
    return ST_BAD_ARG;
}

int cli_run(void)
{
    char buffer[1024];
    char *tokens[MAX_TOKENS];
    Registry reg;
    Journal jrn;
    Lines out;
    int index;

    reg_init(&reg);
    jrn_init(&jrn);
    lines_reset(&out);
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        int ntok = lex_tokenize(buffer, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        upper_in_place(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0 ||
            strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        lines_reset(&out);
        cli_dispatch(&reg, &jrn, tokens, ntok, &out);
        for (index = 0; index < out.count; index++) {
            printf("%s\n", out.rows[index]);
        }
    }
    fflush(stdout);
    return 0;
}

int main(void)
{
    return cli_run();
}
