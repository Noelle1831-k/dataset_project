#include "app.h"

void history_push(Buffer *b) {
    Snapshot *snap = NULL;
    if (b->stack_count >= MAX_HISTORY) {
        lines_free(&b->stack[0].lines);
        for (int i = 1; i < MAX_HISTORY; i += 1) {
            b->stack[i - 1] = b->stack[i];
        }
        b->stack_count -= 1;
    }
    snap = &b->stack[b->stack_count];
    lines_copy(&snap->lines, &b->lines);
    snap->rev = b->rev;
    b->stack_count += 1;
}

int undo_buffer(Engine *e, const char *bid, long long n, char *code,
                long long *rev, long long *count) {
    Buffer *b = get_buffer(e, bid);
    long long step = 0;
    if (b == NULL) {
        strcpy(code, "NO_BUF");
        return 0;
    }
    if (n < 1 || n > MAX_HISTORY) {
        strcpy(code, "RANGE");
        return 0;
    }
    if (n > (long long)b->stack_count) {
        strcpy(code, "NO_HISTORY");
        return 0;
    }
    while (step < n) {
        Snapshot *snap = &b->stack[b->stack_count - 1];
        lines_free(&b->lines);
        b->lines = snap->lines;
        b->rev = snap->rev;
        lines_init(&snap->lines);
        b->stack_count -= 1;
        step += 1;
    }
    *rev = b->rev;
    *count = (long long)b->lines.count;
    code[0] = '\0';
    return 1;
}
