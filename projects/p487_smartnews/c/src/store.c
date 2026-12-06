#include "app.h"

void store_init(Catalog *catalog) {
    catalog->article_count = 0;
    catalog->pref_count = 0;
    catalog->now_ms = 0;
}

Article *find_article(Catalog *catalog, const char *id) {
    int i = 0;
    while (i < catalog->article_count) {
        if (strcmp(catalog->articles[i].id, id) == 0) {
            return &catalog->articles[i];
        }
        i += 1;
    }
    return NULL;
}

const Article *find_article_const(const Catalog *catalog, const char *id) {
    int i = 0;
    while (i < catalog->article_count) {
        if (strcmp(catalog->articles[i].id, id) == 0) {
            return &catalog->articles[i];
        }
        i += 1;
    }
    return NULL;
}

Pref *find_pref(Catalog *catalog, const char *user, const char *topic) {
    int i = 0;
    while (i < catalog->pref_count) {
        Pref *entry = &catalog->prefs[i];
        if (strcmp(entry->user, user) == 0 && strcmp(entry->topic, topic) == 0) {
            return entry;
        }
        i += 1;
    }
    return NULL;
}

int pref_weight(const Catalog *catalog, const char *user, const char *topic) {
    int i = 0;
    while (i < catalog->pref_count) {
        const Pref *entry = &catalog->prefs[i];
        if (strcmp(entry->user, user) == 0 && strcmp(entry->topic, topic) == 0) {
            return entry->weight;
        }
        i += 1;
    }
    return DEFAULT_WEIGHT;
}

void copy_catalog(Catalog *dst, const Catalog *src) {
    *dst = *src;
}
