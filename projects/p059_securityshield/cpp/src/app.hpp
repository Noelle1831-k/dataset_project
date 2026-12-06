#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const int MAX_IDENT = 31;
const int MAX_DEVICES = 256;
const int MAX_VULNS = 512;
const int MAX_ATTEMPTS = 1024;
const int MAX_UNDO = 1024;
const int BUDGET_START = 500;

struct Device {
    std::string id;
    std::string name;
    std::string cls;
    int crit;
};

struct Vuln {
    std::string vid;
    std::string dev;
    int sev;
    int cvss;
    bool patched;
};

struct Attempt {
    std::string dev;
    std::string verdict;
};

struct UndoEntry {
    std::string kind;
    std::string id;
    std::string vid;
    int cost;
};

struct State {
    std::vector<Device> devices;
    std::vector<Vuln> vulns;
    std::vector<Attempt> attempts;
    std::vector<UndoEntry> undo;
    int budget;
};

std::vector<std::string> tokenize(const std::string &line);
bool isIdent(const std::string &tok);
bool parseInteger(const std::string &tok, int lo, int hi, int &out);
bool isClass(const std::string &tok);
bool isVerdict(const std::string &tok);
int classBase(const std::string &tok);
bool argCount(const std::vector<std::string> &tokens, size_t expected);

State newState();
Device *findDevice(State &state, const std::string &devId);
Vuln *findVuln(State &state, const std::string &vulnId);
void deviceVulns(State &state, const std::string &devId, std::vector<Vuln *> &out);
int openCount(State &state, const std::string &devId);
int patchedCount(State &state, const std::string &devId);
int verdictCount(State &state, const std::string &devId, const std::string &verdict);
bool addDevice(State &state, const std::string &devId, const std::string &name,
               const std::string &cls, int crit);
bool addVuln(State &state, const std::string &devId, const std::string &vulnId,
             int sev, int cvss);
bool dropVuln(State &state, const std::string &vulnId);
bool dropDevice(State &state, const std::string &devId);
bool addAttempt(State &state, const std::string &devId, const std::string &verdict);
bool dropLastAttempt(State &state, const std::string &devId);

std::vector<std::string> cmdDev(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdVuln(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdPatch(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdAccess(State &state, const std::vector<std::string> &toks);

void recordUndo(State &state, const std::string &kind, const std::string &devId,
                const std::string &vulnId, int cost);
bool hasUndo(State &state);
std::string undo(State &state);

int scoreDevice(State &state, const Device &dev);
std::vector<std::pair<std::string, int> > scoreAll(State &state);
bool pairBefore(const std::pair<std::string, int> &a,
                const std::pair<std::string, int> &b);
std::vector<std::pair<std::string, int> > rankDevices(State &state, int k);

std::vector<std::string> renderList(State &state, const std::string &cls);
std::vector<std::string> renderOpen(State &state, const std::string &devId);

std::vector<std::string> renderStats(State &state);

std::vector<std::string> dispatch(State &state,
                                  const std::vector<std::string> &tokens);
