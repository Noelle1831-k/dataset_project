#include "common.h"

static char *trim_line(char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text += 1;
    }
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[length - 1] = '\0';
        length -= 1;
    }
    return text;
}

static void dispatch(Engine *engine, const Line *line, Output *out) {
    if (strcmp(line->verb, "EXIT") == 0 || strcmp(line->verb, "QUIT") == 0) {
        if (line->nfields > 0) {
            out_error(out, "ARG", NULL);
        }
        out->stop = true;
        return;
    }
    if (strcmp(line->verb, "FIND") == 0) {
        srch_run_find(&engine->reg, line->fields, line->nfields, out);
        return;
    }
    if (strcmp(line->verb, "BOARD") == 0) {
        srch_run_board(&engine->reg, line->fields, line->nfields, out);
        return;
    }
    ops_handle(engine, line->verb, line->fields, line->nfields, out);
}

int main(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) {
        return 0;
    }
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *text = trim_line(raw);
        if (text[0] == '\0') {
            continue;
        }
        Line line = lex_line(text);
        Output out;
        out_init(&out);
        if (line.syntactic || line.verb[0] == '\0') {
            out_error(&out, "SYNTAX", NULL);
        } else {
            dispatch(engine, &line, &out);
        }
        for (int i = 0; i < out.count; i += 1) {
            fputs(out.lines[i], stdout);
            fputc('\n', stdout);
        }
        if (out.stop) {
            break;
        }
    }
    jrn_free(&engine->jrn);
    free(engine);
    return 0;
}
