#include "common.hpp"

namespace engine {

using namespace std;

bool valid_token(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char value : text) {
        unsigned char byte = static_cast<unsigned char>(value);
        if (!(std::isalnum(byte) || value == '_' || value == '-')) {
            return false;
        }
    }
    return true;
}

static bool valid_ipv4(const string &text) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t dot = text.find('.', start);
        parts.push_back(text.substr(start, dot == string::npos ? string::npos : dot - start));
        if (dot == string::npos) {
            break;
        }
        start = dot + 1;
    }
    if (parts.size() != 4) {
        return false;
    }
    for (const string &part : parts) {
        if (part.empty() || (part.size() > 1 && part[0] == '0')) {
            return false;
        }
        for (char value : part) {
            if (!std::isdigit(static_cast<unsigned char>(value))) {
                return false;
            }
        }
        if (std::stoi(part) > 255) {
            return false;
        }
    }
    return true;
}

string parse_state(const string &raw) {
    string state = to_upper(raw);
    if (state != "OPEN" && state != "ACKED" && state != "SUPPRESSED") {
        throw Error{Status::BadValue};
    }
    return state;
}

string severity(i64 risk, const string &state) {
    if (state == "SUPPRESSED" || risk < 750) {
        return "NONE";
    }
    return risk >= 900 ? "CRITICAL" : "HIGH";
}

Node build_node(const map<string, string> &pairs) {
    const vector<string> required = {"id", "ip", "zone", "kind", "risk"};
    require_keys(pairs, required, required);
    Node node;
    node.id = pairs.at("id");
    node.ip = pairs.at("ip");
    node.zone = pairs.at("zone");
    node.kind = to_upper(pairs.at("kind"));
    if (!valid_token(node.id) || !valid_token(node.zone, 16) || !valid_ipv4(node.ip) ||
        (node.kind != "EDGE" && node.kind != "CORE" && node.kind != "DB" &&
         node.kind != "IOT" && node.kind != "USER")) {
        throw Error{Status::BadValue};
    }
    node.risk = bounded_int(pairs.at("risk"), 0, 1000);
    node.state = "OPEN";
    return node;
}

} // namespace engine
