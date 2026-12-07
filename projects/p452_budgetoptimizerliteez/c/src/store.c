#include "app.h"

Item *store_find(Store *st, int id) {
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        if (st->items[pos].id == id) {
            return &st->items[pos];
        }
    }
    return NULL;
}

int store_add(Store *st, const Item *item) {
    if (st->n_items >= MAX_ITEMS) {
        return 0;
    }
    st->items[st->n_items] = *item;
    st->n_items += 1;
    return 1;
}

int store_remove(Store *st, int id, Item *removed) {
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        if (st->items[pos].id == id) {
            break;
        }
    }
    if (pos >= st->n_items) {
        return 0;
    }
    if (removed != NULL) {
        *removed = st->items[pos];
    }
    while (pos + 1 < st->n_items) {
        st->items[pos] = st->items[pos + 1];
        pos += 1;
    }
    st->n_items -= 1;
    return 1;
}

int goal_index(Store *st, const char *cat) {
    int pos;
    for (pos = 0; pos < st->n_goals; pos += 1) {
        if (strcmp(st->goals[pos].cat, cat) == 0) {
            return pos;
        }
    }
    return -1;
}

long long goal_limit(Store *st, const char *cat) {
    int pos = goal_index(st, cat);
    if (pos < 0) {
        return -1;
    }
    return st->goals[pos].limit;
}

int set_goal(Store *st, const char *cat, long long limit) {
    int pos = goal_index(st, cat);
    if (pos < 0) {
        if (st->n_goals >= MAX_GOALS) {
            return 0;
        }
        pos = st->n_goals;
        snprintf(st->goals[pos].cat, MAX_CAT, "%s", cat);
        st->n_goals += 1;
    }
    st->goals[pos].limit = limit;
    return 1;
}

void remove_goal(Store *st, const char *cat) {
    int pos = goal_index(st, cat);
    if (pos < 0) {
        return;
    }
    while (pos + 1 < st->n_goals) {
        st->goals[pos] = st->goals[pos + 1];
        pos += 1;
    }
    st->n_goals -= 1;
}

long long spent_for_cat(Store *st, const char *cat) {
    long long total = 0;
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        if (st->items[pos].kind == 'E' && strcmp(st->items[pos].cat, cat) == 0) {
            total += st->items[pos].cents;
        }
    }
    return total;
}
