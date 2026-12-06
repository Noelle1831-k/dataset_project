#include "app.h"

void player_init(Player *player, const char *pid, ll gold) {
    memset(player, 0, sizeof(Player));
    copy_word(player->pid, pid);
    player->gold = gold;
}

ll player_avg_x100(const Player *player) {
    if (player->rating_count == 0) {
        return 0;
    }
    return (player->rating_sum * 100) / player->rating_count;
}

void listing_init(Listing *listing, const char *item_id, const char *owner,
                  const char *name, const char *category, ll price, ll qty) {
    memset(listing, 0, sizeof(Listing));
    copy_word(listing->item_id, item_id);
    copy_word(listing->owner, owner);
    copy_word(listing->name, name);
    copy_word(listing->category, category);
    listing->price = price;
    listing->qty = qty;
}

bool listing_active(const Listing *listing) {
    return listing->qty > 0;
}

void game_reset(GameState *state) {
    memset(state, 0, sizeof(GameState));
    state->next_trade = 1;
}

Player *game_ensure_player(GameState *state, const char *pid, ll gold) {
    int i = 0;
    while (i < state->player_count) {
        if (strcmp(state->players[i].pid, pid) == 0) {
            return &state->players[i];
        }
        i++;
    }
    if (state->player_count >= MAX_PLAYERS) {
        return NULL;
    }
    Player *player = &state->players[state->player_count];
    player_init(player, pid, gold);
    state->player_count++;
    return player;
}

Listing *game_find_listing(GameState *state, const char *item_id) {
    int i = 0;
    while (i < state->listing_count) {
        if (strcmp(state->listings[i].item_id, item_id) == 0) {
            return &state->listings[i];
        }
        i++;
    }
    return NULL;
}

bool game_add_listing(GameState *state, const Listing *listing) {
    if (state->listing_count >= MAX_LISTINGS) {
        return false;
    }
    state->listings[state->listing_count] = *listing;
    state->listing_count++;
    return true;
}

bool game_remove_listing(GameState *state, const char *item_id) {
    int i = 0;
    while (i < state->listing_count) {
        if (strcmp(state->listings[i].item_id, item_id) == 0) {
            int j = i;
            while (j + 1 < state->listing_count) {
                state->listings[j] = state->listings[j + 1];
                j++;
            }
            state->listing_count--;
            return true;
        }
        i++;
    }
    return false;
}

void board_init(Board *board) {
    memset(board, 0, sizeof(Board));
    board->start_gold = 1000;
    game_reset(&board->state);
    history_init(&board->history);
}

void board_reset(Board *board, ll gold) {
    board->start_gold = gold;
    game_reset(&board->state);
    history_clear(&board->history);
}

void board_clear(Board *board) {
    history_clear(&board->history);
}
