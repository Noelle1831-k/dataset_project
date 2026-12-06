#include "app.hpp"

State newState() {
    State state;
    state.budget = BUDGET_START;
    return state;
}

Device *findDevice(State &state, const std::string &devId) {
    for (size_t i = 0; i < state.devices.size(); i += 1) {
        if (state.devices[i].id == devId) {
            return &state.devices[i];
        }
    }
    return NULL;
}

Vuln *findVuln(State &state, const std::string &vulnId) {
    for (size_t i = 0; i < state.vulns.size(); i += 1) {
        if (state.vulns[i].vid == vulnId) {
            return &state.vulns[i];
        }
    }
    return NULL;
}

void deviceVulns(State &state, const std::string &devId, std::vector<Vuln *> &out) {
    out.clear();
    for (size_t i = 0; i < state.vulns.size(); i += 1) {
        if (state.vulns[i].dev == devId) {
            out.push_back(&state.vulns[i]);
        }
    }
}

int openCount(State &state, const std::string &devId) {
    int total = 0;
    for (size_t i = 0; i < state.vulns.size(); i += 1) {
        if (state.vulns[i].dev == devId && !state.vulns[i].patched) {
            total += 1;
        }
    }
    return total;
}

int patchedCount(State &state, const std::string &devId) {
    int total = 0;
    for (size_t i = 0; i < state.vulns.size(); i += 1) {
        if (state.vulns[i].dev == devId && state.vulns[i].patched) {
            total += 1;
        }
    }
    return total;
}

int verdictCount(State &state, const std::string &devId, const std::string &verdict) {
    int total = 0;
    for (size_t i = 0; i < state.attempts.size(); i += 1) {
        if (state.attempts[i].dev == devId && state.attempts[i].verdict == verdict) {
            total += 1;
        }
    }
    return total;
}

bool addDevice(State &state, const std::string &devId, const std::string &name,
               const std::string &cls, int crit) {
    if (static_cast<int>(state.devices.size()) >= MAX_DEVICES) {
        return false;
    }
    Device dev;
    dev.id = devId;
    dev.name = name;
    dev.cls = cls;
    dev.crit = crit;
    state.devices.push_back(dev);
    return true;
}

bool addVuln(State &state, const std::string &devId, const std::string &vulnId,
             int sev, int cvss) {
    if (static_cast<int>(state.vulns.size()) >= MAX_VULNS) {
        return false;
    }
    Vuln vuln;
    vuln.vid = vulnId;
    vuln.dev = devId;
    vuln.sev = sev;
    vuln.cvss = cvss;
    vuln.patched = false;
    state.vulns.push_back(vuln);
    return true;
}

bool dropVuln(State &state, const std::string &vulnId) {
    size_t i = 0;
    while (i < state.vulns.size()) {
        if (state.vulns[i].vid == vulnId) {
            state.vulns.erase(state.vulns.begin() + static_cast<long>(i));
            return true;
        }
        i += 1;
    }
    return false;
}

bool dropDevice(State &state, const std::string &devId) {
    size_t i = 0;
    while (i < state.devices.size()) {
        if (state.devices[i].id == devId) {
            state.devices.erase(state.devices.begin() + static_cast<long>(i));
            break;
        }
        i += 1;
    }
    i = 0;
    while (i < state.vulns.size()) {
        if (state.vulns[i].dev == devId) {
            state.vulns.erase(state.vulns.begin() + static_cast<long>(i));
        } else {
            i += 1;
        }
    }
    i = 0;
    while (i < state.attempts.size()) {
        if (state.attempts[i].dev == devId) {
            state.attempts.erase(state.attempts.begin() + static_cast<long>(i));
        } else {
            i += 1;
        }
    }
    return true;
}

bool addAttempt(State &state, const std::string &devId, const std::string &verdict) {
    if (static_cast<int>(state.attempts.size()) >= MAX_ATTEMPTS) {
        return false;
    }
    Attempt att;
    att.dev = devId;
    att.verdict = verdict;
    state.attempts.push_back(att);
    return true;
}

bool dropLastAttempt(State &state, const std::string &devId) {
    int i = static_cast<int>(state.attempts.size()) - 1;
    while (i >= 0) {
        if (state.attempts[i].dev == devId) {
            state.attempts.erase(state.attempts.begin() + static_cast<long>(i));
            return true;
        }
        i -= 1;
    }
    return false;
}
