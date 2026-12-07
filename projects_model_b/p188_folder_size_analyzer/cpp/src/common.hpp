#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kMaxSize = 1000000000000LL;
constexpr i64 kMaxFiles = 1000000000LL;
constexpr int kMaxIdLen = 40;
constexpr int kCapacity = 256;
constexpr std::size_t kJournalCap = 2048;
constexpr i64 kAlertBytes = 1048576LL;
constexpr int kMaxDepth = 32;
constexpr const char* kRoot = "ROOT";

enum class Status { Ok, Syntax, BadArg, NotFound, Exists, Cycle, Capacity, Unknown };

const char* lex_status_text(Status status);

struct Folder {
    std::string fid;
    std::string parent;
    i64 size = 0;
    i64 files = 0;
};

struct LineScan {
    std::string command;
    std::map<std::string, std::string> args;
    Status status = Status::Ok;
};

struct Registry {
    std::map<std::string, Folder> items;
};

struct JournalRecord {
    int kind = 0;
    Folder folder;
    i64 old_size = 0;
    i64 old_files = 0;
};

struct Journal {
    std::vector<JournalRecord> records;
    std::size_t capacity = kJournalCap;
};

struct OperationEngine {
    Registry* registry = nullptr;
    Journal* journal = nullptr;
};

struct Ranked {
    i64 rank = 0;
    Folder folder;
    i64 share = 0;
};

struct Report {
    i64 count = 0;
    i64 total_bytes = 0;
    i64 total_files = 0;
    i64 mean = 0;
    i64 median = 0;
    std::string max_id = "-";
    i64 max_bytes = 0;
    i64 big = 0;
};

std::vector<std::string> lex_split(const std::string& line);
bool lex_valid_id(const std::string& text);
bool lex_decode_int(const std::string& text, i64 maximum, i64& out);
LineScan lex_scan_line(const std::string& line);
Status lex_require_keys(const std::map<std::string, std::string>& args,
                        const std::vector<std::string>& required,
                        const std::vector<std::string>& optional = {});

Status dom_check_linkage(const Registry& registry, const std::string& fid,
                         const std::string& parent);
i64 dom_depth(const Registry& registry, const std::string& parent);
bool dom_alerting(const Folder& folder);

Folder* reg_lookup(Registry& registry, const std::string& fid);
const Folder* reg_lookup(const Registry& registry, const std::string& fid);
void reg_add(Registry& registry, const Folder& folder);
void reg_remove(Registry& registry, const std::string& fid);
void reg_update(Registry& registry, const std::string& fid, i64 size, i64 files);
std::size_t reg_count(const Registry& registry);
std::vector<Folder> reg_entries(const Registry& registry, const std::string* parent);
void reg_child_stats(const Registry& registry, const std::string& parent,
                     i64& children, i64& bytes);
i64 reg_total_bytes(const Registry& registry);
i64 reg_total_files(const Registry& registry);

void jrn_record_add(Journal& journal, const Folder& folder);
void jrn_record_update(Journal& journal, const Folder& folder, i64 old_size,
                       i64 old_files);
void jrn_record_remove(Journal& journal, const Folder& folder);
std::size_t jrn_length(const Journal& journal);
Status jrn_rollback(Journal& journal, i64 steps, Registry& registry);

std::vector<std::string> ops_register(OperationEngine& engine,
                                      const std::map<std::string, std::string>& args);
std::vector<std::string> ops_update(OperationEngine& engine,
                                    const std::map<std::string, std::string>& args);
std::vector<std::string> ops_remove(OperationEngine& engine,
                                    const std::map<std::string, std::string>& args);
std::vector<std::string> ops_rollback(OperationEngine& engine,
                                      const std::map<std::string, std::string>& args);

bool srch_less(const Folder& left, const Folder& right);
std::vector<Folder> srch_filter(const Registry& registry,
                                const std::map<std::string, std::string>& args,
                                Status& status);
i64 srch_share_bp(i64 size, i64 total);
std::vector<Ranked> srch_leaderboard(const Registry& registry,
                                     const std::map<std::string, std::string>& args,
                                     i64& limit, Status& status);

Report met_report(const Registry& registry);
std::vector<std::string> met_render_filter(const std::vector<Folder>& rows,
                                           const Registry& registry);
std::vector<std::string> met_render_leaderboard(const std::vector<Ranked>& ranked,
                                                i64 limit);
std::vector<std::string> met_render_report(const Registry& registry);
std::vector<std::string> met_render_inspect(const Folder& folder,
                                            const Registry& registry);

}  // namespace engine
