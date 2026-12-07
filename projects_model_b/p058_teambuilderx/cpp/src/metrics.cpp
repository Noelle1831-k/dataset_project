#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Summary summarize(const vector<Athlete> &players) {
    Summary summary;
    summary.count = static_cast<i64>(players.size());
    if (players.empty()) return summary;
    vector<i64> ratings;
    ratings.reserve(players.size());
    for (const Athlete &athlete : players) {
        ratings.push_back(athlete.rating);
        summary.salary += athlete.salary;
        summary.sessions += athlete.sessions;
    }
    sort(ratings.begin(), ratings.end());
    i64 total = 0;
    for (i64 rating : ratings) total += rating;
    size_t middle = ratings.size() / 2;
    summary.average = total / summary.count;
    if (ratings.size() % 2 == 1) {
        summary.median = ratings[middle];
    } else {
        summary.median = (ratings[middle - 1] + ratings[middle]) / 2;
    }
    summary.maximum = ratings.back();
    return summary;
}

string render_report(const vector<Athlete> &players, const vector<string> &ranked,
                     i64 budget, const string &scope) {
    Summary values = summarize(players);
    string top = "-";
    if (!ranked.empty()) {
        top.clear();
        for (size_t index = 0; index < ranked.size(); ++index) {
            if (index > 0) top += ",";
            top += ranked[index];
        }
    }
    return "REPORT scope=" + scope + " count=" + to_string(values.count) +
           " salary=" + to_string(values.salary) + " sessions=" + to_string(values.sessions) +
           " avg=" + to_string(values.average) + " median=" + to_string(values.median) +
           " max=" + to_string(values.maximum) + " budget=" + to_string(budget) +
           " top=" + top;
}

}  // namespace engine
