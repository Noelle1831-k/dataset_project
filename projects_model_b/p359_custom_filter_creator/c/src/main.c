#include "common.h"

static bool app_read_command(FILE *stream, char *buffer, size_t size)
{
    size_t used = 0;
    int ch = 0;
    bool any = false;
    while ((ch = fgetc(stream)) != EOF && ch != '\n') {
        any = true;
        if (used + 1 < size) {
            buffer[used] = (char)ch;
            used++;
        }
    }
    buffer[used] = '\0';
    return any || ch != EOF;
}

static void app_copy_rest(const TokenList *list, TokenList *rest)
{
    rest->n = list->n - 1;
    for (int index = 1; index < list->n; index++) {
        snprintf(rest->tok[index - 1], MAX_TOKEN_LEN, "%s", list->tok[index]);
    }
}

static int app_route(Registry *reg, Journal *journal, TokenList *list, Outcome *out)
{
    char verb[MAX_TOKEN_LEN];
    snprintf(verb, sizeof(verb), "%s", list->tok[0]);
    lex_upper(verb);
    int rest_count = list->n - 1;

    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        if (rest_count > 0) {
            out->err = "BAD_KEY";
            return 0;
        }
        out->stop = 1;
        return 1;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (rest_count > 0) {
            out->err = "BAD_KEY";
            return 0;
        }
        met_summarise(reg, out);
        return 0;
    }

    TokenList rest;
    app_copy_rest(list, &rest);
    Fields fields;
    const char *err = lex_split_pairs(&rest, &fields);
    if (err != NULL) {
        out->err = err;
        return 0;
    }
    if (strcmp(verb, "FILTER") == 0) {
        srch_select(reg, &fields, out);
        return 0;
    }
    if (strcmp(verb, "RANK") == 0) {
        srch_rank(reg, &fields, out);
        return 0;
    }
    if (strcmp(verb, "CREATE") == 0) {
        ops_create(reg, journal, &fields, out);
        return 0;
    }
    if (strcmp(verb, "SET") == 0) {
        ops_set_param(reg, journal, &fields, out);
        return 0;
    }
    if (strcmp(verb, "APPLY") == 0) {
        ops_apply_pixel(reg, journal, &fields, out);
        return 0;
    }
    if (strcmp(verb, "INSPECT") == 0) {
        ops_inspect(reg, &fields, out);
        return 0;
    }
    if (strcmp(verb, "REMOVE") == 0) {
        ops_remove(reg, journal, &fields, out);
        return 0;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, &fields, out);
        return 0;
    }
    out->err = "UNKNOWN_CMD";
    return 0;
}

int main(void)
{
    Registry reg;
    Journal journal;
    char line[MAX_LINE_LEN];
    reg_init(&reg);
    jrn_init(&journal);
    while (app_read_command(stdin, line, sizeof(line))) {
        TokenList list;
        lex_tokenize(line, &list);
        if (list.n == 0) {
            continue;
        }
        Outcome out;
        memset(&out, 0, sizeof(out));
        out.err = NULL;
        int stop = app_route(&reg, &journal, &list, &out);
        if (out.err != NULL) {
            char text[MAX_LINE_LEN];
            met_format_error(out.err, text, sizeof(text));
            printf("%s\n", text);
        } else {
            for (int index = 0; index < out.n_lines; index++) {
                printf("%s\n", out.lines[index]);
            }
        }
        if (stop) {
            break;
        }
    }
    jrn_clear(&journal);
    return 0;
}
