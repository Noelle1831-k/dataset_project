#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> FILTER_KEYS = {"cat", "min", "max", "status", "sort", "top"};
const vector<string> LEADERBOARD_KEYS = {"top", "metric"};
const vector<string> SORT_KEYS = {"name", "spent", "budget", "util", "overspend"};
const vector<string> STATUS_KEYS = {"under", "exact", "over"};
const vector<string> METRIC_KEYS = {"spent", "overspend", "util"};
constexpr int DEFAULT_TOP = 5;

bool numericKey(const string &key) {
    return key == "spent" || key == "util" || key == "overspend";
}

}  // namespace

i64 engine::metricValue(const Category &category, const string &metric) {
    if (metric == "spent") {
        return category.spent;
    }
    if (metric == "util") {
        return category.util();
    }
    return category.overspend();
}

vector<Category *> engine::sortCategories(vector<Category *> items,
                                          const string &key) {
    if (key == "name") {
        sort(items.begin(), items.end(), [](const Category *left, const Category *right) {
            return left->name < right->name;
        });
        return items;
    }
    sort(items.begin(), items.end(),
         [&key](const Category *left, const Category *right) {
             i64 leftValue = numericKey(key) ? metricValue(*left, key)
                                             : left->overspend();
             i64 rightValue = numericKey(key) ? metricValue(*right, key)
                                              : right->overspend();
             if (leftValue != rightValue) {
                 return leftValue > rightValue;
             }
             return left->name < right->name;
         });
    return items;
}

vector<Category *> engine::selectCategories(Registry &repo, const Options &opts) {
    bool hasMin = hasKey(opts, "min");
    bool hasMax = hasKey(opts, "max");
    i64 minimum = hasMin ? parseIntToken(optionValue(opts, "min"), 0, SCAN_LIMIT) : 0;
    i64 maximum = hasMax ? parseIntToken(optionValue(opts, "max"), 0, SCAN_LIMIT) : 0;
    string wanted = hasKey(opts, "cat") ? parseName(optionValue(opts, "cat")) : "";
    string status = hasKey(opts, "status")
                        ? parseKeyword(optionValue(opts, "status"), STATUS_KEYS)
                        : "";
    if (hasMin && hasMax && minimum > maximum) {
        throw LexError("RANGE");
    }
    vector<Category *> picked;
    for (auto &entry : repo.items) {
        Category &item = entry.second;
        if (hasKey(opts, "cat") && item.name != wanted) {
            continue;
        }
        if (hasMin && item.spent < minimum) {
            continue;
        }
        if (hasMax && item.spent > maximum) {
            continue;
        }
        if (hasKey(opts, "status") && string(item.status()) != status) {
            continue;
        }
        picked.push_back(&item);
    }
    return picked;
}

vector<string> engine::runFilter(Registry &repo,
                                 const vector<string> &args) {
    Options opts = splitOptions(args, FILTER_KEYS);
    string key = hasKey(opts, "sort") ? parseKeyword(optionValue(opts, "sort"), SORT_KEYS)
                                      : "name";
    bool hasTop = hasKey(opts, "top");
    i64 top = hasTop ? parseIntToken(optionValue(opts, "top"), 1, MAX_TOP) : 0;
    vector<Category *> picked = sortCategories(selectCategories(repo, opts), key);
    if (hasTop) {
        size_t limit = static_cast<size_t>(top);
        if (picked.size() > limit) {
            picked.resize(limit);
        }
    }
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(picked.size()));
    for (const Category *item : picked) {
        lines.push_back(formatRow(*item));
    }
    return lines;
}

vector<string> engine::runLeaderboard(Registry &repo,
                                      const vector<string> &args) {
    Options opts = splitOptions(args, LEADERBOARD_KEYS);
    string metric = hasKey(opts, "metric")
                        ? parseKeyword(optionValue(opts, "metric"), METRIC_KEYS)
                        : "overspend";
    i64 top = hasKey(opts, "top")
                  ? parseIntToken(optionValue(opts, "top"), 1, MAX_TOP)
                  : DEFAULT_TOP;
    vector<Category *> all;
    for (auto &entry : repo.items) {
        all.push_back(&entry.second);
    }
    vector<Category *> picked = sortCategories(all, metric);
    size_t limit = static_cast<size_t>(top);
    if (picked.size() > limit) {
        picked.resize(limit);
    }
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(picked.size()));
    int position = 1;
    for (const Category *item : picked) {
        lines.push_back(rankLine(position, *item, metricValue(*item, metric)));
        position += 1;
    }
    return lines;
}
