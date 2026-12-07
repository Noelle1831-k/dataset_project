#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

namespace {
i64 median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (percent * static_cast<i64>(ordered.size()) + 99) / 100;
    i64 index = max<i64>(0, min<i64>(rank - 1, static_cast<i64>(ordered.size()) - 1));
    return ordered[static_cast<size_t>(index)];
}
}  // namespace

vector<string> render_report(const vector<Product> &products) {
    i64 count = static_cast<i64>(products.size());
    i64 in_stock = 0;
    i64 total_value = 0;
    i64 price_sum = 0;
    i64 rating_sum = 0;
    vector<i64> prices;
    vector<i64> ratings;
    for (const Product &item : products) {
        if (item.stock > 0) {
            ++in_stock;
        }
        total_value += item.price * item.stock;
        price_sum += item.price;
        rating_sum += item.rating;
        prices.push_back(item.price);
        ratings.push_back(item.rating);
    }
    i64 avg_price = count == 0 ? 0 : price_sum / count;
    i64 avg_rating = count == 0 ? 0 : rating_sum / count;
    return {
        "COUNT " + to_string(count),
        "IN_STOCK " + to_string(in_stock),
        "OUT_OF_STOCK " + to_string(count - in_stock),
        "AVG_PRICE " + to_string(avg_price),
        "MEDIAN_PRICE " + to_string(median(prices)),
        "P90_PRICE " + to_string(percentile(prices, 90)),
        "AVG_RATING " + to_string(avg_rating),
        "TOTAL_VALUE " + to_string(total_value),
    };
}
}  // namespace engine
