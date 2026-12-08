#ifndef COVERAGE_COMMON_HPP
#define COVERAGE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Exists, Range, Syntax };

constexpr i64 BPS_SCALE = 10000;
constexpr i64 CRITICAL_BELOW = 5000;
constexpr i64 LOW_BELOW = 7000;
constexpr i64 MODERATE_BELOW = 8500;
constexpr i64 MAX_TOTAL = 1000000;
constexpr std::size_t MAX_ID_LEN = 32;
constexpr std::size_t MAX_PATH_LEN = 80;

inline const std::string HEAT_CRITICAL = "CRITICAL";
inline const std::string HEAT_LOW = "LOW";
inline const std::string HEAT_MODERATE = "MODERATE";
inline const std::string HEAT_HIGH = "HIGH";

struct FileRecord {
    std::string file_id;
    std::string path;
    i64 total = 0;
    i64 covered = 0;
    i64 bps = 0;
    std::string heat;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_identifier(const std::string &text);
bool valid_path(const std::string &text);
std::optional<i64> parse_uint(const std::string &text, i64 low, i64 high);
std::string command_of(const std::vector<std::string> &tokens);

i64 coverage_bps(i64 covered, i64 total);
std::string heat_for(i64 bps);
std::optional<FileRecord> build_record(const std::string &file_id,
                                      const std::string &path,
                                      i64 total, i64 covered);
std::optional<FileRecord> replace_measurements(const FileRecord &record,
                                               i64 total, i64 covered);
bool is_valid_record(const FileRecord &record);

class Registry {
public:
    bool add(const FileRecord &record);
    bool update(const FileRecord &record);
    bool remove(const std::string &file_id);
    std::optional<FileRecord> find(const std::string &file_id) const;
    std::size_t count() const;
    std::vector<FileRecord> all() const;
    std::pair<i64, i64> line_totals() const;

private:
    std::unordered_map<std::string, FileRecord> records_;
};

class JournalLog {
public:
    bool record(const std::string &action, const std::string &file_id,
                std::optional<FileRecord> before);
    std::size_t depth() const;
    std::size_t undo(Registry &registry, std::size_t count);
    std::optional<std::string> last_action() const;
    void clear();

private:
    struct Entry {
        std::string action;
        std::string file_id;
        std::optional<FileRecord> before;
    };
    std::deque<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &repository, JournalLog &journal);
    std::vector<std::string> register_file(const std::vector<std::string> &args);
    std::vector<std::string> update_file(const std::vector<std::string> &args);
    std::vector<std::string> remove_file(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);

private:
    Status decode_measurements(const std::string &total_text,
                               const std::string &covered_text,
                               i64 &total, i64 &covered) const;
    std::vector<std::string> success_lines(const std::string &command,
                                           const FileRecord &record) const;
    Registry &repository_;
    JournalLog &journal_;
};

std::vector<FileRecord> filter_records(const std::vector<FileRecord> &records,
                                       i64 minimum, i64 maximum);
std::vector<FileRecord> risk_order(const std::vector<FileRecord> &records);
std::vector<FileRecord> top_k(const std::vector<FileRecord> &records, std::size_t k);
std::vector<std::string> format_filter(const std::vector<FileRecord> &records);
std::vector<std::string> format_leaderboard(const std::vector<FileRecord> &records);

struct Summary {
    i64 files = 0;
    i64 lines = 0;
    i64 covered = 0;
    i64 coverage_bps = 0;
    i64 mean_bps = 0;
    i64 median_bps = 0;
    i64 p90_bps = 0;
    i64 critical = 0;
    i64 low = 0;
    i64 moderate = 0;
    i64 high = 0;
};

class MetricsCalculator {
public:
    Summary summarize(const std::vector<FileRecord> &records) const;
    i64 median(const std::vector<i64> &ordered) const;
    i64 p90(const std::vector<i64> &ordered) const;

private:
    void count_buckets(const std::vector<FileRecord> &records, Summary &summary) const;
};

std::string report_line(const Summary &summary);
int run_cli(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
