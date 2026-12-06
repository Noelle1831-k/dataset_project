#include "app.h"

static const long long SELF_HI = 100000;

static int compare_frames(const void *a, const void *b) {
    const Frame *left = (const Frame *)a;
    const Frame *right = (const Frame *)b;
    if (left->self_ms != right->self_ms) {
        if (left->self_ms > right->self_ms) {
            return -1;
        }
        return 1;
    }
    if (left->fid < right->fid) {
        return -1;
    }
    if (left->fid > right->fid) {
        return 1;
    }
    return 0;
}

int query_select(const Session *session, long long lo, long long hi, Frame *rows, int cap) {
    int found = 0;
    int i = 0;
    while (i < session->count) {
        const Frame *frame = &session->frames[i];
        if (frame->self_ms < lo) {
            i += 1;
            continue;
        }
        if (frame->self_ms > hi) {
            i += 1;
            continue;
        }
        if (found < cap) {
            rows[found] = *frame;
        }
        found += 1;
        i += 1;
    }
    int sorted = found < cap ? found : cap;
    qsort(rows, (size_t)sorted, sizeof(Frame), compare_frames);
    return sorted;
}

void query_format(const Frame *frame, char *out, int cap) {
    snprintf(out, (size_t)cap, "F %d %d %s %lld %lld %lld %lld", frame->fid, frame->pid,
             frame->name, frame->self_ms, frame->cpu_ms, frame->mem_kb, frame->io_ops);
}

void cmd_list(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    long long lo = 0;
    long long hi = 0;
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_bounds(tokens->items[2], tokens->items[3], 0, SELF_HI, &lo, &hi) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, sid);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    Frame *rows = (Frame *)malloc(sizeof(Frame) * (size_t)MAX_FRAMES);
    if (rows == NULL) {
        printf("ERR RANGE\n");
        return;
    }
    int count = query_select(session, lo, hi, rows, MAX_FRAMES);
    printf("LIST %d\n", count);
    int i = 0;
    while (i < count) {
        char line[256];
        query_format(&rows[i], line, 256);
        printf("%s\n", line);
        i += 1;
    }
    free(rows);
}
