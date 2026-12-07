#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
namespace engine {
using i64 = long long;
const int MIN_AGE = 18;
const int MAX_AGE = 99;
const int MAX_INTERESTS = 8;
struct LexError : std::runtime_error { using std::runtime_error::runtime_error; };
enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Unknown };
struct Profile {
    std::string pid;
    int age = 0;
    std::string city;
    std::vector<std::string> interests;
    std::string status = "ACTIVE";
};
struct MatchRow { int score = 0; int shared = 0; std::string pid; };
struct Stats {
    int profiles = 0; int active = 0; int mean_age = 0; int median_age = 0;
    int cities = 0; std::vector<std::pair<std::string, int>> top_interests;
};
std::vector<std::string> tokenize(const std::string& line);
std::string decode_word(const std::string& text, int low = 2, int high = 12);
std::string decode_id(const std::string& text);
int decode_int(const std::string& text, int low, int high);
std::vector<std::string> decode_interests(const std::string& text);
void require_arity(const std::vector<std::string>& args, std::size_t count);
Profile build_profile(const std::string& pid, int age, const std::string& city,
                      const std::vector<std::string>& interests);
int shared_count(const Profile& left, const Profile& right);
std::pair<int, int> compatibility(const Profile& left, const Profile& right);
class Registry {
public:
    bool add(const Profile& profile);
    Profile* find(const std::string& pid);
    const Profile* find(const std::string& pid) const;
    bool copy_profile(const std::string& pid, Profile& out) const;
    void replace(const Profile& profile);
    bool remove(const std::string& pid);
    std::vector<Profile> all_active() const;
    int count() const;
    int active_count() const;
    int distinct_cities() const;
private:
    std::map<std::string, Profile> profiles_;
};
struct JournalEntry { std::string kind; std::string pid; bool has_before = false; Profile before; };
class Journal {
public:
    void record(const std::string& kind, const std::string& pid, const Profile* before);
    int depth() const;
    bool pop(JournalEntry& out);
    void clear();
private:
    std::deque<JournalEntry> entries_;
};
class Engine {
public:
    Engine(Registry& registry, Journal& journal) : registry_(registry), journal_(journal) {}
    Status register_profile(const std::string& pid, int age, const std::string& city,
                            const std::vector<std::string>& interests);
    Status update_profile(const std::string& pid, int age, const std::string& city,
                          const std::vector<std::string>& interests);
    Status remove_profile(const std::string& pid);
    Status rollback(int steps, int& applied, int& remaining);
private:
    Registry& registry_;
    Journal& journal_;
};
std::vector<MatchRow> rank_matches(const Registry& registry, const std::string& pid, int limit);
std::vector<Profile> filter_profiles(const Registry& registry, int low, int high,
                                     const std::string& city, const std::string& interest);
std::vector<std::pair<std::string, int>> top_interest_counts(const Registry& registry, int limit);
Stats compute_stats(const Registry& registry);
std::vector<std::string> render_matches(const std::vector<MatchRow>& rows);
std::vector<std::string> render_filter(const std::vector<Profile>& profiles);
std::vector<std::string> render_report(const Stats& stats);
}
