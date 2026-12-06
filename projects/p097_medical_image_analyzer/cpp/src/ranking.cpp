#include "app.hpp"

namespace app {

std::vector<Lesion> rank_all(const std::vector<Lesion> &lesions) {
    std::vector<Lesion> copy = lesions;
    std::stable_sort(copy.begin(), copy.end(), [](const Lesion &a, const Lesion &b) {
        if (a.sev_bp != b.sev_bp) {
            return a.sev_bp > b.sev_bp;
        }
        if (a.area != b.area) {
            return a.area > b.area;
        }
        return a.lid < b.lid;
    });
    return copy;
}

std::vector<Lesion> top_k(const std::vector<Lesion> &lesions, int k) {
    std::vector<Lesion> ordered = rank_all(lesions);
    std::vector<Lesion> trimmed;
    int limit = k;
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    for (int i = 0; i < limit; i++) {
        trimmed.push_back(ordered[static_cast<std::size_t>(i)]);
    }
    return trimmed;
}

std::string cmd_rank(Store &store, const std::vector<std::string> &args) {
    int k = 0;
    if (!parse_rank_args(args, k)) {
        return "ERR ARG";
    }
    std::vector<Lesion> lesions = store.all_lesions();
    if (lesions.empty()) {
        return "RANK EMPTY";
    }
    std::vector<Lesion> picked = top_k(lesions, k);
    std::string out;
    for (std::size_t i = 0; i < picked.size(); i++) {
        if (i > 0) {
            out += "\n";
        }
        out += "RANK " + std::to_string(static_cast<int>(i) + 1) + " " + picked[i].lid
               + " " + picked[i].sid + " " + std::to_string(picked[i].sev_bp);
    }
    return out;
}

std::string worst_tier(const std::vector<Lesion> &lesions) {
    if (lesions.empty()) {
        return "MINIMAL";
    }
    std::vector<Lesion> ordered = rank_all(lesions);
    return tier_of(ordered[0].sev_bp);
}

int average_area(const std::vector<Lesion> &lesions) {
    if (lesions.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < lesions.size(); i++) {
        total += lesions[i].area;
    }
    return static_cast<int>(total / static_cast<long long>(lesions.size()));
}

}  // namespace app
