#include "app.h"

void op_get(Store *st, const Tokens *args) {
    if (args->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->words[0])) {
        printf("ERR ARG\n");
        return;
    }
    Item *item = store_get(st, args->words[0]);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    printf("GET %s %s %s %d %d %s\n", item->id, item->tag, item->lang,
           item->chars, item->score, item->desc);
}

int collect_tag(Store *st, const char *tag, Item *out) {
    if (strcmp(tag, "*") != 0 && !valid_tag(tag)) {
        return 0;
    }
    return store_list(st, tag, out, MAX_SNIPPETS);
}

void op_search(Store *st, const Tokens *args) {
    if (args->count == 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    char text[MAX_DESC_LEN + 1];
    int tlen = join_words(args, 0, text, MAX_DESC_LEN + 1);
    if (tlen > MAX_DESC_LEN || !valid_text(text, MAX_DESC_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Item pool[MAX_SNIPPETS];
    int n = 0;
    for (int i = 0; i < st->count; i++) {
        if (strstr(st->items[i].desc, text) != NULL) {
            pool[n] = st->items[i];
            n++;
        }
    }
    sort_items(pool, n);
    printf("SEARCH %d\n", n);
    for (int i = 0; i < n; i++) {
        printf("S%d %s %d %d\n", i + 1, pool[i].id, pool[i].score, pool[i].chars);
    }
}
