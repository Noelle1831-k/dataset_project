#include "app.hpp"

Store::Store() {
    totalCommits = 0;
}

Dev *Store::dev(const std::string &did) {
    std::map<std::string, Dev>::iterator it = devs.find(did);
    if (it == devs.end()) {
        return NULL;
    }
    return &it->second;
}

CodeFile *Store::code(const std::string &fid) {
    std::map<std::string, CodeFile>::iterator it = files.find(fid);
    if (it == files.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::nameTaken(const std::string &name) const {
    std::map<std::string, Dev>::const_iterator it = devs.begin();
    while (it != devs.end()) {
        if (it->second.name == name) {
            return true;
        }
        ++it;
    }
    return false;
}

bool Store::pathTaken(const std::string &path) const {
    std::map<std::string, CodeFile>::const_iterator it = files.begin();
    while (it != files.end()) {
        if (it->second.path == path) {
            return true;
        }
        ++it;
    }
    return false;
}

int Store::lockLoad(const std::string &did) const {
    int load = 0;
    std::map<std::string, CodeFile>::const_iterator it = files.begin();
    while (it != files.end()) {
        if (it->second.locked && it->second.lock == did) {
            load++;
        }
        ++it;
    }
    return load;
}

long long Store::totalLines() const {
    long long total = 0;
    std::map<std::string, CodeFile>::const_iterator it = files.begin();
    while (it != files.end()) {
        total += it->second.lines;
        ++it;
    }
    return total;
}

long long Store::totalChanged() const {
    long long total = 0;
    std::map<std::string, Dev>::const_iterator it = devs.begin();
    while (it != devs.end()) {
        total += it->second.changed;
        ++it;
    }
    return total;
}
