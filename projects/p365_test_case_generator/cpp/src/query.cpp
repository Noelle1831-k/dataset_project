#include "app.hpp"

std::string op_list(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() < 2 || tok.size() > 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int kind = -1;
    if (tok.size() == 3) {
        kind = parse_kind(tok[2]);
        if (kind < 0) {
            return "ERR KIND";
        }
    }
    std::vector<const Case *> rows = sort_cases(*suite, kind, 0);
    std::string out;
    for (size_t i = 0; i < rows.size(); i++) {
        out += format_case(*rows[i]);
        out += "\n";
    }
    out += "END LIST " + std::to_string(rows.size());
    return out;
}

std::string op_find(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 4) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int kind = parse_kind(tok[2]);
    if (kind < 0) {
        return "ERR KIND";
    }
    int minwt = 0;
    if (!parse_int(tok[3], minwt)) {
        return "ERR WEIGHT";
    }
    if (minwt < 0 || minwt > 10000) {
        return "ERR WEIGHT";
    }
    std::vector<const Case *> rows = sort_cases(*suite, kind, minwt);
    std::string out;
    for (size_t i = 0; i < rows.size(); i++) {
        out += format_case(*rows[i]);
        out += "\n";
    }
    out += "END FIND " + std::to_string(rows.size());
    return out;
}
