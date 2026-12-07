#include "app.hpp"

using namespace std;

static long long medianPrice(const vector<Product> &products) {
    if (products.empty()) {
        return 0;
    }
    vector<long long> prices;
    for (const Product &product : products) {
        prices.push_back(product.price);
    }
    sort(prices.begin(), prices.end());
    size_t middle = prices.size() / 2;
    if (prices.size() % 2 == 1) {
        return prices[middle];
    }
    return (prices[middle - 1] + prices[middle]) / 2;
}

string formatStats(const Store &store) {
    const vector<Product> &products = store.products;
    long long totalStock = 0;
    long long totalSold = 0;
    long long totalRevenue = 0;
    long long totalProfit = 0;
    long long totalPrice = 0;
    for (const Product &product : products) {
        totalStock += product.stock;
        totalSold += product.sold;
        totalRevenue += product.revenue;
        totalProfit += productProfit(product);
        totalPrice += product.price;
    }
    long long meanPrice = 0;
    if (!products.empty()) {
        meanPrice = totalPrice / static_cast<long long>(products.size());
    }
    vector<RankedProduct> ranked = topProducts(store, 1, "*");
    string top = ranked.empty() ? "-" : ranked[0].product->id;
    return "STATS products=" + to_string(products.size())
        + " stock=" + to_string(totalStock)
        + " sold=" + to_string(totalSold)
        + " revenue=" + to_string(totalRevenue)
        + " profit=" + to_string(totalProfit)
        + " cash=" + to_string(store.cash)
        + " fees=" + to_string(store.fees)
        + " mean_price=" + to_string(meanPrice)
        + " median_price=" + to_string(medianPrice(products))
        + " top=" + top;
}
