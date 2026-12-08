#include "common.hpp"

namespace engine {

namespace {

bool motif_before(const Motif& left, const Motif& right) {
    if (left.area() != right.area()) {
        return left.area() > right.area();
    }
    if (left.ink != right.ink) {
        return left.ink > right.ink;
    }
    return left.ident < right.ident;
}

bool placement_before(const Placement& left, const Placement& right) {
    const i64 left_area = left.area_bps();
    const i64 right_area = right.area_bps();
    if (left_area != right_area) {
        return left_area > right_area;
    }
    return left.slot < right.slot;
}

}  // namespace

std::vector<Motif> filter_motifs(const std::vector<Motif>& motifs,
                                 const std::string& kind, i64 low_ink,
                                 i64 high_ink) {
    std::vector<Motif> selected;
    for (const Motif& motif : motifs) {
        const bool kind_ok = kind == "ANY" || motif.kind == kind;
        if (kind_ok && low_ink <= motif.ink && motif.ink <= high_ink) {
            selected.push_back(motif);
        }
    }
    std::sort(selected.begin(), selected.end(), motif_before);
    return selected;
}

std::vector<Placement> top_placements(const std::vector<Placement>& placements,
                                      std::size_t top_k) {
    std::vector<Placement> ranked = placements;
    std::sort(ranked.begin(), ranked.end(), placement_before);
    if (ranked.size() > top_k) {
        ranked.resize(top_k);
    }
    return ranked;
}

}  // namespace engine
