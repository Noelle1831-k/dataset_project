#include "app.h"

static void copy_text(char *dst, size_t capacity, const char *src) {
    if (capacity == 0) {
        return;
    }
    size_t length = strlen(src);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

void store_init(Store *store) {
    store->count = 0;
    store->pref_players = 4;
    store->pref_dur = 60;
    store->pref_cx = 3;
    copy_text(store->pref_theme, THEME_BUF, "any");
    store->hist_count = 0;
    store->adds = 0;
    store->undos = 0;
}

void game_copy(Game *dst, const Game *src) {
    copy_text(dst->id, ID_BUF, src->id);
    copy_text(dst->name, NAME_BUF, src->name);
    copy_text(dst->theme, THEME_BUF, src->theme);
    dst->minp = src->minp;
    dst->maxp = src->maxp;
    dst->dur = src->dur;
    dst->cx = src->cx;
    dst->rating = src->rating;
}

int index_of(const Store *store, const char *game_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->games[index].id, game_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Game *find_game(Store *store, const char *game_id) {
    int position = index_of(store, game_id);
    if (position < 0) {
        return NULL;
    }
    return &store->games[position];
}

const Game *find_game_const(const Store *store, const char *game_id) {
    int position = index_of(store, game_id);
    if (position < 0) {
        return NULL;
    }
    return &store->games[position];
}

int insert_game(Store *store, const Game *game) {
    if (store->count >= MAX_GAMES) {
        return 0;
    }
    game_copy(&store->games[store->count], game);
    store->count += 1;
    return 1;
}

int remove_game(Store *store, const char *game_id) {
    int position = index_of(store, game_id);
    int index = 0;
    if (position < 0) {
        return 0;
    }
    index = position;
    while (index + 1 < store->count) {
        store->games[index] = store->games[index + 1];
        index += 1;
    }
    store->count -= 1;
    return 1;
}

int game_count(const Store *store) {
    return store->count;
}
