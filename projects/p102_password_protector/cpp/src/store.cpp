#include "app.hpp"

using namespace std;

Entry::Entry() : id(0), score(0), fingerprint(0) {
}

Entry::Entry(int ident, const string &svc, const string &user, const string &secret)
    : id(ident), service(svc), username(user), password(secret),
      score(scorePassword(secret)), fingerprint(fingerprintOf(secret)) {
}

Entry Entry::copy() const {
    return Entry(id, service, username, password);
}

int scorePassword(const string &password) {
    int n = static_cast<int>(password.size());
    bool seen[128] = {false};
    int distinct = 0;
    bool lowerFlag = false;
    bool upperFlag = false;
    bool digitFlag = false;
    bool symbolFlag = false;
    for (int i = 0; i < n; i += 1) {
        unsigned char code = static_cast<unsigned char>(password[i]);
        if (code < 128 && !seen[code]) {
            seen[code] = true;
            distinct += 1;
        }
        char ch = password[i];
        if (ch >= 'a' && ch <= 'z') {
            lowerFlag = true;
        } else if (ch >= 'A' && ch <= 'Z') {
            upperFlag = true;
        } else if (ch >= '0' && ch <= '9') {
            digitFlag = true;
        } else {
            symbolFlag = true;
        }
    }
    int classes = (lowerFlag ? 1 : 0) + (upperFlag ? 1 : 0)
        + (digitFlag ? 1 : 0) + (symbolFlag ? 1 : 0);
    int lengthPoints = n <= 12 ? 4 * n : 48 + 2 * (n - 12);
    int distinctPoints = 2 * min(distinct, 16);
    int classPoints = 6 * classes;
    int repeatPenalty = 3 * (n - distinct);
    int raw = lengthPoints + distinctPoints + classPoints - repeatPenalty;
    return max(0, min(100, raw));
}

int64_t fingerprintOf(const string &password) {
    int64_t total = 0;
    for (size_t i = 0; i < password.size(); i += 1) {
        total = (total * 131 + static_cast<unsigned char>(password[i])) % 1000000007LL;
    }
    return total;
}

bool Vault::contains(int ident) const {
    return entries.find(ident) != entries.end();
}

Entry *Vault::get(int ident) {
    map<int, Entry>::iterator found = entries.find(ident);
    if (found == entries.end()) {
        return NULL;
    }
    return &found->second;
}

void Vault::put(const Entry &entry) {
    entries[entry.id] = entry;
}

void Vault::remove(int ident) {
    entries.erase(ident);
}

vector<Entry> Vault::allEntries() const {
    vector<Entry> result;
    for (map<int, Entry>::const_iterator it = entries.begin(); it != entries.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

int Vault::count() const {
    return static_cast<int>(entries.size());
}
