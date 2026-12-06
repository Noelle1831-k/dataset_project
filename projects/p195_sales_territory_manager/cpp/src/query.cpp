#include "app.hpp"

namespace qry {

std::string terr_line(const Terr &item) {
    std::string who = item.rep.empty() ? "-" : item.rep;
    return "TERR " + item.tid + " " + std::to_string(item.quota) + " " + std::to_string(item.sales) + " " + item.region + " " + who + " " + item.name;
}

static std::vector<Terr *> sorted_terrs(Store &st) {
    std::vector<Terr *> out;
    for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
        out.push_back(&st.terrs[i]);
    }
    std::sort(out.begin(), out.end(), [](Terr *a, Terr *b) { return a->tid < b->tid; });
    return out;
}

std::vector<std::string> query_cmd(Store &st, const std::string &rest) {
    std::vector<std::string> tokens = prs::tokenize(rest);
    std::vector<std::string> out;
    if (tokens.empty()) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    const std::string &head = tokens[0];
    if (head == "ALL") {
        if (tokens.size() != 1) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        std::vector<Terr *> rows = sorted_terrs(st);
        if (rows.empty()) {
            return std::vector<std::string>(1, "OK EMPTY");
        }
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            out.push_back(terr_line(*rows[i]));
        }
        return out;
    }
    if (head == "REP") {
        if (tokens.size() != 2) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        Rep *rep = store::find_rep(st, tokens[1]);
        if (rep == nullptr) {
            return std::vector<std::string>(1, "ERR NOENT");
        }
        std::vector<Terr *> held = store::assigned_terrs(st, rep->rid);
        long long total = 0;
        for (std::size_t i = 0; i < held.size(); i += 1) {
            total += held[i]->sales;
        }
        long long active = rep->active ? 1 : 0;
        out.push_back("REP " + rep->rid + " " + std::to_string(active) + " " + std::to_string(static_cast<long long>(held.size())) + " " + std::to_string(total) + " " + rep->name);
        for (std::size_t i = 0; i < held.size(); i += 1) {
            out.push_back(terr_line(*held[i]));
        }
        return out;
    }
    if (head == "REGION") {
        if (tokens.size() != 2) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        const std::string &region = tokens[1];
        if (!prs::valid_region(region)) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        long long count = 0;
        long long sales = 0;
        long long quota = 0;
        for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
            if (st.terrs[i].region != region) {
                continue;
            }
            count += 1;
            sales += st.terrs[i].sales;
            quota += st.terrs[i].quota;
        }
        if (count == 0) {
            return std::vector<std::string>(1, "OK EMPTY");
        }
        out.push_back("REGION " + region + " " + std::to_string(count) + " " + std::to_string(sales) + " " + std::to_string(quota));
        std::vector<Terr *> rows = sorted_terrs(st);
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            if (rows[i]->region == region) {
                out.push_back(terr_line(*rows[i]));
            }
        }
        return out;
    }
    if (tokens.size() != 1) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    Terr *item = store::find_terr(st, tokens[0]);
    if (item == nullptr) {
        return std::vector<std::string>(1, "ERR NOENT");
    }
    out.push_back(terr_line(*item));
    return out;
}

}
