#include "app.hpp"

namespace {

bool top_less(Item *a, Item *b) {
    if (a->risk != b->risk) {
        return a->risk > b->risk;
    }
    if (a->obs != b->obs) {
        return a->obs > b->obs;
    }
    return a->id < b->id;
}

}  // namespace

std::vector<std::string> do_top(Store &store,
                                const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() < 1 || args.size() > 2) {
        out.push_back("ERR ARGS");
        return out;
    }
    int limit = 0;
    if (!parse_bounded(args[0], 1, 100, limit)) {
        out.push_back("ERR BAD_K");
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
    std::vector<Item *> rows = store.active();
    if (has_kind) {
        std::vector<Item *> kept;
        for (std::size_t i = 0; i < rows.size(); ++i) {
            if (rows[i]->kind == kind) {
                kept.push_back(rows[i]);
            }
        }
        rows = kept;
    }
    std::sort(rows.begin(), rows.end(), top_less);
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<std::size_t>(limit));
    }
    out.push_back("OK TOP " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Item *item = rows[i];
        out.push_back(std::to_string(i + 1) + " " + item->id + " " +
                      item->kind + " " + std::to_string(item->risk) + " " +
                      std::to_string(item->obs));
    }
    return out;
}
