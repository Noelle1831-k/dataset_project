#include "app.hpp"

#include <algorithm>

using namespace std;

long long median_price(vector<int> prices) {
    if (prices.empty()) {
        return 0;
    }
    sort(prices.begin(), prices.end());
    size_t mid = prices.size() / 2;
    if (prices.size() % 2 == 1) {
        return prices[mid];
    }
    return (static_cast<long long>(prices[mid - 1]) + prices[mid]) / 2;
}

vector<string> cmd_stats(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int eid = 0;
    if (!parse_int(toks[1], 1, 9999, eid)) {
        return {"ERR ARG"};
    }
    Event *event = find_event(store, eid);
    if (event == NULL) {
        return {"ERR NOT_FOUND"};
    }
    Plan plan = plan_event(store, *event);
    vector<int> prices;
    int top_rating = 0;
    for (size_t i = 0; i < plan.assigned.size(); i += 1) {
        const Vendor *vendor = plan.assigned[i].second;
        prices.push_back(vendor->price);
        if (vendor->rating > top_rating) {
            top_rating = vendor->rating;
        }
    }
    int count = static_cast<int>(prices.size());
    long long spent = static_cast<long long>(event->budget) - plan.remaining;
    long long util = spent * 10000LL / event->budget;
    long long mean = count > 0 ? spent / count : 0;
    vector<string> lines;
    lines.push_back("STATS " + to_string(eid) + " " + to_string(event->guests) + " "
                    + to_string(event->budget) + " "
                    + to_string(event->reqs.size()) + " " + to_string(count) + " "
                    + to_string(spent) + " " + to_string(plan.remaining) + " "
                    + to_string(util) + " " + to_string(mean) + " "
                    + to_string(median_price(prices)) + " " + to_string(top_rating));
    return lines;
}
