#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Asset {
    std::string aid;
    std::string name;
    int tier;
};

struct Vuln {
    std::string vid;
    std::string aid;
    int severity;
    int scoreBp;
    int patched;
};

struct Store {
    std::map<std::string, Asset> assets;
    std::map<std::string, Vuln> vulns;
    void reset();
    bool addAsset(const Asset &asset);
    bool addVuln(const Vuln &vuln);
    Asset *asset(const std::string &aid);
    Vuln *vuln(const std::string &vid);
    bool dropAsset(const std::string &aid);
    bool dropVuln(const std::string &vid);
    std::vector<std::string> assetIds();
    std::vector<std::string> vulnIds();
    int assetCount();
    int vulnCount();
};

struct UndoEntry {
    std::string kind;
    std::string ident;
};

struct UndoStack {
    std::vector<UndoEntry> entries;
    void push(const std::string &kind, const std::string &ident);
    int depth();
    std::string undo(Store &store);
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, long long &out);
bool parseBounded(const std::string &tok, int lo, int hi, int &out);
bool isId(const std::string &tok);

std::string cmdAsset(Store &store, UndoStack &hist, const std::vector<std::string> &args);
std::string cmdVuln(Store &store, UndoStack &hist, const std::vector<std::string> &args);
std::string cmdPatch(Store &store, UndoStack &hist, const std::vector<std::string> &args);

std::vector<Vuln *> eligible(Store &store, int minSev);
std::vector<Vuln *> openFindings(Store &store);
std::vector<Vuln *> assetFindings(Store &store, const std::string &aid, bool onlyOpen);
std::vector<std::string> listFindings(Store &store, int minSev);

long long assetScore(Store &store, const Asset &asset);
std::vector<std::pair<std::string, long long> > scoreRows(Store &store);
std::vector<std::string> rankAssets(Store &store, int k);

long long lowerMedian(const std::vector<long long> &values);
int criticalCount(Store &store);
std::string auditSummary(Store &store);

std::vector<std::string> dispatch(Store &store, UndoStack &hist,
                                  const std::vector<std::string> &tokens);

#endif
