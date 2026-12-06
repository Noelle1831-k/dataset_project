#include "app.hpp"

Stats summarize(State &state, const std::string &category) {
    Stats stats;
    std::vector<Product *> pool = eligible(state, category);
    stats.count = static_cast<long long>(pool.size());
    if (stats.count == 0) {
        return stats;
    }
    std::vector<long long> prices;
    long long rating_total = 0;
    for (std::size_t i = 0; i < pool.size(); ++i) {
        prices.push_back(bestPrice(*pool[i]));
        rating_total += effectiveRating(*pool[i]);
    }
    std::sort(prices.begin(), prices.end());
    long long total = 0;
    for (std::size_t i = 0; i < prices.size(); ++i) {
        total += prices[i];
    }
    stats.min_price = prices.front();
    stats.max_price = prices.back();
    stats.avg_price = total / stats.count;
    stats.median_price = prices[static_cast<std::size_t>((stats.count - 1) / 2)];
    stats.avg_rating = rating_total / stats.count;
    stats.offers = totalOffers(state, category);
    return stats;
}

std::string statsLine(State &state, const std::string &category) {
    Stats stats = summarize(state, category);
    return "STATS " + std::to_string(stats.count) + " " + std::to_string(stats.min_price) + " " +
           std::to_string(stats.max_price) + " " + std::to_string(stats.avg_price) + " " +
           std::to_string(stats.median_price) + " " + std::to_string(stats.avg_rating) + " " +
           std::to_string(stats.offers);
}
