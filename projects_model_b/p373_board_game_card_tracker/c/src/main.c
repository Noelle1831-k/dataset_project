#include "common.h"

bool lines_init(Lines *lines) {
    lines->cap = 8;
    lines->len = 0;
    lines->items = (char **)calloc(lines->cap, sizeof(char *));
    return lines->items != NULL;
}

bool lines_add(Lines *lines, const char *text) {
    if (lines->len == lines->cap) {
        size_t next = lines->cap * 2;
        char **grown = (char **)realloc(lines->items, next * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        lines->items = grown;
        lines->cap = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, text, length + 1);
    lines->items[lines->len++] = copy;
    return true;
}

void lines_free(Lines *lines) {
    for (size_t index = 0; index < lines->len; index++) {
        free(lines->items[index]);
    }
    free(lines->items);
    lines->items = NULL;
    lines->len = 0;
    lines->cap = 0;
}

StatusCode route(OperationEngine *engine, const TokenList *tokens,
                 Lines *lines, bool *stop) {
    char command[TOKEN_TEXT];
    strcpy(command, tokens->items[0]);
    lex_upper(command);
    *stop = false;
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, tokens, 1, lines);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(engine, tokens, 1, lines);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, tokens, 1, lines);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, tokens, 1, lines);
    }
    if (strcmp(command, "SEARCH") == 0) {
        SearchQuery query;
        StatusCode status = lex_query(tokens, 1, &query);
        return status == ST_OK ? srch_run(engine->registry, &query, lines) : status;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) {
            return ST_SYNTAX;
        }
        return met_report(engine->registry, engine->tick, lines);
    }
    return ST_UNKNOWN;
}

int app_run(FILE *input, FILE *output) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    if (reg_init(&registry) != ST_OK) {
        fprintf(output, "ERR STATE\n");
        return 0;
    }
    if (jrn_init(&journal) != ST_OK) {
        reg_free(&registry);
        fprintf(output, "ERR STATE\n");
        return 0;
    }
    ops_init(&engine, &registry, &journal);
    char line[4096];
    while (fgets(line, sizeof(line), input) != NULL) {
        TokenList tokens;
        StatusCode split = lex_split(line, &tokens);
        if (split == ST_OK && tokens.count == 0) {
            continue;
        }
        Lines response;
        if (!lines_init(&response)) {
            fprintf(output, "ERR STATE\n");
            break;
        }
        bool stop = false;
        StatusCode status = split;
        if (status == ST_OK) {
            status = route(&engine, &tokens, &response, &stop);
        }
        if (status != ST_OK) {
            fprintf(output, "ERR %s\n", lex_code(status));
        } else {
            for (size_t index = 0; index < response.len; index++) {
                fprintf(output, "%s\n", response.items[index]);
            }
        }
        lines_free(&response);
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}

int main(void) {
    return app_run(stdin, stdout);
}
