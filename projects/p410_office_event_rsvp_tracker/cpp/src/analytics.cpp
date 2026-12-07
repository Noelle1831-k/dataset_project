#include "app.hpp"

#include <algorithm>

void tally_event(const Event *event, Tally *tally) {
    tally->yes = 0;
    tally->no = 0;
    tally->maybe = 0;
    tally->pending = 0;
    tally->headcount = 0;
    tally->max_party = 0;
    for (int i = 0; i < event->guest_count; i += 1) {
        const Guest &guest = event->guests[i];
        if (guest.status == STATUS_YES) {
            tally->yes += 1;
            tally->headcount += guest.party;
            if (guest.party > tally->max_party) {
                tally->max_party = guest.party;
            }
        } else if (guest.status == STATUS_NO) {
            tally->no += 1;
        } else if (guest.status == STATUS_MAYBE) {
            tally->maybe += 1;
        } else {
            tally->pending += 1;
        }
    }
}

int safe_ratio(int numerator, int denominator, int scale) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * scale) / denominator;
}

std::string stats_line(const Event *event) {
    Tally tally;
    tally_event(event, &tally);
    int invited = event->guest_count;
    int fill_bp = safe_ratio(tally.headcount, event->capacity, 10000);
    int mean_bp = safe_ratio(tally.headcount, tally.yes, 100);
    int overbook = 0;
    if (tally.headcount > event->capacity) {
        overbook = 1;
    }
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer),
                  "STATS %s %d %d %d %d %d %d %d %d %d %d", event->id, invited, tally.yes,
                  tally.no, tally.maybe, tally.pending, tally.headcount, fill_bp, mean_bp,
                  tally.max_party, overbook);
    return std::string(buffer);
}

std::vector<std::string> handle_stats(State *state, const std::string *parts, int count) {
    if (count != 2) {
        return std::vector<std::string>{"ERR ARITY"};
    }
    Event *event = find_event(state, parts[1].c_str());
    if (event == nullptr) {
        return std::vector<std::string>{"ERR NO_EVENT"};
    }
    return std::vector<std::string>{stats_line(event)};
}

std::vector<std::string> handle_cal(State *state, const std::string *parts, int count) {
    if (count != 3) {
        return std::vector<std::string>{"ERR ARITY"};
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(parts[1], 0, 1000000, &low) || !parse_int(parts[2], 0, 1000000, &high)) {
        return std::vector<std::string>{"ERR BAD_TIME"};
    }
    if (low > high) {
        return std::vector<std::string>{"ERR BAD_RANGE"};
    }
    std::vector<Event *> picked;
    for (int i = 0; i < state->event_count; i += 1) {
        Event *event = &state->events[i];
        if (event->start >= low && event->start <= high) {
            picked.push_back(event);
        }
    }
    std::sort(picked.begin(), picked.end(), [](Event *left, Event *right) {
        if (left->start != right->start) {
            return left->start < right->start;
        }
        return std::strcmp(left->id, right->id) < 0;
    });
    std::vector<std::string> lines;
    char header[48];
    std::snprintf(header, sizeof(header), "CAL %d", static_cast<int>(picked.size()));
    lines.push_back(std::string(header));
    for (size_t i = 0; i < picked.size(); i += 1) {
        Event *event = picked[i];
        Tally tally;
        tally_event(event, &tally);
        char row[128];
        std::snprintf(row, sizeof(row), "%s %d %s %d %d %d", event->id, event->start,
                      event->name, event->capacity, tally.yes, tally.headcount);
        lines.push_back(std::string(row));
    }
    return lines;
}
