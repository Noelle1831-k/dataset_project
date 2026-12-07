#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

constexpr long long MAX_CASH = 1000000000000LL;
constexpr long long MAX_PRICE = 1000000000LL;
constexpr long long MAX_STOCK = 10000LL;
constexpr long long MAX_DAYS = 365LL;
constexpr long long MAX_HISTORY = 1000LL;
constexpr int MAX_PRODUCTS = 50;

struct ParseResult {
    long long value;
    std::string err;
};

struct Product {
    std::string id;
    std::string name;
    std::string category;
    long long cost = 0;
    long long price = 0;
    long long stock = 0;
    long long promo = 0;
    long long sold = 0;
    long long revenue = 0;
};

struct Snapshot {
    long long cash = 0;
    long long fees = 0;
    int capacity = 0;
    long long fee = 0;
    std::vector<Product> products;
};

struct Store {
    bool ready = false;
    long long cash = 0;
    long long fees = 0;
    int capacity = 0;
    long long fee = 0;
    std::vector<Product> products;
    std::vector<Snapshot> history;
};

struct AdvanceSummary {
    long long sold = 0;
    long long revenue = 0;
    long long fees = 0;
};

struct RankedProduct {
    const Product *product;
    long long profit;
};

struct QueryResult {
    std::vector<std::string> lines;
    std::string err;
};

std::vector<std::string> splitLine(const std::string &line);
bool isWord(const std::string &text);
ParseResult parseInteger(const std::string &token, long long low, long long high);
std::string asError(const std::string &code);

Store emptyStore();
Store createStore(long long cash, int capacity, long long fee);
long long effectivePrice(const Product &product);
long long productProfit(const Product &product);
int findProduct(const Store &store, const std::string &productId);
Snapshot makeSnapshot(const Store &store);
void restoreSnapshot(Store &store, const Snapshot &snap);

void trimHistory(std::vector<Snapshot> &history);
void recordSnapshot(Store &store);
int historyDepth(const Store &store);
std::string undoLast(Store &store, int count);

std::string addProduct(Store &store, const std::string &productId,
                       const std::string &name, const std::string &category,
                       long long cost, long long price, long long stock);
std::string updateProduct(Store &store, const std::string &productId,
                          long long price, long long stock, long long promo);
std::string deleteProduct(Store &store, const std::string &productId);
AdvanceSummary advanceDays(Store &store, int days);

std::vector<RankedProduct> topProducts(const Store &store, int limit,
                                       const std::string &category);
std::string formatStats(const Store &store);
std::vector<std::string> formatRows(const std::vector<const Product *> &rows);
QueryResult runQuery(const Store &store, const std::vector<std::string> &args);

#endif
