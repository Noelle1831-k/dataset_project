#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

static const long long BASIS = 10000;

long long speedBp(const Leg &leg) {
    if (leg.dur <= 0) {
        return 0;
    }
    return leg.dist * BASIS / leg.dur;
}

bool faster(const Leg &left, const Leg &right) {
    long long lhs = left.dist * right.dur;
    long long rhs = right.dist * left.dur;
    if (lhs != rhs) {
        return lhs > rhs;
    }
    if (left.dur != right.dur) {
        return left.dur < right.dur;
    }
    return left.id < right.id;
}

vector<string> rankLines(const Store &store, int mode, long long k) {
    vector<Leg> legs = storeByMode(store, mode);
    for (size_t i = 1; i < legs.size(); i += 1) {
        Leg current = legs[i];
        size_t j = i;
        while (j > 0 && faster(current, legs[j - 1])) {
            legs[j] = legs[j - 1];
            j -= 1;
        }
        legs[j] = current;
    }
    long long taken = k;
    if (taken > static_cast<long long>(legs.size())) {
        taken = static_cast<long long>(legs.size());
    }
    vector<string> lines;
    lines.push_back("RANK " + to_string(taken));
    for (long long pos = 0; pos < taken; pos += 1) {
        const Leg &leg = legs[static_cast<size_t>(pos)];
        lines.push_back("R " + to_string(pos + 1) + " " + to_string(leg.id) + " " + to_string(speedBp(leg)) + " " + to_string(leg.dist) + " " + to_string(leg.dur));
    }
    lines.push_back("END " + to_string(taken));
    return lines;
}
