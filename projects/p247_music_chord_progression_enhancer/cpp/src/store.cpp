// Progression container: id lookup, deterministic ordering and capacity scans.

#include "app.hpp"

int Store::count() const {
    return (int)progs.size();
}

bool Store::exists(const std::string &pid) const {
    return progs.find(pid) != progs.end();
}

Prog *Store::get(const std::string &pid) {
    std::map<std::string, Prog>::iterator it = progs.find(pid);
    if (it == progs.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::create(const std::string &pid, const std::string &key,
                   const std::string &mode, const std::vector<Chord> &chords) {
    if (exists(pid)) {
        return false;
    }
    Prog item;
    item.id = pid;
    item.key = key;
    item.mode = mode;
    item.chords = chords;
    progs[pid] = item;
    return true;
}

bool Store::setChords(const std::string &pid, const std::vector<Chord> &chords) {
    Prog *prog = get(pid);
    if (prog == NULL) {
        return false;
    }
    prog->chords = chords;
    return true;
}

bool Store::remove(const std::string &pid) {
    if (!exists(pid)) {
        return false;
    }
    progs.erase(pid);
    return true;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> out;
    for (std::map<std::string, Prog>::const_iterator it = progs.begin(); it != progs.end(); ++it) {
        out.push_back(it->first);
    }
    return out;
}

int Store::totalChords() const {
    int total = 0;
    for (std::map<std::string, Prog>::const_iterator it = progs.begin(); it != progs.end(); ++it) {
        total += (int)it->second.chords.size();
    }
    return total;
}

int Store::longest() const {
    int best = 0;
    for (std::map<std::string, Prog>::const_iterator it = progs.begin(); it != progs.end(); ++it) {
        int n = (int)it->second.chords.size();
        if (n > best) {
            best = n;
        }
    }
    return best;
}
