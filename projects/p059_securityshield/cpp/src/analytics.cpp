#include "app.hpp"

std::vector<std::string> renderStats(State &state) {
    int nDev = static_cast<int>(state.devices.size());
    int nVuln = static_cast<int>(state.vulns.size());
    int opens = 0;
    int patched = 0;
    int blocked = 0;
    for (size_t i = 0; i < state.vulns.size(); i += 1) {
        if (state.vulns[i].patched) {
            patched += 1;
        } else {
            opens += 1;
        }
    }
    for (size_t i = 0; i < state.attempts.size(); i += 1) {
        if (state.attempts[i].verdict == "BLOCK") {
            blocked += 1;
        }
    }
    std::vector<int> values;
    for (size_t i = 0; i < state.devices.size(); i += 1) {
        values.push_back(scoreDevice(state, state.devices[i]));
    }
    std::sort(values.begin(), values.end());
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    int mean = 0;
    if (nDev > 0) {
        mean = total / nDev;
    }
    int median = 0;
    if (!values.empty()) {
        median = values[(values.size() - 1) / 2];
    }
    std::string top = "-";
    std::vector<std::pair<std::string, int> > pairs = scoreAll(state);
    if (!pairs.empty()) {
        std::sort(pairs.begin(), pairs.end(), pairBefore);
        top = pairs[0].first;
    }
    std::string line = "STATS dev=" + std::to_string(nDev) + " vuln=" +
                       std::to_string(nVuln) + " open=" + std::to_string(opens) +
                       " patched=" + std::to_string(patched) + " blocked=" +
                       std::to_string(blocked) + " total=" + std::to_string(total) +
                       " mean=" + std::to_string(mean) + " median=" +
                       std::to_string(median) + " top=" + top;
    std::vector<std::string> lines;
    lines.push_back(line);
    return lines;
}
