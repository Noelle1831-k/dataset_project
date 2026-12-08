#include "common.hpp"

namespace engine {

Motif& Registry::add_motif(Motif motif) {
    if (motifs_.count(motif.ident) != 0) {
        throw ProtocolError("EXISTS");
    }
    if (motifs_.size() >= MAX_MOTIFS) {
        throw ProtocolError("LIMIT");
    }
    const auto result = motifs_.emplace(motif.ident, std::move(motif));
    stats_["defines"] += 1;
    return result.first->second;
}

const Motif& Registry::motif(const std::string& ident) const {
    const auto found = motifs_.find(ident);
    if (found == motifs_.end()) {
        throw ProtocolError("NO_MOTIF");
    }
    return found->second;
}

Panel& Registry::add_panel(const std::string& name, i64 width, i64 height) {
    if (panels_.count(name) != 0) {
        throw ProtocolError("EXISTS");
    }
    if (panels_.size() >= MAX_PANELS) {
        throw ProtocolError("LIMIT");
    }
    const auto result = panels_.emplace(name, Panel{name, width, height, 1, {}});
    stats_["frames"] += 1;
    return result.first->second;
}

Panel& Registry::panel(const std::string& name) {
    const auto found = panels_.find(name);
    if (found == panels_.end()) {
        throw ProtocolError("NO_PANEL");
    }
    return found->second;
}

std::size_t Registry::slot_index(const Panel& panel, i64 slot) const {
    for (std::size_t index = 0; index < panel.placements.size(); ++index) {
        if (panel.placements[index].slot == slot) {
            return index;
        }
    }
    throw ProtocolError("NO_SLOT");
}

std::vector<Motif> Registry::library() const {
    std::vector<Motif> motifs;
    motifs.reserve(motifs_.size());
    for (const auto& entry : motifs_) {
        motifs.push_back(entry.second);
    }
    return motifs;
}

void Registry::bump(const std::string& key) {
    stats_[key] += 1;
}

}  // namespace engine
