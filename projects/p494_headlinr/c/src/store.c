#include "app.h"

void store_init(Store *st) {
    st->count = 0;
    st->topic_count = 0;
    st->source_count = 0;
    st->bookmark_count = 0;
}

int store_find_index(const Store *st, const char *aid) {
    int lo = 0;
    int hi = st->count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int cmp = strcmp(st->arts[mid].aid, aid);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

int store_has(const Store *st, const char *aid) {
    return store_find_index(st, aid) >= 0;
}

Article *store_get(Store *st, const char *aid) {
    int idx = store_find_index(st, aid);
    if (idx < 0) {
        return NULL;
    }
    return &st->arts[idx];
}

int store_insert(Store *st, const Article *art) {
    int pos = 0;
    int i = 0;
    if (store_has(st, art->aid)) {
        return 0;
    }
    if (st->count >= MAX_ARTICLES) {
        return 0;
    }
    while (pos < st->count && strcmp(st->arts[pos].aid, art->aid) < 0) {
        pos += 1;
    }
    for (i = st->count; i > pos; i -= 1) {
        st->arts[i] = st->arts[i - 1];
    }
    st->arts[pos] = *art;
    st->count += 1;
    if (art->bookmarked) {
        st->bookmark_count += 1;
    }
    return 1;
}

int store_remove(Store *st, const char *aid, Article *out) {
    int idx = store_find_index(st, aid);
    int i = 0;
    if (idx < 0) {
        return 0;
    }
    *out = st->arts[idx];
    for (i = idx; i < st->count - 1; i += 1) {
        st->arts[i] = st->arts[i + 1];
    }
    st->count -= 1;
    if (out->bookmarked) {
        st->bookmark_count -= 1;
    }
    return 1;
}

static int find_key(const char keys[][FIELD_MAX], int count, const char *key) {
    int i = 0;
    for (i = 0; i < count; i += 1) {
        if (strcmp(keys[i], key) == 0) {
            return i;
        }
    }
    return -1;
}

int store_topic_weight(const Store *st, const char *topic) {
    int idx = find_key(st->topic_keys, st->topic_count, topic);
    if (idx < 0) {
        return DEFAULT_WEIGHT;
    }
    return st->topic_vals[idx];
}

int store_source_weight(const Store *st, const char *source) {
    int idx = find_key(st->source_keys, st->source_count, source);
    if (idx < 0) {
        return DEFAULT_WEIGHT;
    }
    return st->source_vals[idx];
}

int store_set_topic_weight(Store *st, const char *topic, int weight, int *old) {
    int idx = find_key(st->topic_keys, st->topic_count, topic);
    if (idx < 0) {
        if (st->topic_count >= MAX_ARTICLES) {
            return 0;
        }
        copy_str(st->topic_keys[st->topic_count], topic, FIELD_MAX);
        st->topic_vals[st->topic_count] = weight;
        st->topic_count += 1;
        return 0;
    }
    *old = st->topic_vals[idx];
    st->topic_vals[idx] = weight;
    return 1;
}

int store_set_source_weight(Store *st, const char *source, int weight, int *old) {
    int idx = find_key(st->source_keys, st->source_count, source);
    if (idx < 0) {
        if (st->source_count >= MAX_ARTICLES) {
            return 0;
        }
        copy_str(st->source_keys[st->source_count], source, FIELD_MAX);
        st->source_vals[st->source_count] = weight;
        st->source_count += 1;
        return 0;
    }
    *old = st->source_vals[idx];
    st->source_vals[idx] = weight;
    return 1;
}

int store_drop_topic_weight(Store *st, const char *topic, int *old) {
    int idx = find_key(st->topic_keys, st->topic_count, topic);
    int i = 0;
    if (idx < 0) {
        return 0;
    }
    *old = st->topic_vals[idx];
    for (i = idx; i < st->topic_count - 1; i += 1) {
        copy_str(st->topic_keys[i], st->topic_keys[i + 1], FIELD_MAX);
        st->topic_vals[i] = st->topic_vals[i + 1];
    }
    st->topic_count -= 1;
    return 1;
}

int store_drop_source_weight(Store *st, const char *source, int *old) {
    int idx = find_key(st->source_keys, st->source_count, source);
    int i = 0;
    if (idx < 0) {
        return 0;
    }
    *old = st->source_vals[idx];
    for (i = idx; i < st->source_count - 1; i += 1) {
        copy_str(st->source_keys[i], st->source_keys[i + 1], FIELD_MAX);
        st->source_vals[i] = st->source_vals[i + 1];
    }
    st->source_count -= 1;
    return 1;
}

int store_distinct_topics(const Store *st) {
    char seen[MAX_ARTICLES][FIELD_MAX];
    int count = 0;
    int i = 0;
    int j = 0;
    for (i = 0; i < st->count; i += 1) {
        int found = 0;
        for (j = 0; j < count; j += 1) {
            if (strcmp(seen[j], st->arts[i].topic) == 0) {
                found = 1;
                break;
            }
        }
        if (found == 0 && count < MAX_ARTICLES) {
            copy_str(seen[count], st->arts[i].topic, FIELD_MAX);
            count += 1;
        }
    }
    return count;
}

int store_distinct_sources(const Store *st) {
    char seen[MAX_ARTICLES][FIELD_MAX];
    int count = 0;
    int i = 0;
    int j = 0;
    for (i = 0; i < st->count; i += 1) {
        int found = 0;
        for (j = 0; j < count; j += 1) {
            if (strcmp(seen[j], st->arts[i].source) == 0) {
                found = 1;
                break;
            }
        }
        if (found == 0 && count < MAX_ARTICLES) {
            copy_str(seen[count], st->arts[i].source, FIELD_MAX);
            count += 1;
        }
    }
    return count;
}
