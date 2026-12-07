#pragma once
#include <algorithm>
#include <string>
#include <vector>

const int MAX_PROFILES = 200;
const int MAX_HISTORY = 64;
const int MAX_INTERESTS = 6;

struct Profile {
    std::string id;
    std::string name;
    int age;
    std::string city;
    std::vector<std::string> interests;
};

struct Store {
    std::vector<Profile> profiles;
};

struct HistoryEntry {
    std::string action;
    Store snapshot;
};

struct History {
    int limit;
    std::vector<HistoryEntry> entries;
};

struct MatchResult {
    std::string id;
    int score;
    int shared;
    int same_city;
    int age_gap;
};

struct SearchResult {
    std::string id;
    int age;
    std::string city;
    int shared;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int &out);
bool parseId(const std::string &token);
bool parseWord(const std::string &token);
bool parseInterests(const std::string &text, std::vector<std::string> &out);
bool containsInterest(const Profile &profile, const std::string &tag);
std::string normalizeCity(const std::string &token);

int storeCount(const Store &store);
bool storeExists(const Store &store, const std::string &id);
Profile *findProfile(Store &store, const std::string &id);
const Profile *findProfile(const Store &store, const std::string &id);
void storePut(Store &store, const Profile &profile);
bool storeRemove(Store &store, const std::string &id);
std::vector<Profile> allProfiles(const Store &store);
void storeSnapshot(const Store &store, Store &out);
void storeRestore(Store &store, const Store &snapshot);
int compareIds(const std::string &left, const std::string &right);

void historyInit(History &history);
void historyRecord(History &history, const std::string &action, const Store &store);
bool historyUndo(History &history, Store &store, std::string &action);
int historyDepth(const History &history);

std::string addProfile(Store &store, History &history,
                       const std::vector<std::string> &args);
std::string updateProfile(Store &store, History &history,
                          const std::vector<std::string> &args);
std::string deleteProfile(Store &store, History &history,
                          const std::vector<std::string> &args);

int commonInterestCount(const Profile &profile,
                        const std::vector<std::string> &tags);
int sameCityCount(const Profile &left, const Profile &right);
int ageGap(const Profile &left, const Profile &right);
std::vector<SearchResult> searchCandidates(const Store &store,
                                           const std::vector<std::string> &tags,
                                           int min_age, int max_age);

int compatibilityScore(const Profile &target, const Profile &candidate,
                       int shared);
std::vector<MatchResult> rankMatches(const Store &store, const Profile &target,
                                     int limit);
void rankSearch(std::vector<SearchResult> &rows);

std::string computeStats(const Store &store);
