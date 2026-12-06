#include "app.h"

static int compare_values(const void *a, const void *b) {
    const long long *left = (const long long *)a;
    const long long *right = (const long long *)b;
    if (*left < *right) {
        return -1;
    }
    if (*left > *right) {
        return 1;
    }
    return 0;
}

int analytics_values(const Session *session, long long *out, int cap) {
    int total = session->count;
    if (total > cap) {
        total = cap;
    }
    int i = 0;
    while (i < total) {
        out[i] = session->frames[i].self_ms;
        i += 1;
    }
    qsort(out, (size_t)total, sizeof(long long), compare_values);
    return total;
}

long long analytics_median(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    int index = (count - 1) / 2;
    return values[index];
}

HotSpot analytics_hot(const Session *session) {
    HotSpot spot;
    spot.fid = -1;
    spot.value = 0;
    spot.depth = 0;
    int i = 0;
    while (i < session->count) {
        const Frame *frame = &session->frames[i];
        long long value = store_inclusive(session, frame->fid);
        if (spot.fid == -1) {
            spot.fid = frame->fid;
            spot.value = value;
            spot.depth = store_depth(session, frame->fid);
            i += 1;
            continue;
        }
        if (value > spot.value) {
            spot.fid = frame->fid;
            spot.value = value;
            spot.depth = store_depth(session, frame->fid);
        }
        i += 1;
    }
    return spot;
}

void cmd_stats(World *world, const TokenList *tokens) {
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, tokens->items[1]);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    int count = store_frame_count(session);
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    long long total = 0;
    long long max_self = 0;
    int max_depth = 0;
    long long sum_mem = 0;
    long long sum_io = 0;
    int i = 0;
    while (i < count) {
        const Frame *frame = &session->frames[i];
        total += frame->self_ms;
        if (frame->self_ms > max_self) {
            max_self = frame->self_ms;
        }
        int depth = store_depth(session, frame->fid);
        if (depth > max_depth) {
            max_depth = depth;
        }
        sum_mem += frame->mem_kb;
        sum_io += frame->io_ops;
        i += 1;
    }
    long long mean = total / (long long)count;
    long long values[MAX_FRAMES];
    int value_count = analytics_values(session, values, MAX_FRAMES);
    long long median = analytics_median(values, value_count);
    printf("STATS %d %lld %lld %lld %lld %d %lld %lld\n", count, total, mean, median,
           max_self, max_depth, sum_mem, sum_io);
}

void cmd_hot(World *world, const TokenList *tokens) {
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, tokens->items[1]);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    HotSpot spot = analytics_hot(session);
    printf("HOT %d %lld %d\n", spot.fid, spot.value, spot.depth);
}
