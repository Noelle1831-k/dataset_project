#include "app.h"

static void append_text(char *out, size_t out_size, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length + 1 > out_size) {
        return;
    }
    memcpy(out + *used, text, length);
    *used += length;
    out[*used] = '\0';
}

void list_topic(const Catalog *catalog, const char *topic, char *out, size_t out_size) {
    const Article *matches[MAX_ARTICLES];
    int count = 0;
    int i = 0;
    while (i < catalog->article_count) {
        const Article *article = &catalog->articles[i];
        if (strcmp(article->topic, topic) == 0) {
            matches[count] = article;
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        snprintf(out, out_size, "LIST EMPTY");
        return;
    }
    for (int pos = 1; pos < count; pos += 1) {
        const Article *held = matches[pos];
        int hole = pos;
        while (hole > 0 && strcmp(matches[hole - 1]->id, held->id) > 0) {
            matches[hole] = matches[hole - 1];
            hole -= 1;
        }
        matches[hole] = held;
    }
    size_t used = 0;
    out[0] = '\0';
    append_text(out, out_size, &used, "LIST");
    for (int pos = 0; pos < count; pos += 1) {
        const Article *article = matches[pos];
        char piece[64];
        snprintf(piece, sizeof(piece), " %s:%d:%d", article->id, article->quality, article->freshness);
        append_text(out, out_size, &used, piece);
    }
}

int count_by_topic(const Catalog *catalog, char **keys, int *counts, int capacity) {
    int distinct = 0;
    int i = 0;
    while (i < catalog->article_count) {
        const char *topic = catalog->articles[i].topic;
        int found = -1;
        for (int slot = 0; slot < distinct; slot += 1) {
            if (strcmp(keys[slot], topic) == 0) {
                found = slot;
                break;
            }
        }
        if (found >= 0) {
            counts[found] += 1;
        } else if (distinct < capacity) {
            keys[distinct] = (char *)topic;
            counts[distinct] = 1;
            distinct += 1;
        }
        i += 1;
    }
    return distinct;
}

int count_by_author(const Catalog *catalog, char **keys, int *counts, int capacity) {
    int distinct = 0;
    int i = 0;
    while (i < catalog->article_count) {
        const char *author = catalog->articles[i].author;
        int found = -1;
        int slot = 0;
        while (slot < distinct) {
            if (strcmp(keys[slot], author) == 0) {
                found = slot;
                break;
            }
            slot += 1;
        }
        if (found >= 0) {
            counts[found] += 1;
        } else if (distinct < capacity) {
            keys[distinct] = (char *)author;
            counts[distinct] = 1;
            distinct += 1;
        }
        i += 1;
    }
    return distinct;
}

int distinct_users(const Catalog *catalog) {
    const char *users[MAX_PREFS];
    int distinct = 0;
    for (int i = 0; i < catalog->pref_count; i += 1) {
        const char *user = catalog->prefs[i].user;
        int found = 0;
        for (int slot = 0; slot < distinct; slot += 1) {
            if (strcmp(users[slot], user) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            users[distinct] = user;
            distinct += 1;
        }
    }
    return distinct;
}

int total_reads(const Catalog *catalog) {
    int total = 0;
    int i = 0;
    while (i < catalog->article_count) {
        total += catalog->articles[i].reads;
        i += 1;
    }
    return total;
}
