#include "app.h"

static const char *PUNCT = ".,!?:;'\"()[]-";

static int compare_token(const void *left, const void *right) {
    const char *a = (const char *) left;
    const char *b = (const char *) right;
    return strcmp(a, b);
}

int keywords_of(const char *title, char keys[][MAX_TOKEN], int max_keys) {
    char raw[MAX_TOKEN];
    int raw_len = 0;
    int count = 0;
    int i = 0;
    while (1) {
        char ch = title[i];
        if (ch == '\0' || ch == ' ') {
            if (raw_len >= 3) {
                raw[raw_len] = '\0';
                if (count < max_keys) {
                    strcpy(keys[count], raw);
                    count += 1;
                }
                raw_len = 0;
            } else {
                raw_len = 0;
            }
            if (ch == '\0') {
                break;
            }
        } else if (raw_len < MAX_TOKEN - 1) {
            char low = ch;
            if (ch >= 'A' && ch <= 'Z') {
                low = (char) (ch + 32);
            }
            if (strchr(PUNCT, low) == NULL) {
                raw[raw_len] = low;
                raw_len += 1;
            }
        }
        i += 1;
    }
    if (count > 1) {
        qsort(keys, (size_t) count, sizeof(keys[0]), compare_token);
        int unique = 1;
        for (int j = 1; j < count; j += 1) {
            if (strcmp(keys[j], keys[unique - 1]) != 0) {
                strcpy(keys[unique], keys[j]);
                unique += 1;
            }
        }
        count = unique;
    }
    return count;
}

long long jaccard_bp(const char keys_a[][MAX_TOKEN], int na,
                     const char keys_b[][MAX_TOKEN], int nb) {
    if (na <= 0 || nb <= 0) {
        return 0;
    }
    long long inter = 0;
    for (int i = 0; i < na; i += 1) {
        for (int j = 0; j < nb; j += 1) {
            if (strcmp(keys_a[i], keys_b[j]) == 0) {
                inter += 1;
                break;
            }
        }
    }
    long long total = (long long) na + (long long) nb - inter;
    if (total <= 0) {
        return 0;
    }
    return (inter * 1000) / total;
}

static long long pair_clock;

static int compare_pair(const void *left, const void *right) {
    const Scored *a = (const Scored *) left;
    const Scored *b = (const Scored *) right;
    long long sa = a->score;
    long long sb = b->score;
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

int list_articles(Globals *g, const char *category, long long min_score,
                  Scored *out, int max_out) {
    int count = 0;
    for (int i = 0; i < g->count; i += 1) {
        Item *item = &g->items[i];
        if (strcmp(category, "*") != 0 && strcmp(item->category, category) != 0) {
            continue;
        }
        long long score = score_of(item, g->clock);
        if (score < min_score) {
            continue;
        }
        if (count < max_out) {
            out[count].score = score;
            strcpy(out[count].ident, item->ident);
            count += 1;
        }
    }
    if (count > 1) {
        pair_clock = g->clock;
        qsort(out, (size_t) count, sizeof(Scored), compare_pair);
    }
    return count;
}

int related(Globals *g, const char *ident, long long limit,
            Scored *out, int max_out) {
    char base[MAX_TOKENS][MAX_TOKEN];
    char other_keys[MAX_TOKENS][MAX_TOKEN];
    int base_count = 0;
    int count = 0;
    Item *anchor = find_item(g, ident);
    if (anchor == NULL) {
        return 0;
    }
    base_count = keywords_of(anchor->title, base, MAX_TOKENS);
    for (int i = 0; i < g->count; i += 1) {
        Item *item = &g->items[i];
        if (strcmp(item->ident, ident) == 0) {
            continue;
        }
        if (strcmp(item->category, anchor->category) != 0) {
            continue;
        }
        int other_count = keywords_of(item->title, other_keys, MAX_TOKENS);
        long long share = jaccard_bp(base, base_count, other_keys, other_count);
        if (share <= 0) {
            continue;
        }
        if (count < max_out) {
            out[count].score = share;
            strcpy(out[count].ident, item->ident);
            count += 1;
        }
    }
    if (count > 1) {
        qsort(out, (size_t) count, sizeof(Scored), compare_pair);
    }
    if (limit < (long long) count) {
        count = (int) limit;
    }
    return count;
}
