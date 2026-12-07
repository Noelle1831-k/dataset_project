#include "common.hpp"
using namespace std;
namespace engine {
static vector<i64> sortedRatings(const vector<Site> &sites) {
    vector<i64> ratings;
    ratings.reserve(sites.size());
    for (const Site &site : sites) {
        ratings.push_back(site.rating);
    }
    sort(ratings.begin(), ratings.end());
    return ratings;
}
static i64 sumCosts(const vector<Site> &sites) {
    i64 total = 0;
    for (const Site &site : sites) {
        total += site.cost;
    }
    return total;
}
vector<string> metReport(const vector<Site> &sites) {
    vector<i64> ratings = sortedRatings(sites);
    size_t count = ratings.size();
    i64 total = 0;
    for (i64 rating : ratings) total += rating;
    i64 average = count == 0 ? 0 : total / static_cast<i64>(count);
    i64 median = count == 0 ? 0 : ratings[(count - 1) / 2];
    size_t p90Index = count == 0 ? 0 : (9 * count + 9) / 10 - 1;
    i64 p90 = count == 0 ? 0 : ratings[p90Index];
    string head = "REPORT total=" + to_string(count) + " avg_rating=" + to_string(average) +
                  " median_rating=" + to_string(median) + " p90_rating=" + to_string(p90) +
                  " total_cost=" + to_string(sumCosts(sites));
    string tail = "CATEGORIES";
    for (const string &name : categories()) {
        size_t amount = 0;
        for (const Site &site : sites) {
            if (site.category == name) ++amount;
        }
        tail += " " + name + "=" + to_string(amount);
    }
    return {head, tail};
}
}
