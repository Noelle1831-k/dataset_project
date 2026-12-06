#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const int MAX_ID_DIGITS = 9;
const int PASSWORD_MIN = 1;
const int PASSWORD_MAX = 64;
const int VAULT_NAME_MAX = 20;
const int SITE_MAX = 40;
const int SEARCH_MAX = 32;
const int MAX_VAULTS = 8;
const int MAX_PER_VAULT = 200;
const int MAX_ENTRIES = 400;
const int HISTORY_LIMIT = 800;

struct Entry {
    int eid;
    string vault;
    string site;
    string password;
    int score;
    string grade;
    Entry();
    Entry(int id, const string &vault_name, const string &site_name,
          const string &secret, int value, const string &letter);
};

struct Vault {
    string name;
    vector<int> entry_ids;
    Vault();
};

struct Store {
    map<string, Vault> vaults;
    map<int, Entry> entries;
    int next_id;
    int gen_seq;
    Store();
    Vault *findVault(const string &name);
    Entry *findEntry(int eid);
    void createVault(const string &name);
    bool hasSite(Vault *vault, const string &site);
    bool roomInVault(Vault *vault);
    int totalEntries();
    Entry insertEntry(Vault *vault, const string &site, const string &secret,
                      int score, const string &grade);
    Entry dropEntry(int eid, bool &found);
    bool restoreEntry(const Entry &snapshot);
    vector<Entry> vaultEntries(const string &name);
    vector<Entry> allEntries();
};

struct Action {
    string kind;
    int eid;
    Entry snapshot;
    bool has_snapshot;
    Action();
    Action(const string &action_kind, int id, const Entry &copy, bool exists);
};

struct History {
    vector<Action> actions;
    History();
    void push(const string &kind, int eid, const Entry &snapshot, bool has_snapshot);
    bool pop(Action &out);
    int depth() const;
};

vector<string> tokenize(const string &line);
bool parseUint(const string &token, int low, int high, int &out);
bool validVaultName(const string &token);
bool validSite(const string &token);
bool validSearch(const string &token);
bool validPassword(const string &token);
int charClass(char ch);
bool modeClasses(const string &mode, vector<int> &out);

int scorePassword(const string &password);
string gradeOf(int score);
vector<string> statsLine(Store &store, const vector<string> &tokens);

vector<string> vaultNew(Store &store, History &history, const vector<string> &tokens);
vector<string> addEntry(Store &store, History &history, const vector<string> &tokens);
vector<string> editEntry(Store &store, History &history, const vector<string> &tokens);
vector<string> deleteEntry(Store &store, History &history, const vector<string> &tokens);
vector<string> genPassword(Store &store, const vector<string> &tokens);

vector<string> searchEntries(Store &store, const vector<string> &tokens);
vector<string> rankEntries(Store &store, const vector<string> &tokens);
vector<string> undoLast(Store &store, History &history);
vector<string> dispatch(Store &store, History &history, const vector<string> &tokens);

#endif
