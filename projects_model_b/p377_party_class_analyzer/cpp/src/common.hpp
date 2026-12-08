#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    BadValue,
    Duplicate,
    NotFound,
    TooMany,
    PartySize,
    JournalEmpty,
    UnknownCommand,
};

const char *status_code(Status status);

struct Member {
    std::string ident;
    std::string klass;
    std::string role;
    int atk = 0;
    int def = 0;
    int sup = 0;
    int total() const;
};

struct Registry {
    std::map<std::string, Member> items;
    i64 registered = 0;
    i64 removed = 0;

    std::size_t size() const;
    const Member *find(const std::string &ident) const;
    Status add(const Member &member);
    void replace(const Member &member);
    bool remove(const std::string &ident, Member &out);
    void restore(const Member &member);
    void discard(const std::string &ident);
    std::vector<std::string> ids() const;
    std::vector<Member> members() const;
    void column_sums(i64 &atk, i64 &def, i64 &sup) const;
};

struct JournalEntry {
    std::string kind;
    Member before;
    Member after;
    bool has_before = false;
    bool has_after = false;
};

struct Journal {
    std::deque<JournalEntry> records;
    i64 seq = 0;

    void record(const std::string &kind, const Member *before, const Member *after);
    std::size_t depth() const;
    bool empty() const;
    std::string peek() const;
    std::size_t undo(Registry &registry, std::size_t steps, std::string &last);
};

struct Service {
    Registry registry;
    Journal journal;

    Status handle(const std::string &command, const std::vector<std::string> &args,
                  std::vector<std::string> &out, bool &stop);
};

bool dom_normalize_class(const std::string &text, std::string &out);
std::string dom_role_of(const std::string &klass);
bool dom_valid_field(const std::string &field);
bool dom_valid_role(const std::string &role);
Status dom_build_member(const std::string &ident, const std::string &klass, int atk,
                        int guard, int sup, Member &out);
Member dom_with_class(const Member &member, const std::string &klass);
Member dom_with_number(const Member &member, const std::string &field, int value);
int dom_number_field(const Member &member, const std::string &field);
std::string dom_member_line(const Member &member);

std::vector<std::string> lex_tokenize(const std::string &raw);
bool lex_valid_id(const std::string &text);
Status lex_decode_int(const std::string &text, int low, int high, int &value);
Status lex_parse_pairs(const std::vector<std::string> &tokens,
                       const std::unordered_set<std::string> &allowed,
                       std::map<std::string, std::string> &pairs);

std::vector<Member> srch_filter(const std::vector<Member> &members, const std::string *klass,
                                const std::string *role, const int *min_atk,
                                const int *max_atk);
i64 srch_party_score(const std::vector<Member> &members);
Status srch_best_party(const std::vector<Member> &members, int size,
                       std::vector<std::string> &ids, i64 &score);

i64 met_isqrt(i64 value);
i64 met_median_low(const std::vector<i64> &values);
i64 met_spread(const std::vector<i64> &values);
i64 met_balance_bp(i64 lowest, i64 highest);
std::string met_report_line(const Registry &registry);

}  // namespace engine
