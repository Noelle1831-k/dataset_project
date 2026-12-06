#include "app.hpp"

namespace {
constexpr ll MAX_PRICE = 1000000000LL;
constexpr ll MAX_QTY = 1000000000LL;
}

std::string add_listing(Board &board, History &history,
                        const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARG";
    }
    const std::string &item_id = args[0];
    const std::string &owner = args[1];
    const std::string &name = args[2];
    const std::string &category = args[5];
    if (!valid_word(item_id) || !valid_word(owner) ||
        !valid_word(name) || !valid_word(category)) {
        return "ERR ARG";
    }
    ll price = 0;
    ll qty = 0;
    if (!bounded_int(args[3], 0, MAX_PRICE, price) ||
        !bounded_int(args[4], 1, MAX_QTY, qty)) {
        return "ERR ARG";
    }
    if (board.get_listing(item_id) != nullptr) {
        return "ERR EXISTS";
    }
    history.record(board);
    board.ensure_player(owner);
    Listing listing(item_id, owner, name, category, price, qty);
    board.add_listing(listing);
    return "OK ADD " + item_id;
}

std::string update_listing(Board &board, History &history,
                           const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    ll price = 0;
    ll qty = 0;
    if (!valid_word(args[0]) ||
        !bounded_int(args[1], 0, MAX_PRICE, price) ||
        !bounded_int(args[2], 0, MAX_QTY, qty)) {
        return "ERR ARG";
    }
    Listing *listing = board.get_listing(args[0]);
    if (listing == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.record(board);
    listing->price = price;
    listing->qty = qty;
    return "OK UPDATE " + args[0];
}

std::string delete_listing(Board &board, History &history,
                           const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!valid_word(args[0])) {
        return "ERR ARG";
    }
    if (board.get_listing(args[0]) == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.record(board);
    board.remove_listing(args[0]);
    return "OK DEL " + args[0];
}

std::string buy_listing(Board &board, History &history,
                        const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    ll qty = 0;
    if (!valid_word(args[0]) || !valid_word(args[1]) ||
        !bounded_int(args[2], 1, MAX_QTY, qty)) {
        return "ERR ARG";
    }
    Listing *listing = board.get_listing(args[0]);
    if (listing == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (!listing->active() || qty > listing->qty) {
        return "ERR QTY";
    }
    if (args[1] == listing->owner) {
        return "ERR SELF";
    }
    Player *buyer = nullptr;
    auto found = board.players.find(args[1]);
    ll buyer_gold = board.start_gold;
    if (found != board.players.end()) {
        buyer = &found->second;
        buyer_gold = buyer->gold;
    }
    ll total = listing->price * qty;
    if (total > buyer_gold) {
        return "ERR GOLD";
    }
    history.record(board);
    if (buyer == nullptr) {
        buyer = board.ensure_player(args[1]);
    }
    Player *seller = board.ensure_player(listing->owner);
    buyer->gold -= total;
    buyer->spent += total;
    buyer->trades += 1;
    seller->gold += total;
    seller->revenue += total;
    seller->trades += 1;
    listing->qty -= qty;
    board.trade_count += 1;
    board.volume += total;
    board.next_trade += 1;
    return "OK BUY " + args[0] + " " + std::to_string(qty) + " " +
           std::to_string(total) + " " + std::to_string(buyer->gold);
}

std::string rate_player(Board &board, History &history,
                        const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    ll score = 0;
    if (!valid_word(args[0]) || !bounded_int(args[1], 1, 5, score)) {
        return "ERR ARG";
    }
    auto found = board.players.find(args[0]);
    if (found == board.players.end()) {
        return "ERR NOT_FOUND";
    }
    history.record(board);
    Player *player = &found->second;
    player->rating_sum += score;
    player->rating_count += 1;
    return "OK RATE " + args[0] + " " +
           std::to_string(player->avg_x100());
}
