#include "app.h"

static void copy_text(char *dst, const char *src) {
    size_t length = strlen(src);
    if (length > ID_MAX) {
        length = ID_MAX;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

void cmd_add(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 5) {
        snprintf(out, out_size, "ERR ARGS ADD");
        return;
    }
    if (!is_identifier(args[0]) || !is_identifier(args[1]) || !is_identifier(args[4])) {
        snprintf(out, out_size, "ERR ARG ADD");
        return;
    }
    long long quality = 0;
    if (!parse_integer(args[2], &quality)) {
        snprintf(out, out_size, "ERR ARG ADD");
        return;
    }
    if (quality < 0 || quality > 10000) {
        snprintf(out, out_size, "ERR RANGE quality");
        return;
    }
    long long fresh = 0;
    if (!parse_integer(args[3], &fresh)) {
        snprintf(out, out_size, "ERR ARG ADD");
        return;
    }
    if (fresh < 0 || fresh > 10000) {
        snprintf(out, out_size, "ERR RANGE freshness");
        return;
    }
    if (find_article(catalog, args[0]) != NULL) {
        snprintf(out, out_size, "ERR DUP %s", args[0]);
        return;
    }
    if (catalog->article_count >= MAX_ARTICLES) {
        snprintf(out, out_size, "ERR CAP articles");
        return;
    }
    Article *slot = &catalog->articles[catalog->article_count];
    copy_text(slot->id, args[0]);
    copy_text(slot->topic, args[1]);
    copy_text(slot->author, args[4]);
    slot->quality = (int)quality;
    slot->freshness = (int)fresh;
    slot->reads = 0;
    catalog->article_count += 1;
    snprintf(out, out_size, "OK ADD %s", args[0]);
}

void cmd_del(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR ARGS DEL");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, out_size, "ERR ARG DEL");
        return;
    }
    int index = -1;
    int i = 0;
    while (i < catalog->article_count) {
        if (strcmp(catalog->articles[i].id, args[0]) == 0) {
            index = i;
            break;
        }
        i += 1;
    }
    if (index < 0) {
        snprintf(out, out_size, "ERR NOENT %s", args[0]);
        return;
    }
    for (int k = index; k + 1 < catalog->article_count; k += 1) {
        catalog->articles[k] = catalog->articles[k + 1];
    }
    catalog->article_count -= 1;
    snprintf(out, out_size, "OK DEL %s", args[0]);
}

void cmd_pref(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 3) {
        snprintf(out, out_size, "ERR ARGS PREF");
        return;
    }
    if (!is_identifier(args[0]) || !is_identifier(args[1])) {
        snprintf(out, out_size, "ERR ARG PREF");
        return;
    }
    long long weight = 0;
    if (!parse_integer(args[2], &weight)) {
        snprintf(out, out_size, "ERR ARG PREF");
        return;
    }
    if (weight < 0 || weight > 10000) {
        snprintf(out, out_size, "ERR RANGE weight");
        return;
    }
    Pref *entry = find_pref(catalog, args[0], args[1]);
    if (entry == NULL) {
        if (catalog->pref_count >= MAX_PREFS) {
            snprintf(out, out_size, "ERR CAP prefs");
            return;
        }
        entry = &catalog->prefs[catalog->pref_count];
        copy_text(entry->user, args[0]);
        copy_text(entry->topic, args[1]);
        catalog->pref_count += 1;
    }
    entry->weight = (int)weight;
    snprintf(out, out_size, "OK PREF %s %s %d", args[0], args[1], entry->weight);
}

void cmd_touch(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR ARGS TOUCH");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, out_size, "ERR ARG TOUCH");
        return;
    }
    Article *article = find_article(catalog, args[0]);
    if (article == NULL) {
        snprintf(out, out_size, "ERR NOENT %s", args[0]);
        return;
    }
    article->reads += 1;
    int fresh = article->freshness + 250;
    if (fresh > FRESH_CAP) {
        fresh = FRESH_CAP;
    }
    article->freshness = fresh;
    snprintf(out, out_size, "OK TOUCH %s reads=%d fresh=%d", args[0], article->reads, fresh);
}

void cmd_tick(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR ARGS TICK");
        return;
    }
    long long delta = 0;
    if (!parse_integer(args[0], &delta)) {
        snprintf(out, out_size, "ERR ARG TICK");
        return;
    }
    if (delta < 0 || delta > INT_MAX_VALUE) {
        snprintf(out, out_size, "ERR RANGE delta");
        return;
    }
    long long drop = delta / 100;
    int i = 0;
    while (i < catalog->article_count) {
        Article *article = &catalog->articles[i];
        if (drop >= article->freshness) {
            article->freshness = 0;
        } else {
            article->freshness -= (int)drop;
        }
        i += 1;
    }
    catalog->now_ms += delta;
    snprintf(out, out_size, "OK TICK now=%lld articles=%d", catalog->now_ms, catalog->article_count);
}
