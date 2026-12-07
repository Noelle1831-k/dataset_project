#include "app.h"

static void handle_stats(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    if (na != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_ident(args[0], iid)) {
        printf("ERR SYNTAX\n");
        return;
    }
    Image *img = store_find_image(st, iid);
    if (img == NULL) {
        printf("ERR NO_IMG\n");
        return;
    }
    print_stats(img);
}

static void handle_undo(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    if (na != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_ident(args[0], iid)) {
        printf("ERR SYNTAX\n");
        return;
    }
    Image *img = store_find_image(st, iid);
    if (img == NULL) {
        printf("ERR NO_IMG\n");
        return;
    }
    if (!history_undo(img)) {
        printf("ERR HIST_EMPTY\n");
        return;
    }
    printf("OK UNDO %s rev=%d\n", img->id, img->rev);
}

static void handle_top(Store *st, char *args[], int na) {
    char iid[MAX_ID];
    int k = 0;
    if (na != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_ident(args[0], iid)) {
        printf("ERR SYNTAX\n");
        return;
    }
    Image *img = store_find_image(st, iid);
    if (img == NULL) {
        printf("ERR NO_IMG\n");
        return;
    }
    if (!parse_int(args[1], 1, 100, &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (k > img->n) {
        printf("ERR RANGE\n");
        return;
    }
    render_top(img, k);
}

void dispatch(Store *st, char toks[][TOK_LEN], int nt) {
    char *args[MAX_TOKENS];
    int na = nt - 1;
    for (int i = 0; i < na; i += 1) {
        args[i] = toks[i + 1];
    }
    if (strcmp(toks[0], "DEF") == 0) {
        cmd_def(st, args, na);
        return;
    }
    if (strcmp(toks[0], "LOAD") == 0) {
        cmd_load(st, args, na);
        return;
    }
    if (strcmp(toks[0], "APPLY") == 0) {
        cmd_apply(st, args, na);
        return;
    }
    if (strcmp(toks[0], "MIX") == 0) {
        cmd_mix(st, args, na);
        return;
    }
    if (strcmp(toks[0], "UNDO") == 0) {
        handle_undo(st, args, na);
        return;
    }
    if (strcmp(toks[0], "STATS") == 0) {
        handle_stats(st, args, na);
        return;
    }
    if (strcmp(toks[0], "TOP") == 0) {
        handle_top(st, args, na);
        return;
    }
    if (strcmp(toks[0], "LIST") == 0) {
        if (na > 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_list(st);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store st;
    char line[1024];
    memset(&st, 0, sizeof(Store));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char toks[MAX_TOKENS][TOK_LEN];
        int nt = split_line(line, toks, MAX_TOKENS);
        if (nt == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        dispatch(&st, toks, nt);
    }
    store_free(&st);
    return 0;
}
