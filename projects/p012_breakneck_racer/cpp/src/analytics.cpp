#include "app.hpp"

#include <algorithm>
#include <sstream>

static std::vector<ll> progress_values(const Race &race) {
    std::vector<ll> vals;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        vals.push_back(race.cars[i].progress);
    }
    return vals;
}

static ll total_of(const std::vector<ll> &vals) {
    ll total = 0;
    for (std::size_t i = 0; i < vals.size(); i += 1) {
        total += vals[i];
    }
    return total;
}

static ll floor_mean(const std::vector<ll> &vals) {
    if (vals.empty()) {
        return 0;
    }
    return total_of(vals) / static_cast<ll>(vals.size());
}

static ll median_value(const std::vector<ll> &vals) {
    if (vals.empty()) {
        return 0;
    }
    std::vector<ll> ordered = vals;
    std::sort(ordered.begin(), ordered.end());
    std::size_t n = ordered.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

static int damaged_count(const Race &race) {
    int count = 0;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        if (race.cars[i].damage > 0) {
            count += 1;
        }
    }
    return count;
}

static int finished_count(const Race &race) {
    int count = 0;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        if (race.cars[i].finished) {
            count += 1;
        }
    }
    return count;
}

std::string stats_line(const Race &race) {
    std::vector<ll> vals = progress_values(race);
    ll total = total_of(vals);
    ll top = 0;
    ll low = 0;
    if (!vals.empty()) {
        top = vals[0];
        low = vals[0];
        for (std::size_t i = 0; i < vals.size(); i += 1) {
            if (vals[i] > top) {
                top = vals[i];
            }
            if (vals[i] < low) {
                low = vals[i];
            }
        }
    }
    std::ostringstream os;
    os << "STATS " << race.rid << " " << total << " " << floor_mean(vals) << " "
       << median_value(vals) << " " << top << " " << low << " "
       << damaged_count(race) << " " << finished_count(race);
    return os.str();
}
