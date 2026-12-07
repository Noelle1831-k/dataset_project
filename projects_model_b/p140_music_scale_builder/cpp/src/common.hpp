#pragma once
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, BadValue, BadCommand };
using PitchSnapshot = std::vector<std::pair<int, std::string>>;
using Fields = std::map<std::string, std::string>;

struct Scale {
    std::string sid;
    std::string name;
    int root;
    int octaves;
    int version;
    std::map<int, std::string> pitches;
    Scale() : root(0), octaves(1), version(1) {}
    Scale(std::string id, std::string label, int rootPitch, int octaveCount)
        : sid(std::move(id)), name(std::move(label)), root(rootPitch),
          octaves(octaveCount), version(1) {}
};

struct Registry {
    std::map<std::string, Scale> scales;
    int insertions = 0;
    bool add(const Scale& scale);
    Scale* get(const std::string& sid);
    const Scale* get(const std::string& sid) const;
    bool has(const std::string& sid) const;
    std::vector<const Scale*> values() const;
    std::size_t count() const;
    int pitch_total() const;
    std::string busiest_id() const;
};

struct Journal {
    std::map<std::string, std::vector<PitchSnapshot>> histories;
    int records = 0;
    int replays = 0;
    void record(const std::string& sid, const PitchSnapshot& snapshot);
    std::size_t depth(const std::string& sid) const;
    bool rollback(Scale& scale, int& count);
    void discard(const std::string& sid);
    std::size_t total_frames() const;
};

struct OperationEngine {
    Registry* registry;
    Journal* journal;
    OperationEngine(Registry& registryRef, Journal& journalRef);
    std::string define(const std::vector<std::string>& tokens);
    std::string add(const std::vector<std::string>& tokens);
    std::string remove(const std::vector<std::string>& tokens);
    std::string rollback(const std::vector<std::string>& tokens);
};

struct Summary {
    int count = 0;
    int distinct = 0;
    int minPitch = 0;
    int maxPitch = 0;
    int span = 0;
    int mean = 0;
    int medianX2 = 0;
    int p25 = 0;
    int p75 = 0;
    int outliers = 0;
};

std::vector<std::string> lex_tokenize(const std::string& line);
bool lex_split_fields(const std::vector<std::string>& tokens, Fields& fields);
bool lex_parse_int(const std::string& text, i64& value);
bool lex_bounded(const std::string& text, i64 low, i64 high, i64& value);
bool lex_require_keys(const Fields& fields, const std::vector<std::string>& required,
                      const std::vector<std::string>& optional);
bool lex_valid_token(const std::string& text, std::size_t limit, const std::string& extra);

std::string dom_note_label(int pitch);
Status dom_make_scale(const std::string& sid, const std::string& name, int root,
                      int octaves, Scale& out);
int dom_scale_span(const Scale& scale);
bool dom_can_add(const Scale& scale, int pitch);
PitchSnapshot dom_snapshot(const Scale& scale);
void dom_restore(Scale& scale, const PitchSnapshot& snapshot);

std::vector<int> srch_filter(const Scale& scale, int low, int high);
std::string srch_format(const std::vector<int>& pitches);
std::vector<const Scale*> srch_rank(const std::vector<const Scale*>& scales, int limit);
std::vector<std::string> srch_leaderboard(const std::vector<const Scale*>& scales, int limit);

int met_percentile(const std::vector<int>& values, int percent);
Summary met_summarize(const Scale& scale);
std::string met_report_line(const Scale& scale);
std::string met_inspect_line(const Scale& scale);
}  // namespace engine
