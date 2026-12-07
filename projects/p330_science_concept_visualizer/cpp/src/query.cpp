#include "app.hpp"

bool scene_matches(const Scene &scene, const std::string &domain,
                   ll low, ll high, const std::string &tag) {
    if (!domain.empty() && scene.domain != domain) {
        return false;
    }
    if (scene.duration < low || scene.duration > high) {
        return false;
    }
    if (!tag.empty()) {
        std::set<std::string> seen;
        for (size_t index = 0; index < scene.tags.size(); index += 1) {
            seen.insert(scene.tags[index]);
        }
        if (seen.count(tag) == 0) {
            return false;
        }
    }
    return true;
}

std::string query_scenes(Store &store,
                         const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR BAD_ARGS";
    }
    std::string domain;
    if (args[0] != "*") {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
    }
    ll low = 0;
    ll high = 0;
    if (!parse_int(args[1], low)) {
        return "ERR BAD_NUM";
    }
    if (!parse_int(args[2], high)) {
        return "ERR BAD_NUM";
    }
    if (low > high) {
        return "ERR BAD_RANGE";
    }
    std::string tag;
    if (args[3] == "-") {
        tag.clear();
    } else if (is_word(args[3], 24)) {
        tag = args[3];
    } else {
        return "ERR BAD_TAGS";
    }
    std::vector<std::string> hits;
    std::vector<std::string> ids = store.ids();
    for (size_t index = 0; index < ids.size(); index += 1) {
        const Scene *scene = store.find(ids[index]);
        if (scene != NULL && scene_matches(*scene, domain, low, high, tag)) {
            hits.push_back(ids[index]);
        }
    }
    if (hits.empty()) {
        return "OK QUERY 0";
    }
    std::string joined;
    for (size_t index = 0; index < hits.size(); index += 1) {
        if (index > 0) {
            joined += " ";
        }
        joined += hits[index];
    }
    return "OK QUERY " + std::to_string(hits.size()) + " " + joined;
}
