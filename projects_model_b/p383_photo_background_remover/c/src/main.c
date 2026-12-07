/* Branch command router and stdin -> stdout session loop. */

#include "common.h"

static char *trim_line(char *line)
{
    char *start = line;
    char *end = NULL;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    if (*start == '\0') {
        return start;
    }
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return start;
}

static StatusCode cmd_inspect(OperationEngine *engine, char **tokens, int count, Output *out)
{
    char line[OUT_LINE_CAP];
    if (count != 2) {
        out_add(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    if (!lex_id_valid(tokens[1])) {
        out_add(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    Photo *photo = reg_find(engine->reg, tokens[1]);
    if (photo == NULL) {
        out_add(out, ERR_NO_PHOTO);
        return ST_NOT_FOUND;
    }
    met_render_inspect(photo, line, sizeof(line));
    out_add(out, line);
    return ST_OK;
}

static StatusCode cmd_filter(OperationEngine *engine, char **tokens, int count, Output *out)
{
    char key[16];
    char op[8];
    char listing[OUT_LINE_CAP];
    char line[OUT_LINE_CAP];
    int64_t value = 0;
    if (count != 4) {
        out_add(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    if (!srch_resolve_key(tokens[1], key) || !srch_resolve_op(tokens[2], op)) {
        out_add(out, ERR_BAD_FILTER);
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(tokens[3], &value)) {
        out_add(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    int hits = srch_filter(engine->reg, key, op, value, listing, sizeof(listing));
    snprintf(line, sizeof(line), "OK FILTER count=%d ids=%s", hits, listing);
    out_add(out, line);
    return ST_OK;
}

static StatusCode dispatch(OperationEngine *engine, char **tokens, int count, Output *out)
{
    char command[32];
    dom_upper_copy(tokens[0], command, sizeof(command));
    if (strcmp(command, "LOAD") == 0) {
        return ops_load(engine, tokens, count, out);
    }
    if (strcmp(command, "PAINT") == 0) {
        return ops_paint(engine, tokens, count, out);
    }
    if (strcmp(command, "MASK") == 0) {
        return ops_mask(engine, tokens, count, out);
    }
    if (strcmp(command, "APPLY") == 0) {
        return ops_apply(engine, tokens, count, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, tokens, count, out);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return cmd_inspect(engine, tokens, count, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return cmd_filter(engine, tokens, count, out);
    }
    out_add(out, ERR_SYNTAX);
    return ST_BAD_ARG;
}

int main(void)
{
    char raw[2048];
    char *tokens[LEX_MAX_TOKENS];
    Registry registry;
    OperationEngine engine;
    bool stop = false;
    reg_init(&registry);
    eng_init(&engine, &registry);
    while (!stop && fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = trim_line(raw);
        int count = 0;
        Output out;
        if (*line == '\0') {
            continue;
        }
        if (lex_tokenize(line, tokens, &count) != 0) {
            printf("%s\n", ERR_SYNTAX);
            continue;
        }
        char command[32];
        dom_upper_copy(tokens[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            stop = true;
            continue;
        }
        out_reset(&out);
        (void)dispatch(&engine, tokens, count, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    reg_free(&registry);
    return 0;
}
