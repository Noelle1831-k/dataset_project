#include "app.hpp"

namespace app {

std::vector<Lesion> ordered_lesions(const std::vector<Lesion> &lesions) {
    std::vector<Lesion> copy = lesions;
    std::stable_sort(copy.begin(), copy.end(), [](const Lesion &a, const Lesion &b) {
        if (a.sev_bp != b.sev_bp) {
            return a.sev_bp > b.sev_bp;
        }
        return a.lid < b.lid;
    });
    return copy;
}

std::string cmd_query(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!store.has_study(args[0])) {
        return "ERR NO_STUDY";
    }
    std::vector<Lesion> lesions = store.lesions_of(args[0]);
    if (lesions.empty()) {
        return "QUERY " + args[0] + " EMPTY";
    }
    std::vector<Lesion> ordered = ordered_lesions(lesions);
    std::string out;
    for (std::size_t i = 0; i < ordered.size(); i++) {
        if (i > 0) {
            out += "\n";
        }
        out += "LESION " + ordered[i].lid + " " + std::to_string(ordered[i].sev_bp)
               + " " + tier_of(ordered[i].sev_bp);
    }
    return out;
}

bool match_field(const Lesion &lesion, const std::string &field, int value) {
    if (field == "area") {
        return lesion.area == value;
    }
    if (field == "contrast") {
        return lesion.contrast == value;
    }
    if (field == "margin") {
        return lesion.margin == value;
    }
    if (field == "count") {
        return lesion.count == value;
    }
    return false;
}

std::vector<Lesion> scan(Store &store, const std::string &field, int value) {
    std::vector<Lesion> hits;
    std::map<std::string, Lesion>::const_iterator it = store.lesions.begin();
    while (it != store.lesions.end()) {
        if (match_field(it->second, field, value)) {
            hits.push_back(it->second);
        }
        ++it;
    }
    return hits;
}

int region_count(const Store &store, const std::string &region) {
    int total = 0;
    for (std::size_t i = 0; i < store.order.size(); i++) {
        std::map<std::string, Study>::const_iterator it = store.studies.find(store.order[i]);
        if (it == store.studies.end()) {
            continue;
        }
        if (it->second.region == region) {
            total += 1;
        }
    }
    return total;
}

bool parse_rank_args(const std::vector<std::string> &args, int &out) {
    if (args.size() != 1) {
        return false;
    }
    int k = 0;
    if (!parse_int(args[0], k)) {
        return false;
    }
    if (k < 1) {
        return false;
    }
    out = k;
    return true;
}

}  // namespace app
