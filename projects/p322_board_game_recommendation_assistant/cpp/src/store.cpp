#include "app.hpp"

using namespace std;

Store new_store() {
    Store store;
    store.pref_players = 4;
    store.pref_dur = 60;
    store.pref_cx = 3;
    store.pref_theme = "any";
    store.adds = 0;
    store.undos = 0;
    return store;
}

Game clone_game(const Game &game) {
    Game copy;
    copy.id = game.id;
    copy.name = game.name;
    copy.minp = game.minp;
    copy.maxp = game.maxp;
    copy.dur = game.dur;
    copy.cx = game.cx;
    copy.rating = game.rating;
    copy.theme = game.theme;
    return copy;
}

int index_of(const Store &store, const string &game_id) {
    for (size_t i = 0; i < store.games.size(); i += 1) {
        if (store.games[i].id == game_id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

const Game *find_game(const Store &store, const string &game_id) {
    int position = index_of(store, game_id);
    if (position < 0) {
        return 0;
    }
    return &store.games[static_cast<size_t>(position)];
}

Game *find_game_mut(Store &store, const string &game_id) {
    int position = index_of(store, game_id);
    if (position < 0) {
        return 0;
    }
    return &store.games[static_cast<size_t>(position)];
}

bool insert_game(Store &store, const Game &game) {
    if (static_cast<int>(store.games.size()) >= MAX_GAMES) {
        return false;
    }
    store.games.push_back(clone_game(game));
    return true;
}

bool remove_game(Store &store, const string &game_id) {
    int position = index_of(store, game_id);
    if (position < 0) {
        return false;
    }
    store.games.erase(store.games.begin() + position);
    return true;
}

int game_count(const Store &store) {
    return static_cast<int>(store.games.size());
}
