#ifndef ART_ORGANIZER_COMMON_HPP
#define ART_ORGANIZER_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Field {
    std::string key;
    std::string value;
};
using Fields = std::vector<Field>;

struct Element {
    std::string id;
    std::string name;
    std::string kind;
    std::string tag;
    int weight = 0;
};

struct Registry {
    std::unordered_map<std::string, Element> items;
    i64 total_weight = 0;
    bool add(const Element& element);
    Element* find(const std::string& id);
    bool replace(const Element& element);
    bool erase(const std::string& id);
    std::vector<Element> all() const;
    std::map<std::string, Element> snapshot() const;
    void restore(const std::map<std::string, Element>& state);
    std::size_t count() const;
    i64 total() const;
};

struct Journal {
    std::vector<std::map<std::string, Element>> snapshots;
    void record(const Registry& registry);
    bool rollback(int count, std::map<std::string, Element>& state);
    std::size_t depth() const;
};

struct Filter {
    bool has_kind = false;
    bool has_tag = false;
    bool has_min = false;
    bool has_max = false;
    std::string kind;
    std::string tag;
    int min_weight = 0;
    int max_weight = 0;
};

struct Stats {
    i64 count = 0;
    i64 total_weight = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 p95 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
    i64 spread = 0;
    i64 outliers = 0;
};

bool is_kind(const std::string& value);
Status build_element(const Fields& fields, Element& element, std::string& error);
Status validate_patch(Fields& patch, std::string& error);

bool tokenize(const std::string& line, std::vector<std::string>& tokens);
Status parse_fields(const std::vector<std::string>& tokens, std::size_t start,
                    const std::vector<std::string>& allowed, Fields& fields,
                    std::string& error);
Status parse_integer(const std::string& text, i64 low, i64 high, i64& value,
                     std::string& error);
bool valid_id(const std::string& text);
bool valid_text(const std::string& text, std::size_t limit = 20);
bool field_value(const Fields& fields, const std::string& key, std::string& value);
bool has_field(const Fields& fields, const std::string& key);

Status parse_filter(const std::vector<std::string>& tokens, Filter& filter,
                    std::string& error);
std::vector<Element> filter_items(const std::vector<Element>& items,
                                  const Filter& filter);
std::vector<Element> ranked_items(const std::vector<Element>& items, int limit);

Stats compute_stats(const std::vector<Element>& items);
std::vector<std::string> render_stats(const Stats& stats);
std::vector<std::string> render_elements(const std::vector<Element>& items);
std::vector<std::string> render_ranked(const std::vector<Element>& items);

class OperationEngine {
public:
    std::vector<std::string> register_assets(const std::vector<std::string>& tokens);
    std::vector<std::string> update_asset(const std::vector<std::string>& tokens);
    std::vector<std::string> remove_asset(const std::vector<std::string>& tokens);
    std::vector<std::string> rollback(const std::vector<std::string>& tokens);
    Registry registry;
    Journal journal;
};
}  // namespace engine

#endif
