#include "app.hpp"

using namespace std;

static bool rankLess(const Product *left, const Product *right) {
    long long profitLeft = productProfit(*left);
    long long profitRight = productProfit(*right);
    if (profitLeft != profitRight) {
        return profitLeft > profitRight;
    }
    if (left->sold != right->sold) {
        return left->sold > right->sold;
    }
    return left->id < right->id;
}

vector<RankedProduct> topProducts(const Store &store, int limit,
                                  const string &category) {
    vector<const Product *> candidates;
    for (const Product &product : store.products) {
        if (category == "*" || product.category == category) {
            candidates.push_back(&product);
        }
    }
    sort(candidates.begin(), candidates.end(), rankLess);
    vector<RankedProduct> result;
    for (const Product *product : candidates) {
        if (static_cast<int>(result.size()) >= limit) {
            break;
        }
        RankedProduct entry;
        entry.product = product;
        entry.profit = productProfit(*product);
        result.push_back(entry);
    }
    return result;
}
