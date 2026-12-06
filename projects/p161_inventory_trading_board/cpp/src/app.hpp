#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using ll = long long;

struct Player {
    std::string pid;
    ll gold;
    ll revenue;
    ll spent;
    ll trades;
    ll rating_sum;
    ll rating_count;
    Player();
    Player(const std::string &id, ll starting_gold);
    ll avg_x100() const;
};

struct Listing {
    std::string item_id;
    std::string owner;
    std::string name;
    std::string category;
    ll price;
    ll qty;
    Listing();
    Listing(const std::string &id, const std::string &who,
            const std::string &label, const std::string &kind,
            ll unit_price, ll amount);
    bool active() const;
};

struct Snapshot {
    std::map<std::string, Player> players;
    std::map<std::string, Listing> listings;
    ll next_trade;
    ll trade_count;
    ll volume;
    Snapshot();
};

class Board {
public:
    ll start_gold;
    std::map<std::string, Player> players;
    std::map<std::string, Listing> listings;
    ll next_trade;
    ll trade_count;
    ll volume;
    Board();
    void reset(ll starting_gold);
    Player *ensure_player(const std::string &pid);
    Listing *get_listing(const std::string &item_id);
    void add_listing(const Listing &listing);
    bool remove_listing(const std::string &item_id);
    std::vector<const Listing *> active_listings() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

class History {
public:
    std::vector<Snapshot> snapshots;
    void clear();
    void record(const Board &board);
    std::size_t depth() const;
    std::string undo(Board &board, const std::vector<std::string> &args);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, ll &value);
bool bounded_int(const std::string &token, ll low, ll high, ll &value);
bool valid_word(const std::string &token);
std::string lower_ascii(const std::string &text);
int compare_ids(const std::string &left, const std::string &right);

std::string add_listing(Board &board, History &history,
                        const std::vector<std::string> &args);
std::string update_listing(Board &board, History &history,
                           const std::vector<std::string> &args);
std::string delete_listing(Board &board, History &history,
                           const std::vector<std::string> &args);
std::string buy_listing(Board &board, History &history,
                        const std::vector<std::string> &args);
std::string rate_player(Board &board, History &history,
                        const std::vector<std::string> &args);

std::string search_listings(Board &board,
                            const std::vector<std::string> &args);
std::string rank_sellers(Board &board,
                         const std::vector<std::string> &args);
std::string stats_report(Board &board,
                         const std::vector<std::string> &args);
std::string dispatch(Board &board, History &history,
                     const std::vector<std::string> &tokens);

#endif
