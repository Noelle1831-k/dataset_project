#include "common.h"

static void set_error(Output *out, const char *code) {
    out_add(out, code);
}

static int run_command(const TokenList *tokens, OperationEngine *engine, Output *out, bool *stop) {
    char command[32];
    snprintf(command, sizeof(command), "%s", tokens->tokens[0]);
    for (size_t index = 0; command[index] != '\0'; index += 1) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            set_error(out, "ERR SYNTAX");
        } else {
            *stop = true;
        }
        return 1;
    }
    const char *error = NULL;
    if (strcmp(command, "DEFINE") == 0) {
        if (tokens->count != 5) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        char id[17];
        char root = '\0';
        QualityCode quality = QUAL_MAJ;
        int beats = 0;
        if (!lex_id(tokens->tokens[1], id, &error) || !lex_root(tokens->tokens[2], &root, &error) ||
            !lex_quality(tokens->tokens[3], &quality, &error) ||
            !lex_beats(tokens->tokens[4], &beats, &error)) {
            set_error(out, error);
            return 0;
        }
        if (ops_define(engine, id, root, quality, beats, out, &error) != ST_OK) {
            set_error(out, error);
        }
    } else if (strcmp(command, "UPDATE") == 0) {
        if (tokens->count != 4) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        char id[17];
        char field[16];
        if (!lex_id(tokens->tokens[1], id, &error)) {
            set_error(out, error);
            return 0;
        }
        snprintf(field, sizeof(field), "%s", tokens->tokens[2]);
        for (size_t index = 0; field[index] != '\0'; index += 1) {
            field[index] = (char)tolower((unsigned char)field[index]);
        }
        if (ops_update(engine, id, field, tokens->tokens[3], out, &error) != ST_OK) {
            set_error(out, error);
        }
    } else if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count != 2) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        char id[17];
        if (!lex_id(tokens->tokens[1], id, &error)) {
            set_error(out, error);
            return 0;
        }
        if (ops_remove(engine, id, out, &error) != ST_OK) {
            set_error(out, error);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        if (tokens->count != 2) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        int steps = 0;
        if (!lex_integer(tokens->tokens[1], 1, 1000, "ERR BAD_VALUE", &steps)) {
            set_error(out, "ERR BAD_VALUE");
            return 0;
        }
        if (ops_rollback(engine, steps, out, &error) != ST_OK) {
            set_error(out, error);
        }
    } else if (strcmp(command, "FILTER") == 0) {
        Filter filter;
        if (!lex_filter(tokens, 1, &filter, &error)) {
            set_error(out, error);
            return 0;
        }
        srch_render(&engine->registry, &filter, out);
    } else if (strcmp(command, "SUGGEST") == 0) {
        if (tokens->count != 2) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        char id[17];
        if (!lex_id(tokens->tokens[1], id, &error)) {
            set_error(out, error);
            return 0;
        }
        if (ops_suggest(engine, id, out, &error) != ST_OK) {
            set_error(out, error);
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) {
            set_error(out, "ERR SYNTAX");
            return 0;
        }
        MetricRow rows[MAX_CHORDS];
        int count = 0;
        met_build_rows(&engine->registry, rows, &count);
        met_render(rows, count, out);
    } else {
        set_error(out, "ERR UNKNOWN_COMMAND");
    }
    return 1;
}

int main(void) {
    OperationEngine engine;
    if (ops_init(&engine) != ST_OK) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    char line[1024];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!lex_tokenize(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        Output out;
        out_init(&out);
        run_command(&tokens, &engine, &out, &stop);
        for (int index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
