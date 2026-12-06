#include "app.h"

#define MAX_PRICE 1000000000LL
#define MAX_QTY 1000000000LL

void cmd_add(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
             char *out, size_t cap) {
    if (argc != 7) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    if (!valid_word(tokens[1]) || !valid_word(tokens[2]) ||
        !valid_word(tokens[3]) || !valid_word(tokens[6])) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll price = 0;
    ll qty = 0;
    if (!bounded_int(tokens[4], 0, MAX_PRICE, &price) ||
        !bounded_int(tokens[5], 1, MAX_QTY, &qty)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    if (game_find_listing(&board->state, tokens[1]) != NULL) {
        output_set(out, cap, "ERR EXISTS");
        return;
    }
    if (board->state.listing_count >= MAX_LISTINGS) {
        output_set(out, cap, "ERR RANGE");
        return;
    }
    history_record(&board->history, &board->state);
    game_ensure_player(&board->state, tokens[2], board->start_gold);
    Listing listing;
    listing_init(&listing, tokens[1], tokens[2], tokens[3], tokens[6],
                 price, qty);
    game_add_listing(&board->state, &listing);
    snprintf(out, cap, "OK ADD %s", tokens[1]);
}

void cmd_update(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 4) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll price = 0;
    ll qty = 0;
    if (!valid_word(tokens[1]) ||
        !bounded_int(tokens[2], 0, MAX_PRICE, &price) ||
        !bounded_int(tokens[3], 0, MAX_QTY, &qty)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    Listing *listing = game_find_listing(&board->state, tokens[1]);
    if (listing == NULL) {
        output_set(out, cap, "ERR NOT_FOUND");
        return;
    }
    history_record(&board->history, &board->state);
    listing->price = price;
    listing->qty = qty;
    snprintf(out, cap, "OK UPDATE %s", tokens[1]);
}

void cmd_delete(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 2) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    if (!valid_word(tokens[1])) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    if (game_find_listing(&board->state, tokens[1]) == NULL) {
        output_set(out, cap, "ERR NOT_FOUND");
        return;
    }
    history_record(&board->history, &board->state);
    game_remove_listing(&board->state, tokens[1]);
    snprintf(out, cap, "OK DEL %s", tokens[1]);
}

void cmd_buy(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
             char *out, size_t cap) {
    if (argc != 4) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll qty = 0;
    if (!valid_word(tokens[1]) || !valid_word(tokens[2]) ||
        !bounded_int(tokens[3], 1, MAX_QTY, &qty)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    Listing *listing = game_find_listing(&board->state, tokens[1]);
    if (listing == NULL) {
        output_set(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (!listing_active(listing) || qty > listing->qty) {
        output_set(out, cap, "ERR QTY");
        return;
    }
    if (strcmp(tokens[2], listing->owner) == 0) {
        output_set(out, cap, "ERR SELF");
        return;
    }
    Player *buyer = NULL;
    int i = 0;
    while (i < board->state.player_count) {
        if (strcmp(board->state.players[i].pid, tokens[2]) == 0) {
            buyer = &board->state.players[i];
            break;
        }
        i++;
    }
    ll buyer_gold = buyer == NULL ? board->start_gold : buyer->gold;
    ll total = listing->price * qty;
    if (total > buyer_gold) {
        output_set(out, cap, "ERR GOLD");
        return;
    }
    history_record(&board->history, &board->state);
    if (buyer == NULL) {
        buyer = game_ensure_player(&board->state, tokens[2],
                                   board->start_gold);
    }
    Player *seller = game_ensure_player(&board->state, listing->owner,
                                        board->start_gold);
    buyer->gold -= total;
    buyer->spent += total;
    buyer->trades++;
    seller->gold += total;
    seller->revenue += total;
    seller->trades++;
    listing->qty -= qty;
    board->state.trade_count++;
    board->state.volume += total;
    board->state.next_trade++;
    snprintf(out, cap, "OK BUY %s %lld %lld %lld", tokens[1], qty,
             total, buyer->gold);
}

void cmd_rate(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap) {
    if (argc != 3) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll score = 0;
    if (!valid_word(tokens[1]) || !bounded_int(tokens[2], 1, 5, &score)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    Player *player = NULL;
    int i = 0;
    while (i < board->state.player_count) {
        if (strcmp(board->state.players[i].pid, tokens[1]) == 0) {
            player = &board->state.players[i];
            break;
        }
        i++;
    }
    if (player == NULL) {
        output_set(out, cap, "ERR NOT_FOUND");
        return;
    }
    history_record(&board->history, &board->state);
    player->rating_sum += score;
    player->rating_count++;
    snprintf(out, cap, "OK RATE %s %lld", tokens[1],
             player_avg_x100(player));
}
