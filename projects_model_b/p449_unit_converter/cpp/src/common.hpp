#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 SCALE = 1000000;
constexpr i64 MAX_INT = 1000000000;
constexpr i64 MAX_QUANTITY = 5000000;
constexpr int DEFAULT_K = 3;
constexpr std::size_t MAX_JOURNAL = 256;

enum class Status {
    Ok, BadSyntax, BadInt, BadName, Duplicate, NotFound, NoHistory, UnknownCommand
};

std::string status_code(Status status);

struct Record {
    std::string id;
    std::string category;
    std::string from;
    std::string to;
    i64 factor = 0;
    i64 offset = 0;
    i64 uses = 0;
};

Status lex_tokenize(const std::string& line, std::vector<std::string>& tokens);
Status lex_name(const std::string& text, std::string& value);
Status lex_int(const std::string& text, i64 minimum, i64 maximum, i64& value);
Status lex_quantity(const std::string& text, i64& value);
Status lex_pairs(const std::vector<std::string>& tokens,
                 const std::set<std::string>& allowed,
                 std::map<std::string, std::string>& pairs);
Status lex_required(const std::map<std::string, std::string>& pairs,
                    const std::vector<std::string>& required,
                    const std::vector<std::string>& optional);

Status dom_create(const std::string& id, const std::string& category,
                  const std::string& from, const std::string& to,
                  i64 factor, i64 offset, Record& record);
Status dom_update(Record& record, bool has_factor, i64 factor,
                  bool has_offset, i64 offset);
i64 dom_convert(const Record& record, i64 value);

class Repository;
class Journal;

class Repository {
public:
    Status add(const Record& record);
    Record* find(const std::string& id);
    const Record* find(const std::string& id) const;
    bool remove(const std::string& id);
    std::size_t count() const;
    std::vector<Record> list() const;
    i64 total_uses() const;
    std::map<std::string, Record> snapshot() const;
    void restore(const std::map<std::string, Record>& state);

private:
    std::map<std::string, Record> store_;
};

class Journal {
public:
    void capture(const Repository& repository, const std::string& operation);
    Status rollback(Repository& repository, i64 steps, i64& restored_steps,
                    i64& sequence, i64& records);
    std::size_t depth() const;

private:
    struct Entry {
        i64 seq = 0;
        std::string operation;
        std::map<std::string, Record> snapshot;
    };
    std::deque<Entry> entries_;
    i64 seq_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Repository& repository, Journal& journal);
    Status define(const std::vector<std::string>& tokens, std::vector<std::string>& out);
    Status update(const std::vector<std::string>& tokens, std::vector<std::string>& out);
    Status remove(const std::vector<std::string>& tokens, std::vector<std::string>& out);
    Status convert(const std::vector<std::string>& tokens, std::vector<std::string>& out);

private:
    Repository& repository_;
    Journal& journal_;
};

Status registry_add(Repository& repository, const Record& record);
Record* registry_find(Repository& repository, const std::string& id);
bool registry_remove(Repository& repository, const std::string& id);

void journal_capture(Journal& journal, const Repository& repository,
                     const std::string& operation);
Status journal_rollback(Journal& journal, Repository& repository, i64 steps,
                        i64& restored_steps, i64& sequence, i64& records);

Status ops_define(OperationEngine& engine, const std::vector<std::string>& tokens,
                  std::vector<std::string>& out);
Status ops_update(OperationEngine& engine, const std::vector<std::string>& tokens,
                  std::vector<std::string>& out);
Status ops_remove(OperationEngine& engine, const std::vector<std::string>& tokens,
                  std::vector<std::string>& out);
Status ops_convert(OperationEngine& engine, const std::vector<std::string>& tokens,
                   std::vector<std::string>& out);

std::vector<Record> search_filter(const Repository& repository,
                                  const std::string& category,
                                  bool has_source, const std::string& source);
std::vector<Record> search_leaderboard(const Repository& repository,
                                       const std::string& category, int k);
std::size_t search_category_total(const Repository& repository,
                                  const std::string& category);

std::string metrics_stats(const std::vector<Record>& records);
std::string metrics_record(const Record& record);
std::vector<std::string> metrics_ranks(const std::vector<Record>& records);

}  // namespace engine

#endif
