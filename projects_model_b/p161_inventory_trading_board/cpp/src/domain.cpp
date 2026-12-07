#include "common.hpp"

namespace engine {
using namespace std;

Player dom_make_player(const string &pid, const string &flair) {
    // A trader starts with the fixed opening purse and no ratings.
    Player player;
    player.id = pid;
    player.flair = flair;
    player.balance = INITIAL_BALANCE;
    player.rating_sum = 0;
    player.rating_count = 0;
    return player;
}

Listing dom_make_listing(const string &lid, const string &seller,
                         const string &item, const string &cat,
                         i64 qty, i64 price) {
    Listing listing;
    listing.id = lid;
    listing.seller = seller;
    listing.item = item;
    listing.cat = cat;
    listing.qty = qty;
    listing.price = price;
    return listing;
}

i64 dom_trade_cost(i64 price, i64 qty) {
    // Exact positive integer product; far below the 53-bit JS ceiling.
    return price * qty;
}

i64 dom_trade_fee(i64 cost) {
    // Floor of a non-negative basis-point fee with explicit sign safety.
    return (cost * FEE_BPS) / 10000;
}

bool dom_category_matches(const string &wanted, const string &actual) {
    // "*" is the board-wide wildcard category.
    return wanted == "*" || wanted == actual;
}

}  // namespace engine
