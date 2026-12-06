#include "app.hpp"
#include <map>
using namespace std;

string stats_line(Globals &g) {
    long long total_views = 0;
    long long total_sent = 0;
    vector<long long> scores;
    map<string, long long> cat_views;
    for (size_t i = 0; i < g.items.size(); i += 1) {
        Item &item = g.items[i];
        total_views += item.views;
        total_sent += item.sentiment;
        scores.push_back(score_of(item, g.clock));
        if (cat_views.find(item.category) == cat_views.end()) {
            cat_views[item.category] = item.views;
        } else {
            cat_views[item.category] += item.views;
        }
    }
    long long count = (long long) scores.size();
    if (count == 0) {
        return "STATS 0 0 0 0 none";
    }
    long long mean_sent = div_trunc(total_sent, count);
    sort(scores.begin(), scores.end());
    long long median = 0;
    size_t mid = (size_t) (count / 2);
    if (count % 2 == 1) {
        median = scores[mid];
    } else {
        median = (scores[mid - 1] + scores[mid]) / 2;
    }
    string top_category = "none";
    long long best_views = -1;
    map<string, long long>::iterator it;
    for (it = cat_views.begin(); it != cat_views.end(); ++it) {
        if (it->second > best_views) {
            best_views = it->second;
            top_category = it->first;
        }
    }
    return "STATS " + to_string(count) + " " + to_string(total_views) + " "
        + to_string(mean_sent) + " " + to_string(median) + " " + top_category;
}
