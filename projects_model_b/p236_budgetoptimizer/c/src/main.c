#include "common.h"

static char g_output[P236_MAX_RESULTS][P236_MAX_LINE];

static void trim_line(char *text) {
    size_t length = strlen(text);
    size_t start = 0;
    while (start < length && isspace((unsigned char)text[start])) {
        start += 1;
    }
    size_t end = length;
    while (end > start && isspace((unsigned char)text[end - 1])) {
        end -= 1;
    }
    size_t kept = end - start;
    if (start > 0 && kept > 0) {
        memmove(text, text + start, kept);
    }
    text[kept] = '\0';
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[P236_MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        char tokens[P236_MAX_ARGS][P236_MAX_TOKEN];
        int ntokens = lex_tokenize(line, tokens, P236_MAX_ARGS);
        if (ntokens <= 0) {
            continue;
        }
        char verb[32];
        lex_upper_copy(tokens[0], verb, sizeof(verb));
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        LexCode err = LEX_OK;
        int produced = ops_dispatch(&engine, verb, &tokens[1], ntokens - 1, g_output,
                                    P236_MAX_RESULTS, &err);
        if (produced < 0) {
            printf("ERR %s\n", lex_code_text(err));
            continue;
        }
        for (int index = 0; index < produced; ++index) {
            fputs(g_output[index], stdout);
            fputc('\n', stdout);
        }
    }
    ops_free(&engine);
    return 0;
}
