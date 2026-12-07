#include "app.hpp"

std::vector<std::string> do_add(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 7) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const std::string &cid = tokens[1];
    const std::string &zone = tokens[2];
    if (!is_valid_id(cid) || !is_valid_id(zone)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Bounded tier = parse_bounded(tokens[3], 1, 5);
    if (!tier.ok) {
        out.push_back(tier.code);
        return out;
    }
    Bounded bitrate = parse_bounded(tokens[4], 0, 100000);
    if (!bitrate.ok) {
        out.push_back(bitrate.code);
        return out;
    }
    Bounded retention = parse_bounded(tokens[5], 0, 365);
    if (!retention.ok) {
        out.push_back(retention.code);
        return out;
    }
    Bounded active = parse_bounded(tokens[6], 0, 1);
    if (!active.ok) {
        out.push_back(active.code);
        return out;
    }
    if (find_cam(state, cid) != nullptr) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    if (state.count() >= MAX_CAMS) {
        out.push_back("ERR RANGE");
        return out;
    }
    push_history(state);
    state.add(Camera(cid, zone, tier.value, bitrate.value,
                    retention.value, active.value));
    out.push_back("OK ADD " + cid);
    return out;
}

std::vector<std::string> do_update(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 6) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const std::string &cid = tokens[1];
    if (!is_valid_id(cid)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Bounded tier = parse_bounded(tokens[2], 1, 5);
    if (!tier.ok) {
        out.push_back(tier.code);
        return out;
    }
    Bounded bitrate = parse_bounded(tokens[3], 0, 100000);
    if (!bitrate.ok) {
        out.push_back(bitrate.code);
        return out;
    }
    Bounded retention = parse_bounded(tokens[4], 0, 365);
    if (!retention.ok) {
        out.push_back(retention.code);
        return out;
    }
    Bounded active = parse_bounded(tokens[5], 0, 1);
    if (!active.ok) {
        out.push_back(active.code);
        return out;
    }
    Camera *cam = find_cam(state, cid);
    if (cam == nullptr) {
        out.push_back("ERR NO_ID");
        return out;
    }
    push_history(state);
    cam->tier = tier.value;
    cam->bitrate = bitrate.value;
    cam->retention = retention.value;
    cam->active = active.value;
    out.push_back("OK UPDATE " + cid);
    return out;
}

std::vector<std::string> do_del(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const std::string &cid = tokens[1];
    if (!is_valid_id(cid)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (find_cam(state, cid) == nullptr) {
        out.push_back("ERR NO_ID");
        return out;
    }
    push_history(state);
    state.drop(cid);
    out.push_back("OK DEL " + cid);
    return out;
}

std::vector<std::string> do_event(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 4) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const std::string &cid = tokens[1];
    if (!is_valid_id(cid)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (!is_valid_kind(tokens[2])) {
        out.push_back("ERR BAD_KIND");
        return out;
    }
    Bounded severity = parse_bounded(tokens[3], 1, 10);
    if (!severity.ok) {
        out.push_back(severity.code);
        return out;
    }
    Camera *cam = find_cam(state, cid);
    if (cam == nullptr) {
        out.push_back("ERR NO_ID");
        return out;
    }
    if (static_cast<int>(state.events.size()) >= MAX_EVENTS) {
        out.push_back("ERR RANGE");
        return out;
    }
    push_history(state);
    state.append_event(*cam, severity.value);
    out.push_back("OK EVENT " + cid + " " + cam_state(*cam));
    return out;
}
