#ifndef QUICKLEARN_COMMON_HPP
#define QUICKLEARN_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, Syntax, BadArg, Conflict, NotFound, Empty };

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(Status status)
        : std::runtime_error("protocol error"), status_(status) {}
    Status status() const { return status_; }
private:
    Status status_;
};

struct Command {
    std::string name;
    Fields fields;
};

struct Entry {
    std::string id;
    std::string title;
    std::string category;
    int level = 0;
    int minutes = 0;
    int rating = 0;
    std::string format;
};

struct Outcome {
    std::vector<std::string> lines;
    bool stop = false;
};

std::string status_code(Status status);
Command tokenize_line(const std::string &line);
bool has_field(const Fields &fields, const std::string &key);
std::optional<int> parse_integer(const Fields &fields, const std::string &key,
                                 int low, int high, bool required = false);
std::optional<std::string> parse_name(const Fields &fields, const std::string &key,
                                      std::size_t limit, bool required = false);

std::optional<std::string> parse_format(const Fields &fields, bool required = false);
Entry make_entry(const Fields &fields);
Entry merge_entry(const Entry &entry, const Fields &fields);
i64 quick_score(const Entry &entry);
int compare_entries(const Entry &left, const Entry &right);
std::string render_item(const Entry &entry);

class Registry {
public:
    bool add(const Entry &entry);
    void replace(const Entry &entry);
    const Entry *get(const std::string &id) const;
    std::optional<Entry> remove(const std::string &id);
    std::vector<Entry> all() const;
    std::size_t size() const;
    std::size_t category_count() const;
private:
    std::unordered_map<std::string, Entry> items_;
};

class Journal {
public:
    void record(const std::string &kind, std::optional<Entry> before,
                std::optional<Entry> after);
    bool empty() const;
    std::size_t depth() const;
    std::vector<std::string> undo(Registry &registry, int steps);
private:
    struct Record {
        std::string kind;
        std::optional<Entry> before;
        std::optional<Entry> after;
    };
    std::vector<Record> records_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Outcome register_entry(const Fields &fields);
    Outcome update_entry(const Fields &fields);
    Outcome remove_entry(const Fields &fields);
    Outcome rollback(const Fields &fields);
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Entry> collect_matches(const Registry &registry, const Fields &fields);
Outcome execute_filter(const Registry &registry, const Fields &fields);
Outcome execute_leaderboard(const Registry &registry, const Fields &fields);

i64 mean_value(const std::vector<i64> &values);
i64 median_value(const std::vector<i64> &sorted_values);
i64 percentile90(const std::vector<i64> &sorted_values);
Outcome build_report(const Registry &registry);

Outcome dispatch_command(const Command &command, OperationEngine &operations,
                         const Registry &registry);
int run_stream(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
