#include "app.hpp"

std::string handle_event(State *state, const std::string *parts, int count) {
    if (count != 5) {
        return "ERR ARITY";
    }
    const std::string &eid = parts[1];
    if (!is_name_token(eid, 16)) {
        return "ERR BAD_ID";
    }
    const std::string &name = parts[2];
    if (!is_name_token(name, 24)) {
        return "ERR BAD_NAME";
    }
    long long capacity = 0;
    if (!parse_int(parts[3], 1, 500, &capacity)) {
        return "ERR BAD_CAPACITY";
    }
    long long start = 0;
    if (!parse_int(parts[4], 0, 1000000, &start)) {
        return "ERR BAD_TIME";
    }
    if (find_event(state, eid.c_str()) != nullptr) {
        return "ERR DUP_EVENT";
    }
    if (state->event_count >= MAX_EVENTS) {
        return "ERR FULL";
    }
    Event event;
    copy_text(event.id, sizeof(event.id), eid);
    copy_text(event.name, sizeof(event.name), name);
    event.capacity = static_cast<int>(capacity);
    event.start = static_cast<int>(start);
    event.guest_count = 0;
    add_event(state, &event);
    Action action;
    action.kind = ACT_EVENT;
    copy_text(action.eid, sizeof(action.eid), eid);
    action.guest[0] = '\0';
    action.prev_status = STATUS_PENDING;
    action.prev_party = 0;
    action.prev_ts = -1;
    push_action(state, &action);
    char buffer[96];
    std::snprintf(buffer, sizeof(buffer), "OK EVENT %s %d %d", eid.c_str(),
                  event.capacity, event.start);
    return std::string(buffer);
}

std::string handle_invite(State *state, const std::string *parts, int count) {
    if (count != 4) {
        return "ERR ARITY";
    }
    const std::string &eid = parts[1];
    const std::string &gid = parts[2];
    if (!is_name_token(gid, 12)) {
        return "ERR BAD_ID";
    }
    long long tier = 0;
    if (!parse_int(parts[3], 1, 3, &tier)) {
        return "ERR BAD_TIER";
    }
    Event *event = find_event(state, eid.c_str());
    if (event == nullptr) {
        return "ERR NO_EVENT";
    }
    if (find_guest(event, gid.c_str()) != nullptr) {
        return "ERR DUP_GUEST";
    }
    if (event->guest_count >= MAX_GUESTS) {
        return "ERR FULL";
    }
    Guest guest;
    copy_text(guest.id, sizeof(guest.id), gid);
    guest.tier = static_cast<int>(tier);
    guest.status = STATUS_PENDING;
    guest.party = 0;
    guest.ts = -1;
    add_guest(event, &guest);
    Action action;
    action.kind = ACT_INVITE;
    copy_text(action.eid, sizeof(action.eid), eid);
    copy_text(action.guest, sizeof(action.guest), gid);
    action.prev_status = STATUS_PENDING;
    action.prev_party = 0;
    action.prev_ts = -1;
    push_action(state, &action);
    char buffer[96];
    std::snprintf(buffer, sizeof(buffer), "OK INVITE %s %s %d", eid.c_str(), gid.c_str(),
                  guest.tier);
    return std::string(buffer);
}

std::string handle_rsvp(State *state, const std::string *parts, int count) {
    if (count != 6) {
        return "ERR ARITY";
    }
    int status = parse_status(parts[3], false);
    if (status < 0) {
        return "ERR BAD_STATUS";
    }
    long long party = 0;
    if (!parse_int(parts[4], 1, 20, &party)) {
        return "ERR BAD_PARTY";
    }
    long long ts = 0;
    if (!parse_int(parts[5], 0, 1000000, &ts)) {
        return "ERR BAD_TIME";
    }
    const std::string &eid = parts[1];
    const std::string &gid = parts[2];
    Event *event = find_event(state, eid.c_str());
    if (event == nullptr) {
        return "ERR NO_EVENT";
    }
    Guest *guest = find_guest(event, gid.c_str());
    if (guest == nullptr) {
        return "ERR NO_GUEST";
    }
    Action action;
    action.kind = ACT_RSVP;
    copy_text(action.eid, sizeof(action.eid), eid);
    copy_text(action.guest, sizeof(action.guest), gid);
    action.prev_status = guest->status;
    action.prev_party = guest->party;
    action.prev_ts = guest->ts;
    push_action(state, &action);
    int stored = 0;
    if (status != STATUS_NO) {
        stored = static_cast<int>(party);
    }
    guest->status = status;
    guest->party = stored;
    guest->ts = static_cast<int>(ts);
    char buffer[96];
    std::snprintf(buffer, sizeof(buffer), "OK RSVP %s %s %s %d", eid.c_str(), gid.c_str(),
                  status_name(status), stored);
    return std::string(buffer);
}
