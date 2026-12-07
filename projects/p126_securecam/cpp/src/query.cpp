#include "app.hpp"

std::string cam_line(const Camera &cam) {
    std::string line = "CAM " + cam.cid + " " + cam.zone + " ";
    line += std::to_string(cam.tier) + " " + std::to_string(cam.bitrate) + " ";
    line += std::to_string(cam.retention) + " " + std::to_string(cam.active) + " ";
    line += cam_state(cam) + " " + std::to_string(cam.alerts) + " ";
    line += std::to_string(cam.warns);
    return line;
}

std::vector<Camera> ordered_cams(State &state) {
    std::vector<Camera> out;
    for (std::map<std::string, Camera>::iterator it = state.cams.begin();
         it != state.cams.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

static std::vector<std::string> query_id(State &state, const std::string &text) {
    std::vector<std::string> out;
    if (!is_valid_id(text)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Camera *cam = find_cam(state, text);
    if (cam == nullptr) {
        out.push_back("ERR NO_ID");
        return out;
    }
    out.push_back(cam_line(*cam));
    return out;
}

static std::vector<std::string> query_zone(State &state, const std::string &text) {
    std::vector<std::string> out;
    if (!is_valid_id(text)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    std::vector<Camera> cams = ordered_cams(state);
    for (size_t i = 0; i < cams.size(); i += 1) {
        if (cams[i].zone == text) {
            out.push_back(cam_line(cams[i]));
        }
    }
    if (out.empty()) {
        out.push_back("NONE");
    }
    return out;
}

static std::vector<std::string> query_tier(State &state, const std::string &text) {
    std::vector<std::string> out;
    Bounded parsed = parse_bounded(text, 1, 5);
    if (!parsed.ok) {
        out.push_back(parsed.code);
        return out;
    }
    std::vector<Camera> cams = ordered_cams(state);
    for (size_t i = 0; i < cams.size(); i += 1) {
        if (cams[i].tier == parsed.value) {
            out.push_back(cam_line(cams[i]));
        }
    }
    if (out.empty()) {
        out.push_back("NONE");
    }
    return out;
}

static std::vector<std::string> query_state(State &state, const std::string &text) {
    std::vector<std::string> out;
    if (text != "ALERT" && text != "WARN" && text != "OK") {
        out.push_back("ERR BAD_SUB");
        return out;
    }
    std::vector<Camera> cams = ordered_cams(state);
    for (size_t i = 0; i < cams.size(); i += 1) {
        if (cam_state(cams[i]) == text) {
            out.push_back(cam_line(cams[i]));
        }
    }
    if (out.empty()) {
        out.push_back("NONE");
    }
    return out;
}

std::vector<std::string> do_query(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() < 2) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const std::string &sub = tokens[1];
    if (sub != "ID" && sub != "ZONE" && sub != "TIER" && sub != "STATE") {
        out.push_back("ERR BAD_SUB");
        return out;
    }
    if (tokens.size() != 3) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    if (sub == "ID") {
        return query_id(state, tokens[2]);
    }
    if (sub == "ZONE") {
        return query_zone(state, tokens[2]);
    }
    if (sub == "TIER") {
        return query_tier(state, tokens[2]);
    }
    return query_state(state, tokens[2]);
}
