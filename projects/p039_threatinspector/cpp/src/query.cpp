#include "app.hpp"

std::vector<std::string> cmd_scan(const std::vector<std::string> &tokens,
                                  const Store &st) {
    if (!arity(tokens, 2)) {
        return error_line("ARG_COUNT");
    }
    std::string fid = parse_id(tokens[1]);
    if (fid.empty()) {
        return error_line("BAD_ID");
    }
    std::map<std::string, Rec>::const_iterator it = st.items.find(fid);
    if (it == st.items.end()) {
        return error_line("NOT_FOUND");
    }
    int threat = threat_of(it->second);
    std::vector<std::string> lines;
    lines.push_back("SCAN " + fid + " " + std::to_string(threat) + " " +
                    verdict_of(threat) + " " + action_of(threat));
    return lines;
}

std::vector<std::string> cmd_list(const std::vector<std::string> &tokens,
                                  const Store &st) {
    if (!arity(tokens, 3)) {
        return error_line("ARG_COUNT");
    }
    std::string cls_token = tokens[1];
    if (cls_token != "ALL" && parse_class(cls_token).empty()) {
        return error_line("BAD_CLASS");
    }
    int min_score = 0;
    if (!parse_int(tokens[2], 0, 100, min_score)) {
        return error_line("BAD_INT");
    }
    std::vector<std::string> lines;
    for (const std::string &fid : sorted_ids(st)) {
        const Rec &rec = st.items.at(fid);
        if (cls_token != "ALL" && rec.cls != cls_token) {
            continue;
        }
        if (rec.score < min_score) {
            continue;
        }
        lines.push_back("ITEM " + rec.fid + " " + rec.name + " " +
                        std::to_string(rec.score) + " " + rec.cls + " " +
                        std::to_string(rec.flags) + " " +
                        std::to_string(threat_of(rec)));
    }
    if (lines.empty()) {
        lines.push_back("EMPTY");
    }
    return lines;
}
