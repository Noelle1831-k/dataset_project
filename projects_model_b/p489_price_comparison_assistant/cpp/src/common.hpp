#ifndef PRICE_ASSISTANT_COMMON_HPP
#define PRICE_ASSISTANT_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Dup,
    Syntax,
    History,
    Unknown
};

struct Offer {
    std::string offerId;
    std::string productId;
    std::string retailer;
    i64 price = 0;
    i64 shipping = 0;
    i64 stock = 0;
    i64 rating = 0;
    i64 rev = 1;

    i64 landed() const { return price + shipping; }
    i64 score() const { return (rating * 1000000LL) / landed(); }
};

using Snapshot = std::vector<Offer>;

struct CommandResult {
    Status status = Status::Ok;
    std::vector<std::string> lines;
    bool stop = false;
};

namespace lex {
std::vector<std::string> tokenize(const std::string &line);
std::string normalizeCommand(const std::string &raw);
bool parseInt(const std::string &raw, i64 &value);
bool splitPair(const std::string &token, std::string &key, std::string &value);
bool validIdent(const std::string &raw, std::size_t maxLen);
bool tokenBudgetOk(const std::vector<std::string> &tokens);
}  // namespace lex

namespace domain {
inline constexpr std::size_t kOfferIdMax = 24;
inline constexpr std::size_t kProductIdMax = 24;
inline constexpr std::size_t kRetailerMax = 16;
inline constexpr i64 kPriceMin = 1;
inline constexpr i64 kPriceMax = 100000000;
inline constexpr i64 kShipMin = 0;
inline constexpr i64 kShipMax = 1000000;
inline constexpr i64 kStockMin = 0;
inline constexpr i64 kStockMax = 1000000;
inline constexpr i64 kRatingMin = 0;
inline constexpr i64 kRatingMax = 10000;
Status parseBounded(const std::string &raw, i64 low, i64 high, i64 &value);
Status buildOffer(const std::vector<std::string> &tokens, Offer &offer);
std::string formatOffer(const Offer &offer);
const char *code(Status status);
}  // namespace domain

class Registry {
public:
    bool has(const std::string &offerId) const;
    const Offer *find(const std::string &offerId) const;
    void add(const Offer &offer);
    void save(const Offer &offer);
    bool remove(const std::string &offerId);
    std::size_t size() const;
    std::vector<Offer> all() const;
    std::vector<Offer> forProduct(const std::string &productId) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
    std::pair<std::size_t, std::size_t> counts(const std::vector<Offer> &offers) const;

private:
    std::unordered_map<std::string, Offer> offers_;
};

class Journal {
public:
    void capture(const Registry &registry);
    std::size_t count() const;
    Status rollback(Registry &registry, i64 steps, std::size_t &remaining);
    void clear();

private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    CommandResult registerOffer(const std::vector<std::string> &tokens);
    CommandResult updateOffer(const std::vector<std::string> &tokens);
    CommandResult removeOffer(const std::vector<std::string> &tokens);
    CommandResult rollback(const std::vector<std::string> &tokens);

private:
    Registry &registry_;
    Journal &journal_;
};

class SearchEngine {
public:
    explicit SearchEngine(const Registry &registry);
    CommandResult filter(const std::vector<std::string> &tokens) const;
    CommandResult compare(const std::vector<std::string> &tokens) const;

private:
    const Registry &registry_;
};

class ReportEngine {
public:
    explicit ReportEngine(const Registry &registry);
    CommandResult report(const std::vector<std::string> &tokens) const;
    static i64 meanLanded(const std::vector<i64> &landed);
    static i64 medianLanded(const std::vector<i64> &landed);
    static i64 p90Landed(const std::vector<i64> &landed);
    static i64 averageRating(const std::vector<Offer> &offers);
    static i64 outlierCount(const std::vector<i64> &landed);

private:
    const Registry &registry_;
};

CommandResult dispatch(const std::string &command,
                       const std::vector<std::string> &args,
                       OperationEngine &operations,
                       const SearchEngine &search,
                       const ReportEngine &reports);

}  // namespace engine

#endif
