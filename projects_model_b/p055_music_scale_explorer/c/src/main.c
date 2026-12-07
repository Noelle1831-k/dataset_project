#include "common.h"

#define INPUT_LINE_MAX 4096

static char *trim_line(char *text) {
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)*(end - 1))) {
        end--;
    }
    *end = '\0';
    return start;
}

static bool is_stop_command(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

int main(void) {
    char buffer[INPUT_LINE_MAX];
    ops_init();
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                continue;
            }
            printf("ERR ARG\n");
            continue;
        }
        char *line = trim_line(buffer);
        if (*line == '\0') {
            continue;
        }
        TokenList tokens;
        lex_tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        const char *command = tokens.tokens[0];
        if (is_stop_command(command)) {
            if (tokens.count > 1) {
                printf("ERR ARG\n");
                continue;
            }
            return 0;
        }
        Output out;
        StatusCode status = ops_execute(command, &tokens, &out);
        if (status == ST_OK) {
            for (int index = 0; index < out.count; index++) {
                printf("%s\n", out.lines[index]);
            }
        } else {
            printf("ERR %s\n", lex_status_code(status));
        }
    }
    return 0;
}
