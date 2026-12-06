#pragma once
#include <string>
#include <vector>

using ll = long long;

namespace backup {
constexpr ll MAX_SIZE = 1000000000LL;
constexpr ll MAX_ITEMS = 2000000000LL;
constexpr ll MOD_CHECKSUM = 1000003LL;

struct Snap {
    int sid;
    std::string kind;
    ll items;
    ll logical;
    ll stored;
    int parent;
    std::string origin;
    ll savings() const;
    std::string label() const;
};

struct Volume {
    std::string vid;
    int num;
    std::string name;
    ll size;
    int comp;
    std::vector<Snap> snaps;
    int ratio() const;
    bool has_full() const;
    void totals(ll &logical, ll &stored) const;
    ll savings() const;
};

bool parse_uint(const std::string &text, ll &result);
ll stored_bytes(ll logical, int ratio);
ll compression_gain(ll size, int ratio);
bool restore_cost(const std::vector<Snap> &snaps, ll sid, ll &cost);
ll checksum(ll cost, ll logical);
int limit_clamp(ll limit, ll &cap);
const Volume *rank_best(const std::vector<const Volume *> &volumes);
std::string join_tokens(const std::vector<std::string> &tokens);
void split_tokens(const std::string &line, std::vector<std::string> &tokens);
} // namespace backup
