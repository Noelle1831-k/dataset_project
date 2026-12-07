#include "common.h"

static void print_error(FILE *output, StatusCode status) {
    fprintf(output, "ERR %s\n", lex_status_code(status));
}

static StatusCode route(OperationEngine *engine, const Lexed *lexed,
                        const Args *args, FILE *output) {
    char line[MAX_FIELD];
    if (strcmp(lexed->command, "REGISTER") == 0) {
        StatusCode status = ops_register(engine, args, line, sizeof(line));
        fprintf(output, "%s\n", line);
        return status;
    }
    if (strcmp(lexed->command, "UPDATE") == 0) {
        StatusCode status = ops_update(engine, args, line, sizeof(line));
        fprintf(output, "%s\n", line);
        return status;
    }
    if (strcmp(lexed->command, "REMOVE") == 0) {
        StatusCode status = ops_remove(engine, args, line, sizeof(line));
        fprintf(output, "%s\n", line);
        return status;
    }
    if (strcmp(lexed->command, "ROLLBACK") == 0) {
        StatusCode status = ops_rollback(engine, args, line, sizeof(line));
        fprintf(output, "%s\n", line);
        return status;
    }
    if (strcmp(lexed->command, "FILTER") == 0) {
        return srch_filter(&engine->registry, args, output);
    }
    if (strcmp(lexed->command, "RANK") == 0) {
        return srch_rank(&engine->registry, args, output);
    }
    if (strcmp(lexed->command, "REPORT") == 0) {
        for (int index = 0; index < args->count; index++) {
            if (strcmp(args->keys[index], "id") != 0) return ST_SYNTAX;
        }
        const char *id_text = args_get(args, "id");
        if (id_text == NULL) return ST_BAD_ARG;
        char ident[MAX_ID];
        if (lex_decode_id(id_text, ident) != ST_OK) return ST_BAD_ARG;
        Dataset *dataset = reg_find(&engine->registry, ident);
        if (dataset == NULL) return ST_NOT_FOUND;
        Stats stats;
        met_compute(dataset, &stats);
        met_print_report(output, dataset, &stats);
        return ST_OK;
    }
    return ST_SYNTAX;
}

StatusCode run_stream(FILE *input, FILE *output) {
    OperationEngine engine;
    ops_init(&engine);
    char raw[1024];
    while (fgets(raw, sizeof(raw), input) != NULL) {
        raw[strcspn(raw, "\r\n")] = '\0';
        size_t length = strlen(raw);
        size_t start = 0;
        while (start < length && isspace((unsigned char)raw[start])) start++;
        if (start == length) continue;
        Lexed lexed;
        StatusCode status = lex_line(raw, &lexed);
        if (status != ST_OK) {
            print_error(output, status);
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 || strcmp(lexed.command, "QUIT") == 0) {
            if (lexed.field_count > 0) fprintf(output, "ERR SYNTAX\n");
            return ST_OK;
        }
        Args args;
        status = lex_parse_pairs(&lexed, &args);
        if (status != ST_OK) {
            print_error(output, status);
            continue;
        }
        status = route(&engine, &lexed, &args, output);
        bool mutation = strcmp(lexed.command, "REGISTER") == 0 ||
                        strcmp(lexed.command, "UPDATE") == 0 ||
                        strcmp(lexed.command, "REMOVE") == 0 ||
                        strcmp(lexed.command, "ROLLBACK") == 0;
        if (status != ST_OK && !mutation) print_error(output, status);
    }
    return ST_OK;
}

int main(void) {
    return (int)run_stream(stdin, stdout);
}
