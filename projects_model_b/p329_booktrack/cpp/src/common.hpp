#ifndef BOOKTRACK_COMMON_HPP
#define BOOKTRACK_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <algorithm>
#include <climits>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Syntax,
    Range,
    State,
    Exists
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
};

struct Profile {
    std::string user;
    std::string name;
    i64 goal = 0;
};

struct Entry {
    std::string user;
    std::string book;
    std::string title;
    i64 total = 0;
    i64 pages = 0;
    int status = 0;
};

struct Change {
    std::string kind;
    std::string user;
    bool hasProfile = false;
    Profile profile;
    bool hasEntry = false;
    Entry entry;
};

struct UserStats {
    i64 books = 0;
    i64 read = 0;
    i64 reading = 0;
    i64 want = 0;
    i64 pages = 0;
    i64 total = 0;
    i64 pct = 0;
    i64 goalPct = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 score = 0;
};

struct Counts {
    i64 profiles = 0;
    i64 books = 0;
    i64 read = 0;
    i64 reading = 0;
    i64 want = 0;
};

class Registry {
public:
    Profile *findProfile(const std::string &user);
    const Profile *findProfile(const std::string &user) const;
    Entry *findEntry(const std::string &user, const std::string &book);
    const Entry *findEntry(const std::string &user, const std::string &book) const;
    void putProfile(const Profile &profile);
    void removeProfile(const std::string &user);
    void putEntry(const Entry &entry);
    void removeEntry(const std::string &user, const std::string &book);
    std::vector<Entry> entriesFor(const std::string &user) const;
    std::vector<Profile> allProfiles() const;
    Counts counts() const;

private:
    static std::string entryKey(const std::string &user, const std::string &book);
    std::unordered_map<std::string, Profile> profiles_;
    std::unordered_map<std::string, Entry> entries_;
};

class Journal {
public:
    void recordProfile(const std::string &user, const Profile *old);
    void recordEntry(const std::string &kind, const Entry *old, const Entry *current);
    bool undo(Registry &registry);
    std::size_t size() const;
private:
    std::vector<Change> records_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Status execute(const ParsedLine &line, std::string &output);
private:
    Status profile(const ParsedLine &line, std::string &output);
    Status add(const ParsedLine &line, std::string &output);
    Status read(const ParsedLine &line, std::string &output);
    Status status(const ParsedLine &line, std::string &output);
    Status remove(const ParsedLine &line, std::string &output);
    Status report(const ParsedLine &line, std::string &output);
    Status reportFilter(const ParsedLine &line, std::string &output);
    Status rollback(const ParsedLine &line, std::string &output);
    Registry &registry_;
    Journal &journal_;
};

Status lex_parse(const std::string &raw, ParsedLine &line);
const std::string *lex_get(const ParsedLine &line, const std::string &key);
Status lex_int(const std::string &text, i64 low, i64 high, i64 &value);
Status lex_choice(const std::string &text, std::initializer_list<const char *> choices,
                  std::string &selected, Status failure = Status::BadArg);

Status dom_profile(const std::string &user, const std::string &name, i64 goal,
                   Profile &profile);
Status dom_entry(const std::string &user, const std::string &book,
                 const std::string &title, i64 total, i64 pages, int status,
                 Entry &entry);
Status dom_parse_status(const std::string &text, int &status);
std::string dom_status_name(int status);
i64 dom_entry_pct(const Entry &entry);

std::vector<Entry> srch_filter(const Registry &registry, const std::string &user,
                               std::optional<int> state, i64 minimum,
                               const std::string &sortKey, bool descending);
std::vector<std::pair<Profile, UserStats>> srch_leaderboard(const Registry &registry,
                                                            i64 top);

UserStats met_user_stats(const Registry &registry, const std::string &user);
std::string met_render_user(const std::string &user, const UserStats &stats);
std::string met_render_row(const Entry &entry);
std::string met_render_rank(i64 rank, const Profile &profile, const UserStats &stats);

}  // namespace engine

#endif
