#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Range, Syntax, Unknown };

struct LexError {
    Status code;
    std::string detail;
};

struct Field {
    std::string key;
    std::string value;
};

struct Lexed {
    std::string cmd;
    std::vector<Field> fields;
};

struct Aggregate {
    std::string cls;
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
};

struct Feed {
    std::string cam;
    std::string zone;
    i64 fps = 0;
    i64 conf = 0;
    i64 windows = 0;
    i64 rejected = 0;
    i64 alerts = 0;
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
    std::map<std::string, Aggregate> aggs;
};

struct RankRow {
    std::string cam;
    i64 value = 0;
};

struct FilterRow {
    const Feed *feed = nullptr;
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
};

struct Window {
    std::string cls;
    i64 conf = 0;
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
};

class Registry {
public:
    Feed *find(const std::string &cam);
    const Feed *find(const std::string &cam) const;
    bool insert(const Feed &feed);
    bool drop(const std::string &cam);
    void reset();
    std::vector<const Feed *> ordered() const;
    std::size_t size() const;
    std::vector<i64> totals() const;

private:
    std::map<std::string, Feed> feeds_;
};

struct Entry {
    enum Op { Register, Update, Remove, Ingest };
    Op op = Op::Register;
    std::string cam;
    std::string zone;
    std::string cls;
    i64 fps = 0;
    i64 conf = 0;
    i64 obs = 0;
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
};

class Journal {
public:
    using Applier = void (*)(Registry &, const Entry &);
    bool record(const Entry &entry);
    i64 available() const;
    bool drop_last(i64 n);
    i64 replay(Registry &registry, Applier applier);

private:
    std::deque<Entry> entries_;
    std::size_t limit_ = 8192;
};

Lexed lex_split(const std::string &line);
i64 lex_int(const std::string &raw, i64 low, i64 high, const std::string &field);
std::string lex_label(const std::string &raw, const std::string &field);
std::string lex_take(const Lexed &lexed, const std::string &key);
const std::string *lex_optional(const Lexed &lexed, const std::string &key);
bool lex_has(const Lexed &lexed, const std::string &key);
void lex_check_keys(const Lexed &lexed, const std::vector<std::string> &allowed);
std::string lex_render(const LexError &error);

Feed dom_build_feed(const std::string &cam_raw, const std::string &zone_raw,
                    const std::string &fps_raw, const std::string &conf_raw);
Window dom_window(const std::string &cls_raw, const std::string &conf_raw,
                  const std::string &count_raw, const std::string &dwell_raw,
                  const std::string &motion_raw);
Aggregate *dom_aggregate(Feed &feed, const std::string &cls);
std::vector<i64> dom_totals(const Feed &feed, const std::string *cls);
bool dom_accepts(const Feed &feed, i64 obs);

void ops_apply(Registry &registry, const Entry &entry);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> register_feed(const Lexed &lexed);
    std::vector<std::string> update_feed(const Lexed &lexed);
    std::vector<std::string> ingest(const Lexed &lexed);
    std::vector<std::string> remove_feed(const Lexed &lexed);
    std::vector<std::string> rollback(const Lexed &lexed);

private:
    Registry &registry_;
    Journal &journal_;
};

i64 srch_value(const Feed &feed, const std::string &metric, const std::string *cls);
std::vector<FilterRow> srch_filter(const Registry &registry, const std::string *zone,
                                   const std::string *cls, const i64 *min_dwell,
                                   const i64 *max_conf);
std::vector<RankRow> srch_leaderboard(const Registry &registry, const std::string &metric,
                                      i64 k, const std::string *zone, const std::string *cls);
std::vector<RankRow> srch_outliers(const Registry &registry, const std::string &metric,
                                   const std::string *cls, i64 mean);

struct MetStats {
    i64 samples = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 min = 0;
    i64 max = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

MetStats met_rollup(const std::vector<i64> &values);
MetStats met_report(const Registry &registry, const std::string &metric,
                    const std::string *cls, std::vector<RankRow> &outliers);
std::string met_filter_header(i64 matched);
std::string met_feed_row(const Feed &feed, i64 count, i64 dwell, i64 motion);
std::string met_leaderboard_header(const std::string &metric, i64 ranked);
std::string met_rank(i64 position, const RankRow &row);
std::string met_report_line(const std::string &metric, const MetStats &stats);
std::string met_outlier(const RankRow &row);

}  // namespace engine

#endif
