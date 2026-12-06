#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core.h"

#define LINE_BUF 4096
#define OUT_BUF 8192

static int is_blank(const char *line) {
    for (size_t i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            return 0;
        }
    }
    return 1;
}

static int is_quit(const char *line) {
    char *tok[8];
    char scratch[256];
    if (strlen(line) >= sizeof(scratch)) {
        return 0;
    }
    int n = tokenize_line(line, scratch, tok, 8);
    if (n == 0) {
        return 0;
    }
    return strcmp(tok[0], "QUIT") == 0;
}

int main(void) {
    Engine eng;
    engine_init(&eng);
    char line[LINE_BUF];
    char out[OUT_BUF];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        if (is_quit(line)) {
            break;
        }
        engine_run(&eng, line, out, sizeof(out));
        if (out[0] != '\0') {
            fputs(out, stdout);
            fputc('\n', stdout);
        }
    }
    engine_free(&eng);
    return 0;
}
