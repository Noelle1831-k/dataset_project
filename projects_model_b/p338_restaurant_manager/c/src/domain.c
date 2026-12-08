#include "common.h"

static bool dom_valid_id(const char *id) {
    size_t index, length = strlen(id);
    if (length < 1 || length > 8) return false;
    for (index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)id[index]) && id[index] != '_' && id[index] != '-') return false;
    }
    return true;
}

Game dom_make_game(int64_t budget, int64_t seats, bool initialized) {
    Game game;
    memset(&game, 0, sizeof(game));
    game.initialized = initialized;
    game.budget = budget;
    game.seats = seats;
    game.reputation = 500;
    return game;
}

void dom_reset(Game *game, int64_t budget, int64_t seats) {
    *game = dom_make_game(budget, seats, true);
}

int64_t dom_clamp_rep(int64_t value) {
    if (value < 0) return 0;
    if (value > 1000) return 1000;
    return value;
}

StatusCode dom_make_staff(Staff *out, const char *id, int64_t skill, int64_t wage) {
    if (!dom_valid_id(id)) return ST_BAD_ARG;
    if (skill < 0 || skill > 100 || wage < 0 || wage > 1000) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    out->skill = skill;
    out->wage = wage;
    return ST_OK;
}

StatusCode dom_make_menu(MenuItem *out, const char *id, int64_t price, int64_t cost, int64_t quality) {
    if (!dom_valid_id(id)) return ST_BAD_ARG;
    if (price < 1 || price > 1000 || cost < 0 || cost > 1000 || quality < 0 || quality > 100) return ST_RANGE;
    if (cost > price) return ST_POLICY;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    out->price = price;
    out->cost = cost;
    out->quality = quality;
    return ST_OK;
}
