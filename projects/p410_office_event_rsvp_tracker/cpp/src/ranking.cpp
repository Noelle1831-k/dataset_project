#include "app.hpp"

#include <algorithm>

static int rank_score(const Guest *guest) {
    return guest->party * 100 + (4 - guest->tier) * 20;
}

static std::vector<Guest *> select_confirmed(Event *event) {
    std::vector<Guest *> chosen;
    for (int i = 0; i < event->guest_count; i += 1) {
        if (event->guests[i].status == STATUS_YES) {
            chosen.push_back(&event->guests[i]);
        }
    }
    std::sort(chosen.begin(), chosen.end(), [](Guest *left, Guest *right) {
        if (left->party != right->party) {
            return left->party > right->party;
        }
        if (left->tier != right->tier) {
            return left->tier < right->tier;
        }
        return std::strcmp(left->id, right->id) < 0;
    });
    return chosen;
}

std::vector<std::string> handle_rank(State *state, const std::string *parts, int count) {
    if (count != 3) {
        return std::vector<std::string>{"ERR ARITY"};
    }
    long long limit = 0;
    if (!parse_int(parts[2], 1, 50, &limit)) {
        return std::vector<std::string>{"ERR BAD_COUNT"};
    }
    const std::string &eid = parts[1];
    Event *event = find_event(state, eid.c_str());
    if (event == nullptr) {
        return std::vector<std::string>{"ERR NO_EVENT"};
    }
    std::vector<Guest *> chosen = select_confirmed(event);
    int taken = static_cast<int>(chosen.size());
    if (limit < taken) {
        taken = static_cast<int>(limit);
    }
    std::vector<std::string> lines;
    char header[64];
    std::snprintf(header, sizeof(header), "RANK %s %d %d", eid.c_str(),
                  static_cast<int>(chosen.size()), taken);
    lines.push_back(std::string(header));
    int position = 0;
    while (position < taken) {
        Guest *guest = chosen[position];
        position += 1;
        char row[96];
        std::snprintf(row, sizeof(row), "%d %s %d %d %d", position, guest->id, guest->party,
                      guest->tier, rank_score(guest));
        lines.push_back(std::string(row));
    }
    return lines;
}
