#include "app.hpp"

long long median_of(std::vector<int> values)
{
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t n = values.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long left = values[mid - 1];
    long long right = values[mid];
    return (left + right) / 2;
}

std::string stats_line(const Store &st)
{
    long long total = 0;
    long long hits = 0;
    int lo = -1;
    int hi = -1;
    std::vector<int> pitches;
    std::vector<int> durs;
    for (size_t i = 0; i < st.events.size(); ++i) {
        const Note &ev = st.events[i];
        total += ev.dur;
        durs.push_back(ev.dur);
        bool seen = false;
        for (size_t j = 0; j < pitches.size(); ++j) {
            if (pitches[j] == ev.pitch) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            pitches.push_back(ev.pitch);
        }
        if (lo < 0 || ev.pitch < lo) {
            lo = ev.pitch;
        }
        if (ev.pitch > hi) {
            hi = ev.pitch;
        }
        if (in_scale(st, ev.pitch)) {
            hits += 1;
        }
    }
    int count = static_cast<int>(st.events.size());
    long long mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    long long med = median_of(durs);
    return "STATS cnt=" + std::to_string(count) + " total=" + std::to_string(total) +
           " mean=" + std::to_string(mean) + " med=" + std::to_string(med) +
           " lo=" + std::to_string(lo) + " hi=" + std::to_string(hi) +
           " dist=" + std::to_string(pitches.size()) + " hits=" + std::to_string(hits);
}
