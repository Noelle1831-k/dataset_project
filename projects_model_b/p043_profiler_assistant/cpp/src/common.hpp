#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using i64 = long long;

namespace engine {

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Verb { Register, Update, Remove, Rollback, Filter, Leaderboard, Report, Exit, Quit };
enum class ParseKind { Blank, Valid, Invalid };

struct Request {
    Verb verb = Verb::Exit;
    bool has_id = false;
    std::string id;
    std::string field;
    std::string metric;
    std::string sort = "id";
    i64 cpu = 0;
    i64 mem = 0;
    i64 io = 0;
    i64 calls = 0;
    i64 value = 0;
    i64 minv = 0;
    i64 maxv = 0;
    i64 top = 0;
    i64 steps = 1;
};

struct Profile {
    std::string id;
    i64 cpu = 0;
    i64 mem = 0;
    i64 io = 0;
    i64 calls = 0;
};

struct Registry {
    std::unordered_map<std::string, Profile> items;
};

struct JournalEntry {
    std::string operation;
    std::string id;
    bool has_before = false;
    Profile before;
};

struct Journal {
    std::vector<JournalEntry> entries;
};

ParseKind parse_request(const std::string &line, Request &request, std::string &error);
i64 profile_total(const Profile &profile);
i64 profile_hotspot(const Profile &profile);
i64 profile_metric(const Profile &profile, const std::string &name);
Profile make_profile(const Request &request);
Profile profile_with_metric(const Profile &profile, const std::string &name, i64 value);
std::string alert_line(const Profile &profile);

bool registry_register(Registry &registry, const Profile &profile);
void registry_force_insert(Registry &registry, const Profile &profile);
void registry_force_remove(Registry &registry, const std::string &id);
Profile *registry_get(Registry &registry, const std::string &id);
bool registry_remove(Registry &registry, const std::string &id, Profile &removed);
void registry_replace(Registry &registry, const Profile &profile);
std::size_t registry_count(const Registry &registry);
std::vector<Profile> registry_sorted(const Registry &registry);

void journal_record_register(Journal &journal, const std::string &id);
void journal_record_update(Journal &journal, const Profile &before);
void journal_record_remove(Journal &journal, const Profile &before);
int journal_undo(Journal &journal, Registry &registry, int steps);
std::size_t journal_remaining(const Journal &journal);

std::vector<std::string> ops_register(const Request &request, Registry &registry, Journal &journal);
std::vector<std::string> ops_update(const Request &request, Registry &registry, Journal &journal);
std::vector<std::string> ops_remove(const Request &request, Registry &registry, Journal &journal);
std::vector<std::string> ops_rollback(const Request &request, Registry &registry, Journal &journal);

std::vector<std::string> search_filter(const Registry &registry, const Request &request);
std::vector<std::string> search_leaderboard(const Registry &registry, const Request &request);

std::vector<std::string> metrics_profile_report(const Profile &profile, const Registry &registry);
std::vector<std::string> metrics_aggregate_report(const Registry &registry);

}  // namespace engine
