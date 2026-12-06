#include "app.hpp"
using namespace std;

int progress_bps(long long total_minutes, int target) {
    if (target <= 0) {
        return 0;
    }
    long long raw = (total_minutes * 10000LL) / target;
    if (raw > 10000LL) {
        raw = 10000LL;
    }
    return static_cast<int>(raw);
}

long long all_minutes(const State &state, int gid) {
    long long total = 0;
    for (const auto &session : state.sessions) {
        if (session.gid == gid) {
            total += session.minutes;
        }
    }
    return total;
}

pair<int, int> word_average(const State &state, int gid) {
    int count = 0;
    long long total = 0;
    for (const auto &word : state.words) {
        if (word.gid == gid) {
            count++;
            total += word.mastery;
        }
    }
    if (count == 0) {
        return {0, 0};
    }
    return {count, static_cast<int>(total / count)};
}
