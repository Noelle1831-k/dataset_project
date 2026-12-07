#include "app.hpp"

namespace {

bool list_less(Item *a, Item *b) {
    if (a->risk != b->risk) {
        return a->risk > b->risk;
    }
    return a->id < b->id;
}

std::string upper_word(const std::string &word) {
    std::string out = word;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

}  // namespace

std::vector<std::string> do_list(Store &store,
                                 const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() < 1 || args.size() > 2) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::string status = upper_word(args[0]);
    if (status != "OPEN" && status != "QUARANTINED" && status != "REMOVED" &&
        status != "ALL") {
        out.push_back("ERR BAD_STATUS");
        return out;
    }
    std::string kind = "";
    bool has_kind = false;
    if (args.size() == 2) {
        if (!valid_kind(args[1])) {
            out.push_back("ERR BAD_KIND");
            return out;
        }
        kind = args[1];
        has_kind = true;
    }
    std::string lower = status;
    for (std::size_t i = 0; i < lower.size(); ++i) {
        lower[i] = static_cast<char>(lower[i] - 'A' + 'a');
    }
    std::vector<Item *> rows = store.select(status == "ALL" ? "ALL" : lower);
    if (has_kind) {
        std::vector<Item *> kept;
        for (std::size_t i = 0; i < rows.size(); ++i) {
            if (rows[i]->kind == kind) {
                kept.push_back(rows[i]);
            }
        }
        rows = kept;
    }
    std::sort(rows.begin(), rows.end(), list_less);
    out.push_back("OK LIST " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Item *item = rows[i];
        out.push_back(item->id + " " + item->kind + " " +
                      std::to_string(item->risk) + " " +
                      std::to_string(item->obs) + " " + item->status + " " +
                      item->name);
    }
    return out;
}
