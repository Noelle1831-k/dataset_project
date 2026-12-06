#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

static const long long MAX_PRICE = 100000000LL;
static const long long MAX_STOCK = 1000000LL;
static const int MAX_RATING = 10000;
static const int MAX_STARS = 5;

struct Product {
    std::string id;
    std::string name;
    std::string category;
    long long price = 0;
    int rating = 0;
    int stock = 0;
    int reviews = 0;
    int review_sum = 0;
    std::map<std::string, long long> offers;
};

struct Snapshot {
    std::string action;
    std::string id;
    bool existed = false;
    Product product;
};

struct State {
    std::map<std::string, Product> products;
    std::vector<Snapshot> history;
};

struct OfferRow {
    std::string retailer;
    long long price = 0;
};

struct Stats {
    long long count = 0;
    long long min_price = 0;
    long long max_price = 0;
    long long avg_price = 0;
    long long median_price = 0;
    long long avg_rating = 0;
    long long offers = 0;
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
long long parseBounded(const std::string &text, long long low, long long high, std::string &error);
bool parseStars(const std::string &text, int &value, std::string &error);
bool requireArity(const std::vector<std::string> &tokens, std::size_t count);

State createStore();
Product makeProduct(const std::string &id, const std::string &name, const std::string &category,
                    long long price, int rating, int stock);
bool hasProduct(const State &state, const std::string &id);
Product *getProduct(State &state, const std::string &id);
void putProduct(State &state, const std::string &id, const Product &product);
bool dropProduct(State &state, const std::string &id);
Product cloneProduct(const Product &product);
long long bestPrice(const Product &product);
long long worstPrice(const Product &product);
std::size_t offerCount(const Product &product);
long long reviewAvgBp(const Product &product);
long long effectiveRating(const Product &product);

void record(State &state, const std::string &action, const std::string &id, const Product *snapshot);
bool undo(State &state, Snapshot &entry);

std::string addProduct(State &state, const std::vector<std::string> &tokens);
std::string applyReview(State &state, const std::vector<std::string> &tokens);
std::string applyOffer(State &state, const std::vector<std::string> &tokens);
std::string applyUpdate(State &state, const std::vector<std::string> &tokens);
std::string applyDelete(State &state, const std::vector<std::string> &tokens);

bool inCategory(const Product &product, const std::string &category);
bool isVisible(const Product &product);
std::vector<Product *> eligible(State &state, const std::string &category);
std::vector<Product *> search(State &state, const std::string &keyword);
std::vector<Product *> filterRange(State &state, const std::string &category,
                                   long long min_price, long long max_price, long long min_rating);
std::vector<OfferRow> offerRows(const Product &product);
long long totalOffers(State &state, const std::string &category);

long long compositeScore(const Product &product);
void searchOrder(std::vector<Product *> &pool);
void filterOrder(std::vector<Product *> &pool);
std::vector<Product *> topProducts(State &state, long long limit, const std::string &category);

Stats summarize(State &state, const std::string &category);
std::string statsLine(State &state, const std::string &category);

void dispatch(State &state, const std::vector<std::string> &tokens, std::vector<std::string> &out);
int runEngine();
