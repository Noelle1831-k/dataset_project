#include "app.hpp"

static const string POOLS[4] = {
    "abcdefghijklmnopqrstuvwxyz",
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789",
    "!@#$%^&*()-_=+",
};
static const string FULL_POOL =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+";

static uint32_t nextSeed(uint32_t seed) {
    return (seed * 1103515245u + 12345u) & 0x7fffffffu;
}

vector<string> vaultNew(Store &store, History &history, const vector<string> &tokens) {
    (void)history;
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARG");
    }
    const string &name = tokens[1];
    if (!validVaultName(name)) {
        return vector<string>(1, "ERR NAME");
    }
    if (store.findVault(name) != NULL) {
        return vector<string>(1, "ERR EXISTS");
    }
    if (static_cast<int>(store.vaults.size()) >= MAX_VAULTS) {
        return vector<string>(1, "ERR LIMIT");
    }
    store.createVault(name);
    return vector<string>(1, "OK VAULT " + name);
}

vector<string> addEntry(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>(1, "ERR ARG");
    }
    const string &vault_name = tokens[1];
    const string &site = tokens[2];
    const string &password = tokens[3];
    if (!validVaultName(vault_name)) {
        return vector<string>(1, "ERR NAME");
    }
    Vault *vault = store.findVault(vault_name);
    if (vault == NULL) {
        return vector<string>(1, "ERR NOVAULT");
    }
    if (!validSite(site)) {
        return vector<string>(1, "ERR SITE");
    }
    int size = static_cast<int>(password.size());
    if (size < PASSWORD_MIN || size > PASSWORD_MAX) {
        return vector<string>(1, "ERR LEN");
    }
    if (!validPassword(password)) {
        return vector<string>(1, "ERR CHAR");
    }
    if (store.hasSite(vault, site)) {
        return vector<string>(1, "ERR DUP");
    }
    if (!store.roomInVault(vault) || store.totalEntries() >= MAX_ENTRIES) {
        return vector<string>(1, "ERR FULL");
    }
    int score = scorePassword(password);
    string grade = gradeOf(score);
    Entry entry = store.insertEntry(vault, site, password, score, grade);
    history.push("ADD", entry.eid, entry, false);
    return vector<string>(1, "OK " + to_string(entry.eid) + " " + to_string(score) + " " + grade);
}

vector<string> editEntry(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>(1, "ERR ARG");
    }
    int eid = 0;
    if (!parseUint(tokens[1], 1, 999999999, eid)) {
        return vector<string>(1, "ERR ARG");
    }
    const string &password = tokens[2];
    Entry *entry = store.findEntry(eid);
    if (entry == NULL) {
        return vector<string>(1, "ERR NOID");
    }
    int size = static_cast<int>(password.size());
    if (size < PASSWORD_MIN || size > PASSWORD_MAX) {
        return vector<string>(1, "ERR LEN");
    }
    if (!validPassword(password)) {
        return vector<string>(1, "ERR CHAR");
    }
    int score = scorePassword(password);
    string grade = gradeOf(score);
    Entry previous = *entry;
    history.push("EDIT", eid, previous, true);
    entry->password = password;
    entry->score = score;
    entry->grade = grade;
    return vector<string>(1, "OK " + to_string(eid) + " " + to_string(score) + " " + grade);
}

vector<string> deleteEntry(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARG");
    }
    int eid = 0;
    if (!parseUint(tokens[1], 1, 999999999, eid)) {
        return vector<string>(1, "ERR ARG");
    }
    Entry *entry = store.findEntry(eid);
    if (entry == NULL) {
        return vector<string>(1, "ERR NOID");
    }
    Entry previous = *entry;
    history.push("DEL", eid, previous, true);
    bool found = false;
    store.dropEntry(eid, found);
    return vector<string>(1, "OK " + to_string(eid));
}

vector<string> genPassword(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>(1, "ERR ARG");
    }
    int length = 0;
    if (!parseUint(tokens[1], 0, 100000, length)) {
        return vector<string>(1, "ERR ARG");
    }
    if (length < 4 || length > 64) {
        return vector<string>(1, "ERR LEN");
    }
    vector<int> ids;
    if (!modeClasses(tokens[2], ids)) {
        return vector<string>(1, "ERR MODE");
    }
    int needed = static_cast<int>(ids.size());
    if (length < needed) {
        return vector<string>(1, "ERR LEN");
    }
    store.gen_seq += 1;
    uint32_t seed = (static_cast<uint32_t>(store.gen_seq) * 2654435761u + 1013904223u) & 0x7fffffffu;
    string chars;
    for (int index = 0; index < length; index += 1) {
        seed = nextSeed(seed);
        chars.push_back(FULL_POOL[seed % FULL_POOL.size()]);
    }
    int step = length / needed;
    for (int index = 0; index < needed; index += 1) {
        seed = nextSeed(seed);
        const string &pool = POOLS[ids[index]];
        chars[index * step] = pool[seed % pool.size()];
    }
    return vector<string>(1, "OK " + chars);
}
