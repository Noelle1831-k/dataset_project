#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 INITIAL_BALANCE = 100000;
constexpr i64 FEE_BPS = 250;
constexpr i64 MAX_QTY = 1000;
constexpr i64 MAX_PRICE = 100000000;
constexpr i64 MIN_PRICE = 1;
constexpr i64 RATING_MIN = 1;
constexpr i64 RATING_MAX = 5;
constexpr i64 FILTER_DEFAULT_LIMIT = 5;
constexpr i64 FILTER_MAX_LIMIT = 50;
constexpr size_t MAX_PLAYERS = 64;
constexpr size_t MAX_LISTINGS = 128;
constexpr size_t MAX_JOURNAL = 256;

struct Player {
    std::string id;
    std::string flair;
    i64 balance = 0;
    i64 rating_sum = 0;
    int rating_count = 0;
};

struct Listing {
    std::string id;
    std::string seller;
    std::string item;
    std::string cat;
    i64 qty = 0;
    i64 price = 0;
};

struct Counter {
    i64 posted = 0;
    i64 removed = 0;
    i64 trades = 0;
    i64 gmv = 0;
    i64 fees = 0;
};

struct Registry {
    std::unordered_map<std::string, Player> players;
    std::unordered_map<std::string, Listing> listings;
    Counter counter;
};

struct Journal {
    std::deque<Registry> snaps;
};

struct Engine {
    Registry registry;
    Journal journal;
};

struct SearchRow {
    Listing listing;
    i64 rating = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_valid_id(const std::string &tok);
Status lex_decode_uint(const std::string &tok, i64 low, i64 high, i64 &out);
std::string lex_upper(const std::string &tok);

Player dom_make_player(const std::string &pid, const std::string &flair);
Listing dom_make_listing(const std::string &lid, const std::string &seller,
                         const std::string &item, const std::string &cat,
                         i64 qty, i64 price);
i64 dom_trade_cost(i64 price, i64 qty);
i64 dom_trade_fee(i64 cost);
bool dom_category_matches(const std::string &wanted, const std::string &actual);

Player *reg_player(Registry &reg, const std::string &pid);
Listing *reg_listing(Registry &reg, const std::string &lid);
void reg_add_player(Registry &reg, const Player &player);
void reg_add_listing(Registry &reg, const Listing &listing);
bool reg_drop_listing(Registry &reg, const std::string &lid);
size_t reg_player_count(const Registry &reg);
size_t reg_listing_count(const Registry &reg);
i64 reg_mean_bps(const Registry &reg, const std::string &pid);

void jrn_capture(Journal &journal, Registry &registry);
size_t jrn_depth(const Journal &journal);
bool jrn_can_replay(const Journal &journal, i64 steps);
size_t jrn_rollback(Journal &journal, Registry &registry, i64 steps, bool &ok);

i64 met_rating_bps(i64 total, i64 count);
std::vector<std::string> met_render_filter(const std::vector<SearchRow> &rows,
                                           size_t total);
std::string met_render_trade(const std::string &lid, i64 qty, i64 cost, i64 fee,
                             i64 net, i64 balance, i64 left);
std::string met_render_remove(const std::string &lid, i64 qty);
std::string met_render_rate(const std::string &pid, i64 score, int count, i64 mean);

std::vector<SearchRow> srch_query(Registry &reg, const std::string &cat,
                                  i64 max_price, i64 limit, size_t &total);
bool srch_less(const SearchRow &left, const SearchRow &right);

std::vector<std::string> ops_register(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_post(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_buy(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_remove(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_filter(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_rate(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> ops_rollback(Engine &eng, const std::vector<std::string> &tokens);

}  // namespace engine

#endif
