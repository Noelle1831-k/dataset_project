#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 numericField(const User& user, const string& category, const string& field) {
    if (field == "spent") {
        auto found = user.spends.count(category) != 0 ? user.spends.at(category) : 0;
        return found;
    }
    auto found = user.budgets.count(category) != 0 ? user.budgets.at(category) : 0;
    return found;
}

string textField(const User& user, const string& field) {
    return field == "id" ? user.id : user.name;
}
}  // namespace

vector<string> engine::filterUsers(const Registry& registry, const map<string, string>& pairs) {
    FilterQuery query = validateFilter(pairs);
    vector<const User*> rows;
    for (const auto& entry : registry.users) {
        const User& user = entry.second;
        if (user.budgets.count(query.category) == 0) continue;
        i64 spent = user.spends.count(query.category) != 0
                        ? user.spends.at(query.category) : 0;
        if (spent >= query.minimum && spent <= query.maximum) rows.push_back(&user);
    }
    stable_sort(rows.begin(), rows.end(), [](const User* a, const User* b) {
        return a->id < b->id;
    });
    if (query.sort == "spent" || query.sort == "budget") {
        if (query.order == "desc") {
            stable_sort(rows.begin(), rows.end(), [&](const User* a, const User* b) {
                return numericField(*a, query.category, query.sort) >
                       numericField(*b, query.category, query.sort);
            });
        } else {
            stable_sort(rows.begin(), rows.end(), [&](const User* a, const User* b) {
                return numericField(*a, query.category, query.sort) <
                       numericField(*b, query.category, query.sort);
            });
        }
    } else if (query.order == "desc") {
        stable_sort(rows.begin(), rows.end(), [&](const User* a, const User* b) {
            return textField(*a, query.sort) > textField(*b, query.sort);
        });
    } else {
        stable_sort(rows.begin(), rows.end(), [&](const User* a, const User* b) {
            return textField(*a, query.sort) < textField(*b, query.sort);
        });
    }
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(rows.size()) +
                    " category=" + query.category);
    for (const User* user : rows) {
        i64 spent = user->spends.count(query.category) != 0
                        ? user->spends.at(query.category) : 0;
        i64 limit = user->budgets.count(query.category) != 0
                        ? user->budgets.at(query.category) : 0;
        lines.push_back("ITEM id=" + user->id + " name=" + user->name +
                        " spent=" + to_string(spent) + " limit=" + to_string(limit));
    }
    return lines;
}

vector<string> engine::rankUsers(const Registry& registry, const map<string, string>& pairs) {
    TopQuery query = validateTop(pairs);
    vector<pair<string, i64>> rows;
    for (const auto& entry : registry.users) {
        const User& user = entry.second;
        if (query.hasCategory && user.budgets.count(query.category) == 0) continue;
        i64 score = query.hasCategory
                        ? (user.spends.count(query.category) != 0
                               ? user.spends.at(query.category) : 0)
                        : registry.totalSpent(user);
        rows.emplace_back(user.id, score);
    }
    stable_sort(rows.begin(), rows.end(), [](const pair<string, i64>& a,
                                             const pair<string, i64>& b) {
        return a.first < b.first;
    });
    stable_sort(rows.begin(), rows.end(), [](const pair<string, i64>& a,
                                             const pair<string, i64>& b) {
        return a.second > b.second;
    });
    size_t take = min(rows.size(), static_cast<size_t>(query.count));
    string label = query.hasCategory ? query.category : "ALL";
    vector<string> lines;
    lines.push_back("TOP count=" + to_string(take) + " requested=" +
                    to_string(query.count) + " category=" + label);
    for (size_t i = 0; i < take; ++i) {
        lines.push_back("RANK pos=" + to_string(i + 1) + " id=" + rows[i].first +
                        " spent=" + to_string(rows[i].second));
    }
    return lines;
}
