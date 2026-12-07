#include "common.hpp"
using namespace std;
namespace engine {
bool srchParse(const vector<string> &args, FilterOptions &options) {
    set<string> seen;
    for (const string &arg : args) {
        size_t at = arg.find('=');
        if (at == string::npos || at == 0) {
            return false;
        }
        string key = arg.substr(0, at);
        string value = arg.substr(at + 1);
        if (seen.count(key) > 0) {
            return false;
        }
        seen.insert(key);
        if (key == "country") {
            if (!validToken(value)) return false;
            options.hasCountry = true;
            options.country = value;
        } else if (key == "category") {
            if (!isCategory(value)) return false;
            options.hasCategory = true;
            options.category = value;
        } else if (key == "min_rating") {
            if (!parseInteger(value, 0, 100, options.minRating)) return false;
        } else if (key == "max_cost") {
            if (!parseInteger(value, 0, 1000000, options.maxCost)) return false;
        } else if (key == "limit") {
            if (!parseInteger(value, 1, 100, options.limit)) return false;
        } else if (key == "sort") {
            if (value != "rating" && value != "cost" && value != "id") return false;
            options.sort = value;
        } else if (key == "order") {
            if (value != "asc" && value != "desc") return false;
            options.order = value;
        } else {
            return false;
        }
    }
    return true;
}
static bool comesBefore(const Site &left, const Site &right, const FilterOptions &options) {
    bool descending = options.order == "desc";
    if (options.sort == "rating" && left.rating != right.rating) {
        return descending ? left.rating > right.rating : left.rating < right.rating;
    }
    if (options.sort == "cost" && left.cost != right.cost) {
        return descending ? left.cost > right.cost : left.cost < right.cost;
    }
    if (options.sort == "id") {
        return descending ? left.sid > right.sid : left.sid < right.sid;
    }
    return left.sid < right.sid;
}
vector<string> srchFilter(const vector<Site> &sites, const FilterOptions &options) {
    vector<Site> matches;
    for (const Site &site : sites) {
        if (options.hasCountry && site.country != options.country) continue;
        if (options.hasCategory && site.category != options.category) continue;
        if (site.rating < options.minRating || site.cost > options.maxCost) continue;
        matches.push_back(site);
    }
    sort(matches.begin(), matches.end(), [&options](const Site &a, const Site &b) {
        return comesBefore(a, b, options);
    });
    if (matches.size() > static_cast<size_t>(options.limit)) {
        matches.resize(static_cast<size_t>(options.limit));
    }
    vector<string> lines = {"RESULT " + to_string(matches.size())};
    for (const Site &site : matches) {
        lines.push_back(siteLine(site));
    }
    return lines;
}
vector<string> srchLeaderboard(const vector<Site> &sites, i64 count) {
    vector<Site> ranked = sites;
    sort(ranked.begin(), ranked.end(), [](const Site &a, const Site &b) {
        i64 scoreA = scoreFor(a);
        i64 scoreB = scoreFor(b);
        if (scoreA != scoreB) return scoreA > scoreB;
        if (a.rating != b.rating) return a.rating > b.rating;
        return a.sid < b.sid;
    });
    if (ranked.size() > static_cast<size_t>(count)) {
        ranked.resize(static_cast<size_t>(count));
    }
    vector<string> lines = {"LEADERBOARD " + to_string(ranked.size())};
    for (size_t i = 0; i < ranked.size(); ++i) {
        lines.push_back(to_string(i + 1) + " " + ranked[i].sid + " " + to_string(scoreFor(ranked[i])));
    }
    return lines;
}
}
