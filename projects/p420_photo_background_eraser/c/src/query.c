#include "app.h"

static Reply reply_make(int ok, const char *text) {
    Reply reply;
    reply.ok = ok;
    strncpy(reply.text, text, APP_TEXT - 1);
    reply.text[APP_TEXT - 1] = '\0';
    return reply;
}

static int kind_known(const char *kind) {
    static const char *kinds[4] = {"STATS", "BBOX", "HIST", "RANK"};
    int i = 0;
    while (i < 4) {
        if (strcmp(kind, kinds[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

static void upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

int query_bbox(const Canvas *canvas, int *minx, int *miny, int *maxx, int *maxy) {
    int left = -1;
    int top = -1;
    int right = -1;
    int bottom = -1;
    int y = 0;
    int x = 0;
    for (y = 0; y < canvas->h; y += 1) {
        for (x = 0; x < canvas->w; x += 1) {
            if (canvas_get(canvas, x, y) != 1) {
                continue;
            }
            if (left < 0 || x < left) {
                left = x;
            }
            if (top < 0) {
                top = y;
            }
            if (x > right) {
                right = x;
            }
            if (y > bottom) {
                bottom = y;
            }
        }
    }
    if (left < 0) {
        return 0;
    }
    *minx = left;
    *miny = top;
    *maxx = right;
    *maxy = bottom;
    return 1;
}

void bbox_line(const Canvas *canvas, char *out, size_t cap) {
    int minx = 0;
    int miny = 0;
    int maxx = 0;
    int maxy = 0;
    if (!query_bbox(canvas, &minx, &miny, &maxx, &maxy)) {
        snprintf(out, cap, "BBOX NONE");
        return;
    }
    snprintf(out, cap, "BBOX %d %d %d %d", minx, miny, maxx, maxy);
}

void hist_line(const Canvas *canvas, char *out, size_t cap) {
    int rows[APP_MAX_DIM];
    int count = 0;
    int i = 0;
    char piece[16];
    out[0] = '\0';
    count = row_counts(canvas, rows, APP_MAX_DIM);
    snprintf(piece, sizeof(piece), "HIST %d", count);
    text_append(out, cap, piece);
    for (i = 0; i < count; i += 1) {
        snprintf(piece, sizeof(piece), " %d", rows[i]);
        text_append(out, cap, piece);
    }
}

Reply op_query(Engine *engine, const ParsedLine *line) {
    char kind[16];
    char out[APP_TEXT];
    long long depth = 0;
    if (!engine->live) {
        return reply_make(0, "ERR NO_CANVAS");
    }
    upper_copy(line->words[1], kind, sizeof(kind));
    if (!kind_known(kind)) {
        return reply_make(0, "ERR BAD_QUERY");
    }
    if (strcmp(kind, "RANK") == 0) {
        if (line->nwords != 2) {
            return reply_make(0, "ERR BAD_ARGS");
        }
        if (!app_parse_int(line->words[2], &depth)) {
            return reply_make(0, "ERR BAD_ARGS");
        }
        if (!app_in_range(depth, 1, APP_MAX_TOP)) {
            return reply_make(0, "ERR RANGE");
        }
        rank_line(&engine->canvas, (int)depth, out, sizeof(out));
        return reply_make(1, out);
    }
    if (line->nwords != 1) {
        return reply_make(0, "ERR BAD_ARGS");
    }
    if (strcmp(kind, "STATS") == 0) {
        stats_line(&engine->canvas, out, sizeof(out));
        return reply_make(1, out);
    }
    if (strcmp(kind, "BBOX") == 0) {
        bbox_line(&engine->canvas, out, sizeof(out));
        return reply_make(1, out);
    }
    hist_line(&engine->canvas, out, sizeof(out));
    return reply_make(1, out);
}
