#include "common.h"

void lines_init(Lines *lines) {
    lines->rows = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

void lines_push(Lines *lines, const char *text) {
    char *copy = NULL;
    char **grown = NULL;
    int capacity = 0;
    size_t length = strlen(text);
    if (lines->count >= lines->capacity) {
        capacity = lines->capacity == 0 ? 8 : lines->capacity * 2;
        grown = (char **)realloc(lines->rows, sizeof(char *) * (size_t)capacity);
        if (grown == NULL) {
            return;
        }
        lines->rows = grown;
        lines->capacity = capacity;
    }
    copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, text, length + 1);
    lines->rows[lines->count] = copy;
    lines->count += 1;
}

void lines_free(Lines *lines) {
    int index = 0;
    for (index = 0; index < lines->count; index += 1) {
        free(lines->rows[index]);
    }
    free(lines->rows);
    lines->rows = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

static void push_error(Lines *lines, const char *code) {
    char buf[64];
    snprintf(buf, sizeof(buf), "ERR %s", code);
    lines_push(lines, buf);
}

static void handle_request(Engine *engine, const Request *req, Lines *lines, int *stop) {
    const char *err = NULL;
    ValueSet values;
    *stop = 0;
    if (strcmp(req->verb, "EXIT") == 0 || strcmp(req->verb, "QUIT") == 0) {
        *stop = 1;
        return;
    }
    if (ops_is_mutation(req->verb)) {
        ops_apply(engine, req, lines);
        return;
    }
    if (strcmp(req->verb, "FILTER") == 0) {
        if (!lex_decode_request(req, ops_filter_schema(), NULL, 0, &values, &err)) {
            push_error(lines, err);
            return;
        }
        srch_filter(&engine->registry, &values, lines);
        return;
    }
    if (strcmp(req->verb, "RANK") == 0) {
        if (!lex_decode_request(req, ops_rank_schema(), NULL, 0, &values, &err)) {
            push_error(lines, err);
            return;
        }
        srch_rank(&engine->registry, &values, lines);
        return;
    }
    if (strcmp(req->verb, "INSPECT") == 0) {
        static const char *const required_id[1] = {"id"};
        if (!lex_decode_request(req, ops_id_schema(), required_id, 1, &values, &err)) {
            push_error(lines, err);
            return;
        }
        met_inspect(&engine->registry, val_text(&values, "id"), lines);
        return;
    }
    if (strcmp(req->verb, "REPORT") == 0) {
        if (req->field_count != 0) {
            push_error(lines, "BAD_KEY");
            return;
        }
        met_report(&engine->registry, lines);
        return;
    }
    push_error(lines, "UNKNOWN_CMD");
}

int app_run(FILE *in, FILE *out) {
    Engine engine;
    char raw[MAX_LINE_LEN + 2];
    ops_init(&engine);
    while (fgets(raw, (int)sizeof(raw), in) != NULL) {
        size_t length = strlen(raw);
        Request req;
        Lines lines;
        const char *err = NULL;
        int stop = 0;
        if (length > 0 && raw[length - 1] == '\n') {
            raw[length - 1] = '\0';
        } else if (!feof(in)) {
            int ch = 0;
            while ((ch = fgetc(in)) != EOF && ch != '\n') {
                continue;
            }
            fputs("ERR BAD_SYNTAX\n", out);
            continue;
        }
        if (lex_blank(raw)) {
            continue;
        }
        lines_init(&lines);
        if (!lex_tokenize(raw, &req, &err)) {
            push_error(&lines, err);
        } else {
            handle_request(&engine, &req, &lines, &stop);
        }
        {
            int index = 0;
            for (index = 0; index < lines.count; index += 1) {
                fputs(lines.rows[index], out);
                fputc('\n', out);
            }
        }
        lines_free(&lines);
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}

int main(void) {
    return app_run(stdin, stdout);
}
