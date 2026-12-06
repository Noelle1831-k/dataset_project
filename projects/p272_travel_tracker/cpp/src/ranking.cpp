#include "app.hpp"

long long score(const Trip &trip) {
    long long total = static_cast<long long>(trip.rating) * 10;
    total += static_cast<long long>(trip.days) * 2;
    total += static_cast<long long>(trip.cost) / 1000;
    return total;
}

static bool outranks(const Trip &left, const Trip &right) {
    long long leftScore = score(left);
    long long rightScore = score(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.id < right.id;
}

vector<Trip> ranked(Store &store) {
    vector<Trip> result = store.ordered();
    for (size_t i = 1; i < result.size(); i += 1) {
        Trip probe = result[i];
        size_t j = i;
        while (j > 0 && outranks(probe, result[j - 1])) {
            result[j] = result[j - 1];
            j -= 1;
        }
        result[j] = probe;
    }
    return result;
}

vector<string> renderRank(Store &store, const vector<string> &argv) {
    vector<string> lines;
    if (argv.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    long long limit = 0;
    if (!parseIntStrict(argv[0], limit)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (limit < 1 || limit > 1000) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<Trip> ordered = ranked(store);
    long long take = limit;
    if (take > static_cast<long long>(ordered.size())) {
        take = static_cast<long long>(ordered.size());
    }
    lines.push_back("RANK " + to_string(take));
    long long index = 1;
    while (index <= take) {
        const Trip &trip = ordered[static_cast<size_t>(index - 1)];
        lines.push_back("R " + to_string(index) + " " + trip.id + " " + to_string(score(trip)));
        index += 1;
    }
    return lines;
}
