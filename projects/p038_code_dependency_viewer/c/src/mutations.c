#include "app.h"

static bool mut_add(Store *st, const Tokens *t) {
    if (t->count != 5) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    const char *mid = t->item[1];
    const char *name = t->item[2];
    const char *kind = t->item[3];
    if (!ident_ok(mid) || !ident_ok(name)) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    if (!is_kind(kind)) {
        printf("ERR BAD_KIND\n");
        return false;
    }
    long long lines = 0;
    if (!parse_ll(t->item[4], 0, 1000000, &lines)) {
        printf("ERR BAD_LINES\n");
        return false;
    }
    if (store_find(st, mid) >= 0) {
        printf("ERR DUP_ID\n");
        return false;
    }
    if (!store_add(st, mid, name, kind, lines)) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    printf("OK ADD %s\n", mid);
    return true;
}

static bool mut_dep(Store *st, const Tokens *t) {
    if (t->count != 3) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    const char *from = t->item[1];
    const char *to = t->item[2];
    if (!ident_ok(from) || !ident_ok(to)) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    if (store_find(st, from) < 0) {
        printf("ERR NO_SUCH %s\n", from);
        return false;
    }
    if (store_find(st, to) < 0) {
        printf("ERR NO_SUCH %s\n", to);
        return false;
    }
    if (strcmp(from, to) == 0) {
        printf("ERR SELF_DEP\n");
        return false;
    }
    if (store_edge_index(st, from, to) >= 0) {
        printf("ERR DUP_EDGE\n");
        return false;
    }
    if (!store_add_edge(st, from, to)) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    printf("OK DEP %s > %s\n", from, to);
    return true;
}

static bool mut_del(Store *st, const Tokens *t) {
    if (t->count != 2) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    const char *mid = t->item[1];
    if (!ident_ok(mid)) {
        printf("ERR BAD_ARGS\n");
        return false;
    }
    if (store_find(st, mid) < 0) {
        printf("ERR NO_SUCH %s\n", mid);
        return false;
    }
    int removed = store_drop_incident(st, mid);
    store_del(st, mid);
    printf("OK DEL %s %d\n", mid, removed);
    return true;
}

bool mut_is_verb(const char *verb) {
    return strcmp(verb, "ADD") == 0 || strcmp(verb, "DEP") == 0
        || strcmp(verb, "DEL") == 0;
}

bool mut_apply(Store *st, const Tokens *t) {
    if (strcmp(t->item[0], "ADD") == 0) {
        return mut_add(st, t);
    }
    if (strcmp(t->item[0], "DEP") == 0) {
        return mut_dep(st, t);
    }
    if (strcmp(t->item[0], "DEL") == 0) {
        return mut_del(st, t);
    }
    printf("ERR BAD_VERB\n");
    return false;
}
