#include "app.hpp"

#include <algorithm>

static std::vector<Guest *> sorted_guests(Event *event) {
    std::vector<Guest *> items;
    for (int i = 0; i < event->guest_count; i += 1) {
        items.push_back(&event->guests[i]);
    }
    std::sort(items.begin(), items.end(), [](Guest *left, Guest *right) {
        return std::strcmp(left->id, right->id) < 0;
    });
    return items;
}

static std::string guest_row(const Guest *guest) {
    char buffer[96];
    std::snprintf(buffer, sizeof(buffer), "%s %d %s %d %d", guest->id, guest->tier,
                  status_name(guest->status), guest->party, guest->ts);
    return std::string(buffer);
}

std::vector<std::string> handle_list(State *state, const std::string *parts, int count) {
    if (count != 2 && count != 3) {
        return std::vector<std::string>{"ERR ARITY"};
    }
    const std::string &eid = parts[1];
    Event *event = find_event(state, eid.c_str());
    if (event == nullptr) {
        return std::vector<std::string>{"ERR NO_EVENT"};
    }
    int wanted = -1;
    if (count == 3) {
        wanted = parse_status(parts[2], true);
        if (wanted < 0) {
            return std::vector<std::string>{"ERR BAD_STATUS"};
        }
    }
    std::vector<std::string> rows;
    std::vector<Guest *> ordered = sorted_guests(event);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        Guest *guest = ordered[i];
        if (wanted >= 0 && guest->status != wanted) {
            continue;
        }
        rows.push_back(guest_row(guest));
    }
    std::vector<std::string> lines;
    char header[64];
    std::snprintf(header, sizeof(header), "LIST %s %d", eid.c_str(),
                  static_cast<int>(rows.size()));
    lines.push_back(std::string(header));
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i]);
    }
    return lines;
}
