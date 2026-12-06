#include "app.h"

static void run_path(Store *st, const Tokens *t) {
    if (t->count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    const char *a = t->item[1];
    const char *b = t->item[2];
    if (!ident_ok(a) || !ident_ok(b)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int ai = store_find(st, a);
    if (ai < 0) {
        printf("ERR NO_SUCH %s\n", a);
        return;
    }
    int bi = store_find(st, b);
    if (bi < 0) {
        printf("ERR NO_SUCH %s\n", b);
        return;
    }
    size_t cap = st->count + 1;
    int *path = (int *)malloc(cap * sizeof(int));
    size_t plen = 0;
    if (path == NULL) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!q_bfs(st, ai, bi, path, &plen, cap)) {
        printf("PATH -1\n");
    } else {
        printf("PATH %zu ", plen - 1);
        size_t k = 0;
        while (k < plen) {
            if (k > 0) {
                printf(" > ");
            }
            printf("%s", st->mods[path[k]].id);
            k += 1;
        }
        printf("\n");
    }
    free(path);
}

int main(void) {
    Store st;
    History hist;
    char line[1024];
    store_init(&st);
    history_init(&hist);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        Tokens toks;
        tokenize_line(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        const char *verb = toks.item[0];
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        if (mut_is_verb(verb)) {
            Store *before = store_clone(&st);
            bool ok = mut_apply(&st, &toks);
            if (ok && before != NULL) {
                history_push_owned(&hist, before);
            }
            if (before != NULL) {
                store_free(before);
                free(before);
            }
            continue;
        }
        if (strcmp(verb, "PATH") == 0) {
            run_path(&st, &toks);
            continue;
        }
        if (strcmp(verb, "IMPACT") == 0) {
            if (toks.count != 2) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            const char *mid = toks.item[1];
            if (!ident_ok(mid)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (store_find(&st, mid) < 0) {
                printf("ERR NO_SUCH %s\n", mid);
                continue;
            }
            ana_impact(&st, mid);
            continue;
        }
        if (strcmp(verb, "TOP") == 0) {
            long long k = 0;
            if (toks.count != 2 || !parse_ll(toks.item[1], 0, 1000000, &k)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ranking_print(&st, k);
            continue;
        }
        if (strcmp(verb, "LIST") == 0) {
            if (toks.count != 2) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (!is_filter(toks.item[1])) {
                printf("ERR BAD_KIND\n");
                continue;
            }
            ana_list(&st, toks.item[1]);
            continue;
        }
        if (strcmp(verb, "STATS") == 0) {
            if (toks.count != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ana_stats(&st);
            continue;
        }
        if (strcmp(verb, "UNDO") == 0) {
            if (toks.count != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (!history_undo(&hist, &st)) {
                printf("ERR NO_UNDO\n");
                continue;
            }
            printf("OK UNDO\n");
            continue;
        }
        printf("ERR BAD_VERB\n");
    }
    store_free(&st);
    size_t i = 0;
    while (i < hist.count) {
        store_free(&hist.items[i]);
        i += 1;
    }
    return 0;
}
