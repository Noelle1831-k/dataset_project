#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core.h"
#include "types.h"

#define LINE_CAP 4096
#define OUT_CAP 65536

static char line_buf[LINE_CAP];
static char out_buf[OUT_CAP];

int main(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    if (store == NULL) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }
    store_init(store);
    int eof_flag = 0;
    while (!eof_flag) {
        read_line(line_buf, LINE_CAP, &eof_flag);
        const char *p = line_buf;
        while (*p == ' ' || *p == '\t') {
            p += 1;
        }
        if (*p == '\0') {
            continue;
        }
        if (strcmp(p, "QUIT") == 0) {
            break;
        }
        if (run_line(store, p, out_buf, OUT_CAP)) {
            printf("%s\n", out_buf);
        }
    }
    free(store);
    return 0;
}
