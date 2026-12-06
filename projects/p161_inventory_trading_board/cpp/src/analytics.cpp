#include "app.hpp"

std::string stats_report(Board &board,
                         const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    std::vector<const Listing *> active = board.active_listings();
    std::vector<ll> prices;
    ll total_qty = 0;
    ll total_value = 0;
    for (const Listing *listing : active) {
        prices.push_back(listing->price);
        total_qty += listing->qty;
        total_value += listing->price * listing->qty;
    }
    std::sort(prices.begin(), prices.end());
    ll avg_price = 0;
    if (!prices.empty()) {
        ll sum = 0;
        for (ll price : prices) {
            sum += price;
        }
        avg_price = sum / static_cast<ll>(prices.size());
    }
    ll median_price = 0;
    if (!prices.empty()) {
        std::size_t index = (prices.size() - 1) / 2;
        median_price = prices[index];
    }
    std::map<std::string, bool> owners;
    for (const Listing *listing : active) {
        owners[listing->owner] = true;
    }
    std::string output = "STATS listings=" +
        std::to_string(active.size()) + " qty=" + std::to_string(total_qty) +
        " value=" + std::to_string(total_value) + " avg_price=" +
        std::to_string(avg_price) + " median_price=" +
        std::to_string(median_price) + " sellers=" +
        std::to_string(owners.size()) + " trades=" +
        std::to_string(board.trade_count) + " volume=" +
        std::to_string(board.volume) + " players=" +
        std::to_string(board.players.size());
    return output;
}
