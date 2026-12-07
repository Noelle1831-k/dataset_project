#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, BadField, BadCategory, DupId, Range, BadFilter, Unknown };
struct Site {
    std::string sid;
    std::string country;
    std::string city;
    std::string category;
    i64 rating = 0;
    i64 cost = 0;
};
struct Registry { std::unordered_map<std::string, Site> sites; };
using Snapshot = std::unordered_map<std::string, Site>;
struct Journal { std::vector<Snapshot> history; };
struct Response { Status status = Status::Ok; std::vector<std::string> lines; };
struct FilterOptions {
    bool hasCountry = false;
    bool hasCategory = false;
    std::string country;
    std::string category;
    i64 minRating = 0;
    i64 maxCost = 1000000;
    std::string sort = "rating";
    std::string order = "desc";
    i64 limit = 100;
};
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, i64 low, i64 high, i64 &out);
bool validToken(const std::string &text, std::size_t limit = 24);
const std::vector<std::string> &categories();
bool isCategory(const std::string &value);
bool buildSite(const std::string &sid, const std::string &country, const std::string &city,
               const std::string &category, i64 rating, i64 cost, Site &out);
i64 scoreFor(const Site &site);
std::string siteLine(const Site &site);
std::string canonicalSite(const Site &site);
std::string statusCode(Status status);
bool regAdd(Registry &registry, const Site &site);
Site *regFind(Registry &registry, const std::string &sid);
const Site *regFind(const Registry &registry, const std::string &sid);
bool regRemove(Registry &registry, const std::string &sid);
std::vector<Site> regItems(const Registry &registry);
std::size_t regSize(const Registry &registry);
Snapshot regSnapshot(const Registry &registry);
void regRestore(Registry &registry, const Snapshot &snapshot);
void jrnSeed(Registry &registry, Journal &journal);
void jrnRecord(Registry &registry, Journal &journal);
std::size_t jrnDepth(const Journal &journal);
bool jrnRollback(Registry &registry, Journal &journal, i64 steps, std::size_t &newSize);
Response opsRegister(const std::vector<std::string> &args, Registry &registry, Journal &journal);
Response opsUpdate(const std::vector<std::string> &args, Registry &registry, Journal &journal);
Response opsRemove(const std::vector<std::string> &args, Registry &registry, Journal &journal);
Response opsRollback(const std::vector<std::string> &args, Registry &registry, Journal &journal);
bool srchParse(const std::vector<std::string> &args, FilterOptions &options);
std::vector<std::string> srchFilter(const std::vector<Site> &sites, const FilterOptions &options);
std::vector<std::string> srchLeaderboard(const std::vector<Site> &sites, i64 count);
std::vector<std::string> metReport(const std::vector<Site> &sites);
int runCli();
}
