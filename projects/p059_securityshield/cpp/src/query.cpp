#include "app.hpp"

bool idBefore(const Device *a, const Device *b) {
    return a->id < b->id;
}

std::vector<std::string> renderList(State &state, const std::string &cls) {
    std::vector<Device *> chosen;
    for (size_t i = 0; i < state.devices.size(); i += 1) {
        if (cls == "ALL" || state.devices[i].cls == cls) {
            chosen.push_back(&state.devices[i]);
        }
    }
    std::sort(chosen.begin(), chosen.end(), idBefore);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        Device *dev = chosen[i];
        int score = scoreDevice(state, *dev);
        int opens = openCount(state, dev->id);
        lines.push_back(dev->id + " " + dev->cls + " " + std::to_string(dev->crit) +
                        " " + std::to_string(score) + " " + std::to_string(opens));
    }
    return lines;
}

bool openBefore(const Vuln *a, const Vuln *b) {
    if (a->sev != b->sev) {
        return a->sev > b->sev;
    }
    if (a->cvss != b->cvss) {
        return a->cvss > b->cvss;
    }
    return a->vid < b->vid;
}

std::vector<std::string> renderOpen(State &state, const std::string &devId) {
    std::vector<Vuln *> vulns;
    deviceVulns(state, devId, vulns);
    std::vector<Vuln *> opens;
    for (size_t i = 0; i < vulns.size(); i += 1) {
        if (!vulns[i]->patched) {
            opens.push_back(vulns[i]);
        }
    }
    std::sort(opens.begin(), opens.end(), openBefore);
    std::vector<std::string> lines;
    lines.push_back("OPEN " + std::to_string(opens.size()));
    for (size_t i = 0; i < opens.size(); i += 1) {
        Vuln *vuln = opens[i];
        lines.push_back(vuln->vid + " " + std::to_string(vuln->sev) + " " +
                        std::to_string(vuln->cvss));
    }
    return lines;
}
