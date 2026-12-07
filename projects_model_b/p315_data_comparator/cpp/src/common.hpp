#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 kMinCell = -1000000000LL;
constexpr i64 kMaxCell = 1000000000LL;
constexpr i64 kMinCols = 1;
constexpr i64 kMaxCols = 8;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Dataset {
    std::string ident;
    int ncols = 0;
    std::map<std::string, std::vector<i64>> rows;
};

struct Registry {
    std::unordered_map<std::string, Dataset> items;
    std::size_t created = 0;
};

struct JournalEntry {
    std::string rowId;
    bool existed = false;
    std::vector<i64> oldValues;
};

struct Journal {
    std::unordered_map<std::string, std::vector<JournalEntry>> stacks;
    std::size_t records = 0;
};

struct Engine {
    Registry registry;
    Journal journal;
};

std::vector<std::string> lex_tokenize(const std::string& line);
std::string lex_upper(std::string text);
bool lex_is_id(const std::string& text);
const char* lex_signed(const std::string& text, i64 low, i64 high, i64& out);
const char* lex_unsigned(const std::string& text, i64 low, i64 high, i64& out);
const char* lex_columns(const std::string& text, int ncols, std::vector<i64>& out);

Dataset dom_make_dataset(const std::string& ident, int ncols);
bool dom_has_row(const Dataset& dataset, const std::string& rowId);
const std::vector<i64>* dom_get_row(const Dataset& dataset, const std::string& rowId);
std::vector<std::string> dom_ordered_ids(const Dataset& dataset);
std::string dom_encode_row(const std::vector<i64>& values);
bool dom_same_values(const std::vector<i64>& left, const std::vector<i64>& right);

bool reg_contains(const Registry& registry, const std::string& ident);
Dataset* reg_get(Registry& registry, const std::string& ident);
Dataset& reg_add(Registry& registry, const std::string& ident, int ncols);
std::size_t reg_total_rows(const Registry& registry);

void jrn_record(Journal& journal, const std::string& datasetId, const std::string& rowId,
                bool existed, const std::vector<i64>& oldValues);
std::size_t jrn_count(const Journal& journal, const std::string& datasetId);
std::size_t jrn_undo(Journal& journal, Dataset& dataset, std::size_t steps);
std::string jrn_describe(const Journal& journal, const std::string& datasetId);
std::string jrn_render_entry(const Journal& journal, const std::string& datasetId, std::size_t index);

std::vector<std::string> ops_register(Engine& engine, const std::vector<std::string>& tokens);
std::vector<std::string> ops_upsert(Engine& engine, const std::vector<std::string>& tokens);
std::vector<std::string> ops_remove(Engine& engine, const std::vector<std::string>& tokens);
std::vector<std::string> ops_rollback(Engine& engine, const std::vector<std::string>& tokens);

std::vector<std::string> srch_filter(Engine& engine, const std::vector<std::string>& tokens);
std::vector<std::string> srch_compare(Engine& engine, const std::vector<std::string>& tokens);

i64 met_floor_div(i64 numerator, i64 denominator);
std::vector<std::string> met_report(const Dataset& dataset);
}
