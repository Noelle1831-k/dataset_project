#include "app.hpp"

Entry::Entry() : eid(0), score(0) {
}

Entry::Entry(int id, const string &vault_name, const string &site_name,
             const string &secret, int value, const string &letter)
    : eid(id), vault(vault_name), site(site_name), password(secret), score(value), grade(letter) {
}

Vault::Vault() {
}

Store::Store() : next_id(1), gen_seq(0) {
}

Vault *Store::findVault(const string &name) {
    map<string, Vault>::iterator it = vaults.find(name);
    if (it == vaults.end()) {
        return NULL;
    }
    return &it->second;
}

Entry *Store::findEntry(int eid) {
    map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::createVault(const string &name) {
    Vault vault;
    vault.name = name;
    vaults[name] = vault;
}

bool Store::hasSite(Vault *vault, const string &site) {
    for (size_t index = 0; index < vault->entry_ids.size(); index += 1) {
        int eid = vault->entry_ids[index];
        map<int, Entry>::iterator it = entries.find(eid);
        if (it != entries.end() && it->second.site == site) {
            return true;
        }
    }
    return false;
}

bool Store::roomInVault(Vault *vault) {
    return static_cast<int>(vault->entry_ids.size()) < MAX_PER_VAULT;
}

int Store::totalEntries() {
    return static_cast<int>(entries.size());
}

Entry Store::insertEntry(Vault *vault, const string &site, const string &secret,
                         int score, const string &grade) {
    int eid = next_id;
    next_id = eid + 1;
    Entry entry(eid, vault->name, site, secret, score, grade);
    entries[eid] = entry;
    vault->entry_ids.push_back(eid);
    return entry;
}

Entry Store::dropEntry(int eid, bool &found) {
    map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        found = false;
        return Entry();
    }
    found = true;
    Entry entry = it->second;
    entries.erase(it);
    Vault *vault = findVault(entry.vault);
    if (vault != NULL) {
        for (size_t index = 0; index < vault->entry_ids.size(); index += 1) {
            if (vault->entry_ids[index] == eid) {
                vault->entry_ids.erase(vault->entry_ids.begin() + index);
                break;
            }
        }
    }
    return entry;
}

bool Store::restoreEntry(const Entry &snapshot) {
    Vault *vault = findVault(snapshot.vault);
    if (vault == NULL) {
        return false;
    }
    entries[snapshot.eid] = snapshot;
    vault->entry_ids.push_back(snapshot.eid);
    if (snapshot.eid >= next_id) {
        next_id = snapshot.eid + 1;
    }
    return true;
}

vector<Entry> Store::vaultEntries(const string &name) {
    vector<Entry> result;
    Vault *vault = findVault(name);
    if (vault == NULL) {
        return result;
    }
    for (size_t index = 0; index < vault->entry_ids.size(); index += 1) {
        int eid = vault->entry_ids[index];
        map<int, Entry>::iterator it = entries.find(eid);
        if (it != entries.end()) {
            result.push_back(it->second);
        }
    }
    return result;
}

vector<Entry> Store::allEntries() {
    vector<Entry> result;
    for (map<int, Entry>::iterator it = entries.begin(); it != entries.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}
