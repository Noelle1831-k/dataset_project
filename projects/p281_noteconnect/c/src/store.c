#include "app.h"

void store_init(Store *store) {
    store->note_count = 0;
    store->link_count = 0;
}

Note *store_find(Store *store, int id) {
    int index = 0;
    while (index < store->note_count) {
        if (store->notes[index].id == id) {
            return &store->notes[index];
        }
        index += 1;
    }
    return NULL;
}

int store_size(Store *store) {
    return store->note_count;
}

int store_add_note(Store *store, int id, const char *title, const char *tag, int score) {
    if (store->note_count >= MAX_NOTES) {
        return 0;
    }
    Note *note = &store->notes[store->note_count];
    note->id = id;
    copy_text(note->title, title);
    copy_text(note->tag, tag);
    note->score = score;
    note->degree = 0;
    store->note_count += 1;
    return 1;
}

int store_remove_note(Store *store, int id, int *removed, int *removed_count) {
    int index = 0;
    while (index < store->note_count && store->notes[index].id != id) {
        index += 1;
    }
    if (index >= store->note_count) {
        return 0;
    }
    Note *note = &store->notes[index];
    *removed_count = note->degree;
    int cursor = 0;
    while (cursor < note->degree) {
        removed[cursor] = note->nbrs[cursor];
        Note *other = store_find(store, removed[cursor]);
        if (other != NULL) {
            int position = 0;
            while (position < other->degree && other->nbrs[position] != id) {
                position += 1;
            }
            if (position < other->degree) {
                int shift = position;
                while (shift < other->degree - 1) {
                    other->nbrs[shift] = other->nbrs[shift + 1];
                    shift += 1;
                }
                other->degree -= 1;
            }
        }
        cursor += 1;
    }
    store->link_count -= *removed_count;
    int move = index;
    while (move < store->note_count - 1) {
        store->notes[move] = store->notes[move + 1];
        move += 1;
    }
    store->note_count -= 1;
    return 1;
}

int store_has_link(Store *store, int first, int second) {
    Note *one = store_find(store, first);
    if (one == NULL) {
        return 0;
    }
    int index = 0;
    while (index < one->degree) {
        if (one->nbrs[index] == second) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_add_link(Store *store, int first, int second) {
    if (first == second || store->link_count >= MAX_LINKS) {
        return 0;
    }
    Note *one = store_find(store, first);
    Note *two = store_find(store, second);
    if (one == NULL || two == NULL || store_has_link(store, first, second)) {
        return 0;
    }
    int position = one->degree;
    while (position > 0 && one->nbrs[position - 1] > second) {
        one->nbrs[position] = one->nbrs[position - 1];
        position -= 1;
    }
    one->nbrs[position] = second;
    one->degree += 1;
    position = two->degree;
    while (position > 0 && two->nbrs[position - 1] > first) {
        two->nbrs[position] = two->nbrs[position - 1];
        position -= 1;
    }
    two->nbrs[position] = first;
    two->degree += 1;
    store->link_count += 1;
    return 1;
}

int store_remove_link(Store *store, int first, int second) {
    Note *one = store_find(store, first);
    Note *two = store_find(store, second);
    if (one == NULL || two == NULL || !store_has_link(store, first, second)) {
        return 0;
    }
    int position = 0;
    while (position < one->degree && one->nbrs[position] != second) {
        position += 1;
    }
    int shift = position;
    while (shift < one->degree - 1) {
        one->nbrs[shift] = one->nbrs[shift + 1];
        shift += 1;
    }
    one->degree -= 1;
    position = 0;
    while (position < two->degree && two->nbrs[position] != first) {
        position += 1;
    }
    shift = position;
    while (shift < two->degree - 1) {
        two->nbrs[shift] = two->nbrs[shift + 1];
        shift += 1;
    }
    two->degree -= 1;
    store->link_count -= 1;
    return 1;
}

int store_degree(Store *store, int id) {
    Note *note = store_find(store, id);
    return note == NULL ? 0 : note->degree;
}
