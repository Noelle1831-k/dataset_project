#include "common.h"

static StatusCode dispatch(OperationEngine *engine, char **tokens, int count, Output *out,
                           bool *stop)
{
    const char *head = tokens[0];
    StatusCode status = lex_check_arity(head, count);
    if (status != ST_OK) {
        return status;
    }
    *stop = false;
    if (strcmp(head, "EXIT") == 0 || strcmp(head, "QUIT") == 0) {
        out_push(out, "BYE");
        *stop = true;
        return ST_OK;
    }
    if (strcmp(head, "INIT") == 0) {
        return ops_init(engine, tokens, count, out);
    }
    if (strcmp(head, "REGISTER") == 0) {
        return ops_register(engine, tokens, count, out);
    }
    if (strcmp(head, "RUN") == 0) {
        return ops_run(engine, tokens, count, out);
    }
    if (strcmp(head, "TUNE") == 0) {
        return ops_tune(engine, tokens, count, out);
    }
    if (strcmp(head, "INSPECT") == 0) {
        return ops_inspect(engine, tokens, count, out);
    }
    if (strcmp(head, "FILTER") == 0) {
        int64_t floor = 0;
        status = lex_parse_unsigned(tokens[1], 0, 2000000000, &floor);
        if (status != ST_OK) {
            return status;
        }
        if (strcmp(tokens[2], "ALL") != 0 && !dom_is_class(tokens[2])) {
            return ST_BAD_ARG;
        }
        srch_filter(engine->registry, floor, tokens[2], out);
        return ST_OK;
    }
    if (strcmp(head, "LEADERBOARD") == 0) {
        int64_t top_k = 0;
        status = lex_parse_unsigned(tokens[1], 1, 64, &top_k);
        if (status != ST_OK) {
            return status;
        }
        srch_leaderboard(engine->registry, top_k, out);
        return ST_OK;
    }
    if (strcmp(head, "STATS") == 0) {
        char line[OUT_LINE_MAX];
        met_render_stats(engine->registry, line, sizeof(line));
        out_push(out, line);
        return ST_OK;
    }
    if (strcmp(head, "ROLLBACK") == 0) {
        return ops_rollback(engine, tokens, count, out);
    }
    out_push(out, "ERR SYNTAX");
    return ST_OK;
}

static void trim_line(char *line)
{
    char *start = line;
    char *end = NULL;
    size_t length = 0;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    length = strlen(start);
    end = start + length;
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    if (start != line) {
        memmove(line, start, strlen(start) + 1);
    }
}

int main(void)
{
    Registry *registry = (Registry *)calloc(1, sizeof(Registry));
    JournalLog *journal = (JournalLog *)calloc(1, sizeof(JournalLog));
    OperationEngine engine;
    char line[8192];
    if (registry == NULL || journal == NULL) {
        free(registry);
        free(journal);
        return 1;
    }
    reg_init(registry);
    jrn_init(journal);
    engine.registry = registry;
    engine.journal = journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_LIMIT];
        int count = 0;
        Output out;
        bool stop = false;
        StatusCode status = ST_OK;
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        count = lex_split(line, tokens, TOKEN_LIMIT);
        out_reset(&out);
        if (count > TOKEN_LIMIT) {
            status = ST_SYNTAX;
        } else {
            status = dispatch(&engine, tokens, count, &out, &stop);
        }
        if (status != ST_OK) {
            char message[OUT_LINE_MAX];
            snprintf(message, sizeof(message), "ERR %s", lex_status_code(status));
            out_push(&out, message);
        }
        for (int index = 0; index < out.count; index++) {
            printf("%s\n", out.lines[index]);
        }
        if (stop) {
            break;
        }
    }
    free(registry);
    free(journal);
    return 0;
}
