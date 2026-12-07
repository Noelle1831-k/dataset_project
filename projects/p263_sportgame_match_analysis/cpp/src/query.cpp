#include "app.hpp"

#include <algorithm>

std::vector<Match> filter_matches(const Store &store, bool has_sport,
                                  const std::string &sport, bool has_minimum,
                                  int minimum) {
    std::vector<Match> result;
    std::vector<Match> records = store.all();
    for (std::size_t index = 0; index < records.size(); ++index) {
        const Match &record = records[index];
        if (has_sport && record.sport != sport) {
            continue;
        }
        if (has_minimum && record.rating < minimum) {
            continue;
        }
        result.push_back(record);
    }
    return result;
}

std::vector<Match> list_matches(const Store &store, bool has_sport,
                                const std::string &sport, bool has_minimum,
                                int minimum) {
    std::vector<Match> matches = filter_matches(store, has_sport, sport,
                                                has_minimum, minimum);
    std::sort(matches.begin(), matches.end(), [](const Match &left, const Match &right) {
        return left.id < right.id;
    });
    return matches;
}

int count_matches(const Store &store, bool has_sport, const std::string &sport) {
    int total = 0;
    std::vector<Match> records = store.all();
    for (std::size_t index = 0; index < records.size(); ++index) {
        if (!has_sport || records[index].sport == sport) {
            total += 1;
        }
    }
    return total;
}
