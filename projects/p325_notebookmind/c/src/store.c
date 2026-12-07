#include "app.h"

static void copy_text(char *target, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

static int slot_for_id(const Store *store, int idea_id) {
    for (int i = 0; i < store->idea_count; i += 1) {
        if (store->ideas[i].id == idea_id) {
            return i;
        }
    }
    return -1;
}

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
}

int active_count(const Store *store) {
    int count = 0;
    for (int i = 0; i < store->idea_count; i += 1) {
        if (store->ideas[i].active) {
            count += 1;
        }
    }
    return count;
}

Idea *find_idea(Store *store, int idea_id) {
    int slot = slot_for_id(store, idea_id);
    if (slot < 0 || !store->ideas[slot].active) {
        return NULL;
    }
    return &store->ideas[slot];
}

int create_idea(Store *store, int idea_id, int page, const char *kind,
                const char *color, const char *label, int weight) {
    if (slot_for_id(store, idea_id) >= 0) {
        return 1;
    }
    if (active_count(store) >= IDEA_CAP || store->idea_count >= IDEA_RECORDS) {
        return 2;
    }
    Idea *idea = &store->ideas[store->idea_count];
    idea->id = idea_id;
    idea->page = page;
    idea->weight = weight;
    idea->active = 1;
    copy_text(idea->kind, sizeof(idea->kind), kind);
    copy_text(idea->color, sizeof(idea->color), color);
    copy_text(idea->label, sizeof(idea->label), label);
    store->idea_count += 1;
    return 0;
}

bool remove_idea(Store *store, int idea_id, Idea *removed) {
    int slot = slot_for_id(store, idea_id);
    if (slot < 0 || !store->ideas[slot].active) {
        return false;
    }
    *removed = store->ideas[slot];
    store->ideas[slot].active = 0;
    return true;
}

void restore_idea(Store *store, const Idea *idea) {
    int slot = slot_for_id(store, idea->id);
    if (slot >= 0) {
        store->ideas[slot] = *idea;
        store->ideas[slot].active = 1;
        return;
    }
    if (store->idea_count >= IDEA_RECORDS) {
        return;
    }
    store->ideas[store->idea_count] = *idea;
    store->ideas[store->idea_count].active = 1;
    store->idea_count += 1;
}

int find_link(const Store *store, int left, int right) {
    for (int i = 0; i < store->link_count; i += 1) {
        if (store->links[i].left == left && store->links[i].right == right) {
            return i;
        }
    }
    return -1;
}

int link_strength(const Store *store, int left, int right) {
    int index = find_link(store, left, right);
    if (index < 0) {
        return -1;
    }
    return store->links[index].strength;
}

bool add_link(Store *store, int left, int right, int strength, int *old_strength) {
    *old_strength = -1;
    int index = find_link(store, left, right);
    if (index >= 0) {
        *old_strength = store->links[index].strength;
        store->links[index].strength = strength;
        return true;
    }
    if (store->link_count >= LINK_CAP) {
        return false;
    }
    store->links[store->link_count].left = left;
    store->links[store->link_count].right = right;
    store->links[store->link_count].strength = strength;
    store->link_count += 1;
    return true;
}

void remove_link(Store *store, int left, int right) {
    int index = find_link(store, left, right);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < store->link_count; i += 1) {
        store->links[i] = store->links[i + 1];
    }
    store->link_count -= 1;
}

void set_link(Store *store, int left, int right, int strength) {
    int index = find_link(store, left, right);
    if (index >= 0) {
        store->links[index].strength = strength;
    }
}
