#include "app.hpp"

namespace app {

void Lesion::recompute() {
    sev_bp = severity_bp(area, contrast, margin, count);
    malignant = is_malignant(area, contrast, margin);
}

Lesion Lesion::snapshot() const {
    Lesion copy;
    copy.lid = lid;
    copy.sid = sid;
    copy.area = area;
    copy.contrast = contrast;
    copy.margin = margin;
    copy.count = count;
    copy.sev_bp = sev_bp;
    copy.malignant = malignant;
    return copy;
}

void Store::reset() {
    studies.clear();
    lesions.clear();
    order.clear();
    undo.clear();
}

void Store::add_study(const Study &study) {
    studies[study.sid] = study;
    order.push_back(study.sid);
}

void Store::add_lesion(const Lesion &lesion) {
    lesions[lesion.lid] = lesion;
    std::map<std::string, Study>::iterator it = studies.find(lesion.sid);
    if (it != studies.end()) {
        it->second.lesions.push_back(lesion.lid);
    }
}

bool Store::remove_lesion(const std::string &lid) {
    std::map<std::string, Lesion>::iterator it = lesions.find(lid);
    if (it == lesions.end()) {
        return false;
    }
    std::string sid = it->second.sid;
    lesions.erase(it);
    std::map<std::string, Study>::iterator parent = studies.find(sid);
    if (parent != studies.end()) {
        std::vector<std::string> &ids = parent->second.lesions;
        for (std::size_t i = 0; i < ids.size(); i++) {
            if (ids[i] == lid) {
                ids.erase(ids.begin() + static_cast<long>(i));
                break;
            }
        }
    }
    return true;
}

std::vector<Lesion> Store::lesions_of(const std::string &sid) const {
    std::vector<Lesion> found;
    std::map<std::string, Study>::const_iterator it = studies.find(sid);
    if (it == studies.end()) {
        return found;
    }
    const std::vector<std::string> &ids = it->second.lesions;
    for (std::size_t i = 0; i < ids.size(); i++) {
        std::map<std::string, Lesion>::const_iterator lesion = lesions.find(ids[i]);
        if (lesion != lesions.end()) {
            found.push_back(lesion->second);
        }
    }
    return found;
}

std::vector<Lesion> Store::all_lesions() const {
    std::vector<Lesion> found;
    std::map<std::string, Lesion>::const_iterator it = lesions.begin();
    while (it != lesions.end()) {
        found.push_back(it->second);
        ++it;
    }
    return found;
}

bool Store::has_study(const std::string &sid) const {
    return studies.find(sid) != studies.end();
}

bool Store::has_lesion(const std::string &lid) const {
    return lesions.find(lid) != lesions.end();
}

}  // namespace app
