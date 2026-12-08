#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <array>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kMaxBudget = 1000000000000LL;
constexpr i64 kMaxAmount = 1000000000000LL;
constexpr std::size_t kMaxId = 16;
constexpr std::size_t kMaxName = 20;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Product, Policy, Budget, Syntax };

enum ProductIndex { kdBond = 0, kCash = 1, kEquity = 2, kFund = 3 };

struct Product {
    const char *code;
    int risk;
    i64 bps;
};

extern const std::array<Product, 4> kProducts;

struct Client {
    std::string cid;
    std::string name;
    i64 budget = 0;
    int risk = 0;
    std::array<i64, 4> alloc{};
};

struct Registry {
    std::unordered_map<std::string, Client> clients;
};

struct Snapshot {
    std::vector<Client> clients;
};

struct Journal {
    std::vector<Snapshot> entries;
};

struct Result {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct FilterSpec {
    bool hasRisk = false;
    int risk = 0;
    bool hasMin = false;
    i64 minBudget = 0;
    bool hasMax = false;
    i64 maxBudget = 0;
    bool hasProduct = false;
    int product = 0;
    std::string sort = "id";
    bool hasLimit = false;
    int limit = 0;
};

struct ScoreStats {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 top = 0;
};

using FieldMap = std::map<std::string, std::string>;

Status lex_split(const std::string &line, std::vector<std::string> &tokens);
Status lex_command(const std::vector<std::string> &tokens, std::string &command);
Status lex_parse_int(const std::string &raw, i64 low, i64 high, i64 &value);
Status lex_fields(const std::vector<std::string> &tokens,
                  const std::set<std::string> &allowed, FieldMap &fields);
Status lex_require(const FieldMap &fields, std::initializer_list<const char *> required);
Status lex_ident(const std::string &raw, std::size_t maxLen, bool allowDash,
                 std::string &value);

Status dom_build(const FieldMap &fields, Client &client);
i64 dom_invested(const Client &client);
i64 dom_free(const Client &client);
i64 dom_gain(const Client &client);
i64 dom_score(const Client &client);
int dom_risk_index(const std::string &name);
int dom_product_index(const std::string &name);
bool dom_compatible(int clientRisk, int productIndex);

void reg_init(Registry &registry);
Status reg_add(Registry &registry, const Client &client);
Client *reg_find(Registry &registry, const std::string &cid);
const Client *reg_find(const Registry &registry, const std::string &cid);
int reg_count(const Registry &registry);
std::vector<const Client *> reg_ordered(const Registry &registry);
Snapshot reg_snapshot(const Registry &registry);
void reg_restore(Registry &registry, const Snapshot &snapshot);

void jrn_record(Journal &journal, const Snapshot &snapshot);
int jrn_size(const Journal &journal);
bool jrn_empty(const Journal &journal);
int jrn_rollback(Journal &journal, Registry &registry, int steps);

Result ops_register(Registry &registry, Journal &journal, const FieldMap &fields);
Result ops_advise(Registry &registry, Journal &journal, const FieldMap &fields);

bool srch_match(const Client &client, const FilterSpec &spec);
std::vector<const Client *> srch_filter(const Registry &registry, const FilterSpec &spec);
std::vector<const Client *> srch_top(const Registry &registry, int k);

i64 met_weighted_yield(const Client &client);
ScoreStats met_stats(const std::vector<const Client *> &clients);
std::string met_client_line(const Client &client);
std::vector<std::string> met_report(const Client &client);
std::string met_stats_line(const ScoreStats &stats);
const char *met_status_text(Status status);

}  // namespace engine

#endif  // ENGINE_COMMON_HPP
