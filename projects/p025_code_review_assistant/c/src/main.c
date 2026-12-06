#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_all_stdin(void) {
    size_t cap = 1 << 16;
    size_t len = 0;
    char *buf = (char *)malloc(cap);
    if (buf == NULL) {
        return NULL;
    }
    while (1) {
        if (len + 4096 >= cap) {
            size_t next = cap * 2;
            char *grown = (char *)realloc(buf, next);
            if (grown == NULL) {
                free(buf);
                return NULL;
            }
            buf = grown;
            cap = next;
        }
        size_t got = fread(buf + len, 1, cap - len - 1, stdin);
        if (got == 0) {
            break;
        }
        len += got;
    }
    buf[len] = '\0';
    return buf;
}

int main(void) {
    char *data = read_all_stdin();
    if (data == NULL) {
        return 0;
    }
    Engine engine;
    engine_init(&engine);
    char *cursor = data;
    while (cursor != NULL && *cursor != '\0') {
        char *nl = strchr(cursor, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        size_t span = strlen(cursor);
        if (span > 0 && cursor[span - 1] == '\r') {
            cursor[span - 1] = '\0';
        }
        if (!is_blank(cursor)) {
            const char *p = cursor;
            while (*p == ' ' || *p == '\t') {
                p++;
            }
            char first[8];
            int i = 0;
        while (p[i] != '\0' && p[i] != ' ' && p[i] != '\t' && i < 7) {
            char ch = p[i];
            first[i] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 32) : ch;
            i++;
        }
            first[i] = '\0';
            if (strcmp(first, "QUIT") == 0) {
                break;
            }
            int code = handle_line(&engine, cursor);
            if (code != ERR_NONE) {
                printf("ERR %s\n", error_name(code));
            }
        }
        if (nl == NULL) {
            break;
        }
        cursor = nl + 1;
    }
    engine_free(&engine);
    free(data);
    return 0;
}
