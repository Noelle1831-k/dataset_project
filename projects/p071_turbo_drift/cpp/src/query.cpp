#include "app.hpp"

#include <string>

std::vector<std::string> cmdQuery(const std::vector<std::string> &tokens, Store &store) {
    std::vector<std::string> lines;
    if (!store.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (tokens.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int low = 0;
    int high = 0;
    if (!parseIntStrict(tokens[1], low) || !parseIntStrict(tokens[2], high) ||
        low < 0 || high < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (low > high) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    int total = 0;
    int peak = 0;
    int count = 0;
    for (std::size_t i = 0; i < store.events.size(); ++i) {
        const Event &event = store.events[i];
        if (event.seq < low || event.seq > high) {
            continue;
        }
        std::string line = "EVT seq=" + std::to_string(event.seq) + " car=" + event.car +
                           " speed=" + std::to_string(event.speed) + " angle=" +
                           std::to_string(event.angle) + " ticks=" + std::to_string(event.ticks) +
                           " gain=" + std::to_string(event.gain) + " end=" +
                           std::to_string(event.end);
        lines.push_back(line);
        total += event.gain;
        if (event.gain > peak) {
            peak = event.gain;
        }
        count += 1;
    }
    lines.push_back("QUERY count=" + std::to_string(count) + " sum=" + std::to_string(total) +
                    " max=" + std::to_string(peak));
    return lines;
}
