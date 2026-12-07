#include "common.hpp"

namespace engine {
using namespace std;

vector<ValueUser> latest_pairs(const Registry &registry, const string &metric) {
    vector<ValueUser> found;
    for (const User *user : registry.all_users()) {
        const Record *record = latest_record(*user, metric);
        if (record != nullptr) {
            found.push_back(ValueUser{record->value, user});
        }
    }
    return found;
}

vector<string> filter_rows(const Registry &registry, const string &metric,
                           i64 low, i64 high, const string &order) {
    vector<ValueUser> matches;
    for (const ValueUser &pair : latest_pairs(registry, metric)) {
        if (pair.value >= low && pair.value <= high) {
            matches.push_back(pair);
        }
    }
    if (matches.empty()) {
        return vector<string>{"EMPTY FILTER"};
    }
    sort(matches.begin(), matches.end(),
         [&order](const ValueUser &left, const ValueUser &right) {
             if (left.value != right.value) {
                 return order == "desc" ? left.value > right.value
                                        : left.value < right.value;
             }
             return left.user->uid < right.user->uid;
         });
    vector<string> lines;
    for (const ValueUser &pair : matches) {
        ostringstream row;
        row << "FILTER id=" << pair.user->uid << " name=" << pair.user->name
            << " metric=" << metric << " value=" << pair.value;
        lines.push_back(row.str());
    }
    return lines;
}

vector<string> leaderboard_rows(const Registry &registry, const string &metric,
                                int top) {
    vector<ValueUser> scored;
    for (const User *user : registry.all_users()) {
        bool present = any_of(user->records.begin(), user->records.end(),
                              [&metric](const Record &record) {
                                  return record.metric == metric;
                              });
        if (present) {
            scored.push_back(ValueUser{average_metric(*user, metric), user});
        }
    }
    if (scored.empty()) {
        return vector<string>{"EMPTY LEADERBOARD"};
    }
    sort(scored.begin(), scored.end(),
         [](const ValueUser &left, const ValueUser &right) {
             if (left.value != right.value) {
                 return left.value > right.value;
             }
             return left.user->uid < right.user->uid;
         });
    vector<string> lines;
    int limit = min<int>(top, static_cast<int>(scored.size()));
    for (int index = 0; index < limit; ++index) {
        lines.push_back(format_rank(index + 1, *scored[static_cast<size_t>(index)].user,
                                    scored[static_cast<size_t>(index)].value));
    }
    return lines;
}

}  // namespace engine
