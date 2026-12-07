#include "app.h"

static void fill_snippet(Snippet *item, const char *sid, const char *lang,
    int size, int score, const char tags[][TAG_MAX], int tag_count) {
    strcpy(item->sid, sid);
    strcpy(item->lang, lang);
    item->size = size;
    item->score = score;
    item->uses = 0;
    item->tag_count = tag_count;
    for (int i = 0; i < tag_count; ++i) {
        strcpy(item->tags[i], tags[i]);
    }
}

void add_item(Store *store, History *history, const char *sid,
    const char *lang, int size, int score, const char tags[][TAG_MAX],
    int tag_count) {
    if (store_find(store, sid) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    history_record(history, store, "ADD");
    Snippet item;
    fill_snippet(&item, sid, lang, size, score, tags, tag_count);
    store_insert(store, &item);
    printf("OK ADD %s %d\n", sid, store->count);
}

void modify_item(Store *store, History *history, const char *sid,
    int size, int score, const char tags[][TAG_MAX], int tag_count) {
    Snippet *item = store_find(store, sid);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_record(history, store, "MOD");
    item->size = size;
    item->score = score;
    item->tag_count = tag_count;
    for (int i = 0; i < tag_count; ++i) {
        strcpy(item->tags[i], tags[i]);
    }
    printf("OK MOD %s\n", sid);
}

void use_item(Store *store, History *history, const char *sid) {
    Snippet *item = store_find(store, sid);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_record(history, store, "USE");
    item->uses += 1;
    printf("OK USE %s %d\n", sid, item->uses);
}

void drop_item(Store *store, History *history, const char *sid) {
    if (store_find(store, sid) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_record(history, store, "DROP");
    store_remove(store, sid);
    printf("OK DROP %s %d\n", sid, store->count);
}
