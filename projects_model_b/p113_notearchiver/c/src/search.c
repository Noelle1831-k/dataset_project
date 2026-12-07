#include "common.h"

typedef bool (*NoteLess)(const Note *left, const Note *right);

static bool less_id_asc(const Note *a, const Note *b) {
    return strcmp(a->nid, b->nid) < 0;
}

static bool less_id_desc(const Note *a, const Note *b) {
    return strcmp(a->nid, b->nid) > 0;
}

static bool less_words_asc(const Note *a, const Note *b) {
    return a->words < b->words;
}

static bool less_words_desc(const Note *a, const Note *b) {
    return a->words > b->words;
}

static bool less_title_asc(const Note *a, const Note *b) {
    return strcmp(a->title, b->title) < 0;
}

static bool less_title_desc(const Note *a, const Note *b) {
    return strcmp(a->title, b->title) > 0;
}

static bool less_rev_asc(const Note *a, const Note *b) {
    return a->rev < b->rev;
}

static bool less_rev_desc(const Note *a, const Note *b) {
    return a->rev > b->rev;
}

static void stable_sort(Note *notes, int count, NoteLess less) {
    for (int i = 1; i < count; ++i) {
        Note key = notes[i];
        int j = i - 1;
        while (j >= 0 && less(&key, &notes[j])) {
            notes[j + 1] = notes[j];
            j -= 1;
        }
        notes[j + 1] = key;
    }
}

void srch_query_default(Query *query) {
    memset(query, 0, sizeof(*query));
    query->min_words = 0;
    query->max_words = NA_MAX_WORDS;
    query->limit = 50;
}

bool srch_matches(const Note *note, const Query *query) {
    if (query->has_book && strcmp(note->book, query->book) != 0) {
        return false;
    }
    if (query->has_status && strcmp(note->status, query->status) != 0) {
        return false;
    }
    if (note->words < query->min_words || note->words > query->max_words) {
        return false;
    }
    for (int i = 0; i < query->tag_count; ++i) {
        bool found = false;
        for (int j = 0; j < note->tag_count; ++j) {
            if (strcmp(note->tags[j], query->tags[i]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

int srch_scan(Registry *reg, const Query *query, Note *out, int cap) {
    Note *snapshot = (Note *)malloc(sizeof(Note) * (size_t)NA_MAX_NOTES);
    if (snapshot == NULL) {
        return 0;
    }
    const int total = reg_all(reg, snapshot, NA_MAX_NOTES);
    int matched = 0;
    for (int i = 0; i < total && matched < cap; ++i) {
        if (srch_matches(&snapshot[i], query)) {
            out[matched] = snapshot[i];
            matched += 1;
        }
    }
    free(snapshot);
    return matched;
}

void srch_order(Note *notes, int count, const char *sort_key, bool descending) {
    stable_sort(notes, count, less_id_asc);
    if (strcmp(sort_key, "id") == 0) {
        stable_sort(notes, count, descending ? less_id_desc : less_id_asc);
        return;
    }
    if (strcmp(sort_key, "words") == 0) {
        stable_sort(notes, count, descending ? less_words_desc : less_words_asc);
        return;
    }
    if (strcmp(sort_key, "title") == 0) {
        stable_sort(notes, count, descending ? less_title_desc : less_title_asc);
        return;
    }
    stable_sort(notes, count, descending ? less_rev_desc : less_rev_asc);
}

int srch_rank(const Note *notes, int count, int k, Note *out) {
    if (count <= 0) {
        return 0;
    }
    Note *ordered = (Note *)malloc(sizeof(Note) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, notes, sizeof(Note) * (size_t)count);
    stable_sort(ordered, count, less_id_asc);
    stable_sort(ordered, count, less_words_desc);
    const int take = k < count ? k : count;
    memcpy(out, ordered, sizeof(Note) * (size_t)take);
    free(ordered);
    return take;
}
