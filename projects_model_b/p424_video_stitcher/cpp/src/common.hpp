#ifndef MODEL_B_COMMON_HPP
#define MODEL_B_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

struct Clip {
    std::string id;
    i64 duration = 0;
    int fps = 0;
    int width = 0;
    int height = 0;
    int bitrate = 0;
    int quality = 0;
};

struct Project {
    std::string id;
    std::vector<std::string> clipIds;
    std::string mode;
    i64 requested = 0;
    i64 total = 0;
    int smooth = 0;
    int clamped = 0;
    std::string alerts = "NONE";
};

struct Args {
    std::unordered_map<std::string, std::string> data;
    bool has(const std::string& key) const;
    std::string get(const std::string& key, const std::string& fallback = "") const;
};

struct Registry {
    std::unordered_map<std::string, Clip> clips;
    std::unordered_map<std::string, Project> projects;
};

struct Journal {
    std::vector<Registry> snapshots;
    std::vector<std::string> labels;
};

struct Stats { int count = 0; i64 mean = 0; i64 median = 0; i64 p90 = 0; int outliers = 0; };

bool lex_is_int(const std::string& text);
bool lex_to_i64(const std::string& text, i64& out);
bool lex_bounded(const std::string& text, i64 low, i64 high, i64& out);
bool lex_is_id(const std::string& text);
std::vector<std::string> lex_csv(const std::string& text);
bool lex_only(const Args& args, const std::vector<std::string>& allowed);
bool lex_parse_args(const std::vector<std::string>& tokens, Args& args);
std::vector<std::string> lex_tokens(const std::string& line);

bool dom_valid_field(const std::string& name, i64 value);
Project dom_assemble(const std::string& pid, const std::vector<std::string>& ids,
                     const std::string& mode, i64 requested,
                     const std::unordered_map<std::string, Clip>& clips);

Clip* reg_find_clip(Registry& registry, const std::string& id);
Project* reg_find_project(Registry& registry, const std::string& id);
void reg_add_clip(Registry& registry, const Clip& clip);
void reg_add_project(Registry& registry, const Project& project);
std::vector<std::string> reg_projects_using(const Registry& registry, const std::string& cid);
void reg_remove_clip(Registry& registry, const std::string& cid);
int reg_rebuild(Registry& registry, const std::vector<std::string>& ids);

std::string ops_register(Registry& registry, Journal& journal, const Args& args);
std::string ops_update(Registry& registry, Journal& journal, const Args& args);
std::string ops_remove(Registry& registry, Journal& journal, const Args& args);
std::string ops_stitch(Registry& registry, Journal& journal, const Args& args);
std::string ops_inspect(Registry& registry, Journal& journal, const Args& args);

void jrn_capture(Journal& journal, const Registry& registry);
bool jrn_rollback(Journal& journal, Registry& registry, int steps,
                  std::string& text, std::string& error);

std::string srch_query(const Registry& registry, const Args& args);

std::string met_render_clip(const Clip& clip);
std::string met_render_project(const Project& project);
std::string met_render_rank(int rank, const std::string& pid, i64 value);
Stats met_summarize(const std::vector<i64>& values);
std::string met_render_stats(const std::string& scope, const std::string& metric,
                             const Stats& stats);
}
#endif
