#include "app.h"

static char message[64];

static bool change_idea(Idea *idea, const char *field, const char *value) {
    int parsed;
    if (strcmp(field, "page") == 0) {
        parsed = parse_int(value, 1, 999);
        if (parsed < 0) {
            return false;
        }
        idea->page = parsed;
    } else if (strcmp(field, "kind") == 0) {
        strncpy(idea->kind, value, sizeof(idea->kind) - 1);
        idea->kind[sizeof(idea->kind) - 1] = '\0';
    } else if (strcmp(field, "color") == 0) {
        strncpy(idea->color, value, sizeof(idea->color) - 1);
        idea->color[sizeof(idea->color) - 1] = '\0';
    } else if (strcmp(field, "label") == 0) {
        strncpy(idea->label, value, sizeof(idea->label) - 1);
        idea->label[sizeof(idea->label) - 1] = '\0';
    } else if (strcmp(field, "weight") == 0) {
        parsed = parse_int(value, 1, 100);
        if (parsed < 0) {
            return false;
        }
        idea->weight = parsed;
    } else {
        return false;
    }
    return true;
}

void remember(Store *store, const HistoryEntry *entry) {
    while (store->history_count >= HISTORY_CAP) {
        for (int i = 0; i + 1 < store->history_count; i += 1) {
            store->history[i] = store->history[i + 1];
        }
        store->history_count -= 1;
    }
    store->history[store->history_count] = *entry;
    store->history_count += 1;
}

const char *do_create(Store *store, int idea_id, int page, const char *kind,
                      const char *color, const char *label, int weight) {
    int status = create_idea(store, idea_id, page, kind, color, label, weight);
    if (status == 1) {
        return "ERR DUP_ID";
    }
    if (status == 2) {
        return "ERR CAP";
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_CREATE;
    entry.idea = *find_idea(store, idea_id);
    remember(store, &entry);
    snprintf(message, sizeof(message), "OK CREATE %d", idea_id);
    return message;
}

const char *do_update(Store *store, int idea_id, const char *field, const char *value) {
    Idea *idea = find_idea(store, idea_id);
    if (idea == NULL) {
        return "ERR NO_ID";
    }
    Idea old = *idea;
    if (!change_idea(idea, field, value)) {
        return "ERR FIELD";
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_UPDATE;
    entry.old = old;
    remember(store, &entry);
    snprintf(message, sizeof(message), "OK UPDATE %d %s", idea_id, field);
    return message;
}

const char *do_delete(Store *store, int idea_id) {
    Idea removed;
    if (!remove_idea(store, idea_id, &removed)) {
        return "ERR NO_ID";
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_DELETE;
    entry.idea = removed;
    remember(store, &entry);
    snprintf(message, sizeof(message), "OK DELETE %d", idea_id);
    return message;
}

const char *do_link(Store *store, int left, int right, int strength) {
    if (find_idea(store, left) == NULL || find_idea(store, right) == NULL) {
        return "ERR NO_ID";
    }
    if (left == right) {
        return "ERR SELF";
    }
    int old_strength = link_strength(store, left, right);
    int prior = -1;
    if (!add_link(store, left, right, strength, &prior)) {
        return "ERR CAP";
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = ACT_LINK;
    entry.left = left;
    entry.right = right;
    entry.old_strength = old_strength;
    entry.existed = old_strength >= 0;
    remember(store, &entry);
    snprintf(message, sizeof(message), "OK LINK %d %d %d", left, right, strength);
    return message;
}
