#include "app.h"

static bool is_op(const char *op) {
    return strcmp(op, "TINT") == 0 || strcmp(op, "SCALE") == 0 ||
           strcmp(op, "CONTRAST") == 0 || strcmp(op, "INVERT") == 0 ||
           strcmp(op, "GRAY") == 0 || strcmp(op, "DUOTONE") == 0 ||
           strcmp(op, "CHAIN") == 0;
}

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_def(Store *st, char *args[], int na) {
    char fid[MAX_ID];
    char r1[MAX_ID] = "";
    char r2[MAX_ID] = "";
    int a = 0;
    int b = 0;
    int c = 0;
    if (na < 2) {
        fail("SYNTAX");
        return;
    }
    if (!parse_ident(args[0], fid)) {
        fail("SYNTAX");
        return;
    }
    const char *op = args[1];
    if (!is_op(op)) {
        fail("SYNTAX");
        return;
    }
    if (store_find_filter(st, fid) != NULL) {
        fail("EXISTS");
        return;
    }
    if (strcmp(op, "TINT") == 0) {
        if (na != 5) {
            fail("SYNTAX");
            return;
        }
        if (!parse_int(args[2], -255, 255, &a) || !parse_int(args[3], -255, 255, &b) ||
            !parse_int(args[4], -255, 255, &c)) {
            fail("ARG");
            return;
        }
    } else if (strcmp(op, "SCALE") == 0) {
        if (na != 5) {
            fail("SYNTAX");
            return;
        }
        if (!parse_int(args[2], 0, 20000, &a) || !parse_int(args[3], 0, 20000, &b) ||
            !parse_int(args[4], 0, 20000, &c)) {
            fail("ARG");
            return;
        }
    } else if (strcmp(op, "CONTRAST") == 0) {
        if (na != 3) {
            fail("SYNTAX");
            return;
        }
        if (!parse_int(args[2], 0, 20000, &a)) {
            fail("ARG");
            return;
        }
    } else if (strcmp(op, "DUOTONE") == 0) {
        if (na != 4) {
            fail("SYNTAX");
            return;
        }
        if (!parse_int(args[2], 0, 255, &a) || !parse_int(args[3], 0, 255, &b)) {
            fail("ARG");
            return;
        }
    } else if (strcmp(op, "CHAIN") == 0) {
        if (na != 4) {
            fail("SYNTAX");
            return;
        }
        if (!parse_ident(args[2], r1) || !parse_ident(args[3], r2)) {
            fail("SYNTAX");
            return;
        }
        if (store_find_filter(st, r1) == NULL || store_find_filter(st, r2) == NULL) {
            fail("NO_FILTER");
            return;
        }
    } else if (na != 2) {
        fail("SYNTAX");
        return;
    }
    if (st->nf >= MAX_FILTERS) {
        fail("LIMIT");
        return;
    }
    Filter *filt = store_add_filter(st, fid, op);
    filt->a = a;
    filt->b = b;
    filt->c = c;
    strcpy(filt->r1, r1);
    strcpy(filt->r2, r2);
    printf("OK DEF %s %s\n", fid, op);
}

void cmd_load(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    int w = 0;
    int h = 0;
    int seed = 0;
    if (na != 4) {
        fail("SYNTAX");
        return;
    }
    if (!parse_ident(args[0], iid)) {
        fail("SYNTAX");
        return;
    }
    if (store_find_image(st, iid) != NULL) {
        fail("EXISTS");
        return;
    }
    if (!parse_int(args[1], 1, 32, &w) || !parse_int(args[2], 1, 32, &h) ||
        !parse_int(args[3], 0, 2147483647, &seed)) {
        fail("ARG");
        return;
    }
    if (w * h > MAX_PIXELS) {
        fail("ARG");
        return;
    }
    if (st->ni >= MAX_IMAGES) {
        fail("LIMIT");
        return;
    }
    Image *img = store_add_image(st, iid, w, h, seed);
    if (img == NULL) {
        fail("LIMIT");
        return;
    }
    printf("OK LOAD %s %d %d px=%d\n", iid, w, h, img->n);
}

void cmd_apply(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    char fid[MAX_ID];
    int bp = 0;
    if (na != 3) {
        fail("SYNTAX");
        return;
    }
    if (!parse_ident(args[0], iid) || !parse_ident(args[1], fid)) {
        fail("SYNTAX");
        return;
    }
    Image *img = store_find_image(st, iid);
    if (img == NULL) {
        fail("NO_IMG");
        return;
    }
    Filter *filt = store_find_filter(st, fid);
    if (filt == NULL) {
        fail("NO_FILTER");
        return;
    }
    if (!parse_int(args[2], 0, 10000, &bp)) {
        fail("ARG");
        return;
    }
    if (!history_can_push(img)) {
        fail("HIST_FULL");
        return;
    }
    history_push(img);
    unsigned char *next = (unsigned char *)malloc((size_t)(img->n * 3));
    if (next == NULL) {
        fail("LIMIT");
        return;
    }
    apply_buffer(st, img, filt, bp, next);
    free(img->px);
    img->px = next;
    img->rev += 1;
    printf("OK APPLY %s %s bp=%d rev=%d\n", iid, fid, bp, img->rev);
}

void cmd_mix(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    char fa[MAX_ID];
    char fb[MAX_ID];
    int t = 0;
    if (na != 4) {
        fail("SYNTAX");
        return;
    }
    if (!parse_ident(args[0], iid) || !parse_ident(args[1], fa) ||
        !parse_ident(args[2], fb)) {
        fail("SYNTAX");
        return;
    }
    Image *img = store_find_image(st, iid);
    if (img == NULL) {
        fail("NO_IMG");
        return;
    }
    Filter *left = store_find_filter(st, fa);
    Filter *right = store_find_filter(st, fb);
    if (left == NULL || right == NULL) {
        fail("NO_FILTER");
        return;
    }
    if (!parse_int(args[3], 0, 10000, &t)) {
        fail("ARG");
        return;
    }
    if (!history_can_push(img)) {
        fail("HIST_FULL");
        return;
    }
    history_push(img);
    unsigned char *next = (unsigned char *)malloc((size_t)(img->n * 3));
    if (next == NULL) {
        fail("LIMIT");
        return;
    }
    mix_buffer(st, img, left, right, t, next);
    free(img->px);
    img->px = next;
    img->rev += 1;
    printf("OK MIX %s %s %s t=%d rev=%d\n", iid, fa, fb, t, img->rev);
}
