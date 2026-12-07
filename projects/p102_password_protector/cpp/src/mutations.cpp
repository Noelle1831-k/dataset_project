#include "app.hpp"

using namespace std;

namespace {
const int MAX_ID = 1000000;
}

string addAccount(Vault &vault, History &history, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parseIntToken(tokens[1], 1, MAX_ID, id)) {
        return "ERR ARG";
    }
    if (!isToken(tokens[2]) || !isToken(tokens[3]) || !isToken(tokens[4])) {
        return "ERR ARG";
    }
    if (vault.contains(id)) {
        return "ERR DUP_ID";
    }
    Entry entry(id, tokens[2], tokens[3], tokens[4]);
    history.record(id, NULL);
    vault.put(entry);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK ADD %d %d", id, entry.score);
    return string(buffer);
}

string updateAccount(Vault &vault, History &history, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parseIntToken(tokens[1], 1, MAX_ID, id) || !isToken(tokens[3])) {
        return "ERR ARG";
    }
    Entry *old = vault.get(id);
    if (old == NULL) {
        return "ERR NOT_FOUND";
    }
    string field = tokens[2];
    if (field != "service" && field != "user" && field != "password") {
        return "ERR FIELD";
    }
    Entry replacement = old->copy();
    if (field == "service") {
        replacement.service = tokens[3];
    } else if (field == "user") {
        replacement.username = tokens[3];
    } else {
        replacement.password = tokens[3];
        replacement.score = scorePassword(tokens[3]);
        replacement.fingerprint = fingerprintOf(tokens[3]);
    }
    history.record(id, old);
    vault.put(replacement);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK UPDATE %d %d", id, replacement.score);
    return string(buffer);
}

string deleteAccount(Vault &vault, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parseIntToken(tokens[1], 1, MAX_ID, id)) {
        return "ERR ARG";
    }
    Entry *old = vault.get(id);
    if (old == NULL) {
        return "ERR NOT_FOUND";
    }
    history.record(id, old);
    vault.remove(id);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK DEL %d", id);
    return string(buffer);
}
