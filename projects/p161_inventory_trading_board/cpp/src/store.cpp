#include "app.hpp"

Player::Player()
    : gold(0), revenue(0), spent(0), trades(0), rating_sum(0),
      rating_count(0) {}

Player::Player(const std::string &id, ll starting_gold)
    : pid(id), gold(starting_gold), revenue(0), spent(0), trades(0),
      rating_sum(0), rating_count(0) {}

ll Player::avg_x100() const {
    if (rating_count == 0) {
        return 0;
    }
    return (rating_sum * 100) / rating_count;
}

Listing::Listing()
    : price(0), qty(0) {}

Listing::Listing(const std::string &id, const std::string &who,
                 const std::string &label, const std::string &kind,
                 ll unit_price, ll amount)
    : item_id(id), owner(who), name(label), category(kind),
      price(unit_price), qty(amount) {}

bool Listing::active() const {
    return qty > 0;
}

Snapshot::Snapshot()
    : next_trade(1), trade_count(0), volume(0) {}

Board::Board()
    : start_gold(1000), next_trade(1), trade_count(0), volume(0) {}

void Board::reset(ll starting_gold) {
    start_gold = starting_gold;
    players.clear();
    listings.clear();
    next_trade = 1;
    trade_count = 0;
    volume = 0;
}

Player *Board::ensure_player(const std::string &pid) {
    auto found = players.find(pid);
    if (found != players.end()) {
        return &found->second;
    }
    Player player(pid, start_gold);
    auto placed = players.emplace(pid, player);
    return &placed.first->second;
}

Listing *Board::get_listing(const std::string &item_id) {
    auto found = listings.find(item_id);
    if (found == listings.end()) {
        return nullptr;
    }
    return &found->second;
}

void Board::add_listing(const Listing &listing) {
    listings[listing.item_id] = listing;
}

bool Board::remove_listing(const std::string &item_id) {
    return listings.erase(item_id) > 0;
}

std::vector<const Listing *> Board::active_listings() const {
    std::vector<const Listing *> result;
    for (auto it = listings.begin(); it != listings.end(); ++it) {
        if (it->second.active()) {
            result.push_back(&it->second);
        }
    }
    return result;
}

Snapshot Board::snapshot() const {
    Snapshot snap;
    snap.players = players;
    snap.listings = listings;
    snap.next_trade = next_trade;
    snap.trade_count = trade_count;
    snap.volume = volume;
    return snap;
}

void Board::restore(const Snapshot &snap) {
    players = snap.players;
    listings = snap.listings;
    next_trade = snap.next_trade;
    trade_count = snap.trade_count;
    volume = snap.volume;
}
