#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

const int MAX_MONEY = 1000000000;
const int MAX_PRICE = 10000000;
const int MAX_UNITS = 1000000;
const int HISTORY_LIMIT = 200;
const std::size_t MAX_NAME = 24;

struct Product {
    int sku;
    std::string name;
    long long price;
    long long cost;
    int stock;
    int sold;
    long long revenue;
    std::string category;
};

struct Store {
    long long cash;
    int capacity;
    int turn;
    int awareness;
    std::map<int, Product> products;
    long long overheadPaid;
    long long marketingSpent;
};

struct History {
    std::vector<Store> frames;
};

int categoryFactor(const std::string &category);
bool isKnownCategory(const std::string &category);

Store makeStore(long long cash, int capacity);
Product makeProduct(int sku, const std::string &name, long long price,
                    long long cost, int stock, const std::string &category);
int totalStock(const Store &store);
int freeCapacity(const Store &store);
Product *findProduct(Store &store, int sku);
const Product *findProduct(const Store &store, int sku);
void pushSnapshot(History &history, const Store &store);
bool rollback(History &history, Store &store);
int historyDepth(const History &history);
void clearHistory(History &history);

std::vector<std::string> tokenizeLine(const std::string &line);
bool isKnownCommand(const std::string &verb);
bool parseInteger(const std::string &token, long long low, long long high,
                  const std::string &code, long long &value, std::string &err);
bool parseWord(const std::string &token, std::size_t maxLen, std::string &value,
               std::string &err);
bool expectArgs(const std::vector<std::string> &args, std::size_t count,
                std::string &err);

bool applyAdd(Store &store, int sku, const std::string &name, long long price,
              long long cost, int stock, const std::string &category,
              std::vector<std::string> &out, std::string &err);
bool applyPrice(Store &store, int sku, long long price,
                std::vector<std::string> &out, std::string &err);
bool applyBuy(Store &store, int sku, int qty,
              std::vector<std::string> &out, std::string &err);
bool applyMarket(Store &store, long long budget,
                 std::vector<std::string> &out, std::string &err);
bool applyStep(Store &store, std::vector<std::string> &out, std::string &err);
int demandFor(const Product &product, int awareness);

std::vector<const Product *> listProducts(const Store &store);
std::vector<const Product *> listCategory(const Store &store,
                                          const std::string &category);
long long totalUnits(const std::vector<const Product *> &products);
int countInStock(const std::vector<const Product *> &products);
long long inventoryValue(const std::vector<const Product *> &products);
long long cogsFor(const std::vector<const Product *> &products);
long long averagePrice(const std::vector<const Product *> &products);
int bestSku(const std::vector<const Product *> &products);

bool productComesFirst(const Product *left, const Product *right);
std::vector<std::string> rankProducts(const std::vector<const Product *> &products,
                                      int limit);
const Product *leader(const std::vector<const Product *> &products);

std::vector<std::string> statsLines(const Store &store,
                                    const std::vector<const Product *> &products);

#endif
