#ifndef NOTEBOOKMIND_COMMON_HPP
#define NOTEBOOKMIND_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr int ID_MAX = 16;
inline constexpr int LABEL_MAX = 24;
inline constexpr i64 WEIGHT_MIN = 0;
inline constexpr i64 WEIGHT_MAX = 1000;
inline constexpr i64 ORDER_MIN = 0;
inline constexpr i64 ORDER_MAX = 999;
inline constexpr i64 LIMIT_MIN = 1;
inline constexpr i64 LIMIT_MAX = 64;
inline constexpr i64 BOARD_K_MAX = 32;
inline constexpr int SNAPSHOT_DEPTH = 96;
inline constexpr int NB_CAP = 32;
inline constexpr int PAGE_CAP = 128;
inline constexpr int IDEA_CAP = 512;
inline constexpr int PAGE_IDEA_CAP = 64;
inline constexpr i64 ALERT_THRESHOLD = 2000;
inline constexpr i64 OUTLIER_BAND = 150;

inline const std::vector<std::string> TOOLS = {"mind", "flow", "diagram"};
inline const std::vector<std::string> COLORS = {
    "red", "orange", "amber", "green", "teal",
    "blue", "indigo", "violet", "gray"
};

struct Notebook {
    std::string nb_id;
    std::string title;
    std::string color;
};

struct Page {
    std::string page_id;
    std::string nb_id;
    i64 order = 0;
    std::string title;
};

struct Idea {
    std::string idea_id;
    std::string page_id;
    std::string tool;
    i64 weight = 0;
    std::string label;
    std::string color;
    i64 seq = 0;
};

struct Field {
    std::string key;
    std::string value;
};

struct Line {
    std::string verb;
    std::vector<Field> fields;
    bool syntactic = false;
};

struct IdeaUpdate {
    bool has_tool = false;
    bool has_weight = false;
    bool has_label = false;
    bool has_color = false;
    std::string tool;
    i64 weight = 0;
    std::string label;
    std::string color;
};

struct Registry {
    std::unordered_map<std::string, Notebook> notebooks;
    std::unordered_map<std::string, Page> pages;
    std::unordered_map<std::string, Idea> ideas;
    i64 seq = 0;

    int capacity_left(const std::string& kind) const;
    const Notebook* notebook(const std::string& id) const;
    const Page* page(const std::string& id) const;
    const Idea* idea(const std::string& id) const;
    void add_notebook(const Notebook& nb);
    void add_page(const Page& page);
    void add_idea(Idea idea);
    std::vector<Page> pages_of(const std::string& nb_id) const;
    std::vector<Idea> page_ideas(const std::string& page_id) const;
    std::vector<Idea> ideas_of(const std::string& nb_id) const;
    int remove_idea(const std::string& id);
    int remove_page(const std::string& id);
    int remove_notebook(const std::string& id);
    Registry clone() const;
};

struct JournalEntry {
    std::string verb;
    Registry state;
};

struct Journal {
    std::vector<JournalEntry> entries;
    i64 total_records = 0;
    i64 total_rollbacks = 0;
    void record(const std::string& verb, const Registry& registry);
    int depth() const;
    bool rollback(int steps, Registry& restored);
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    std::vector<std::string> handle(const std::string& verb, const std::vector<Field>& fields);
    std::vector<std::string> cmd_notebook(const std::vector<Field>& fields);
    std::vector<std::string> cmd_page(const std::vector<Field>& fields);
    std::vector<std::string> cmd_idea(const std::vector<Field>& fields);
    std::vector<std::string> cmd_update(const std::vector<Field>& fields);
    std::vector<std::string> cmd_remove(const std::vector<Field>& fields);
    std::vector<std::string> cmd_rollback(const std::vector<Field>& fields);
    i64 page_total(const std::string& page_id) const;
    std::vector<std::string> alert(const std::string& page_id, i64 before, i64 after) const;
};

struct Rollup {
    i64 count = 0;
    i64 sum = 0;
    i64 mean_bps = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 spread = 0;
    i64 outliers = 0;
};

struct PageScore {
    std::string page_id;
    i64 score = 0;
    int count = 0;
    i64 order = 0;
};

Line lex_line(const std::string& text);
bool gather_fields(const std::vector<Field>& fields,
                   const std::vector<std::string>& allowed,
                   std::map<std::string, std::string>& out);
Status parse_int(const std::string& text, i64& value);
bool valid_id(const std::string& text);
bool valid_label(const std::string& text);
bool in_range(i64 value, i64 low, i64 high);
std::string err_line(const std::string& code, const std::string& detail = "");

bool tool_valid(const std::string& tool);
bool color_valid(const std::string& color);
Notebook build_notebook(const std::string& id, const std::string& title, const std::string& color);
Page build_page(const std::string& id, const std::string& nb, i64 order, const std::string& title);
Idea build_idea(const std::string& id, const std::string& page, const std::string& tool,
                i64 weight, const std::string& label, const std::string& color);
bool idea_invariant(const Idea& idea);
bool page_invariant(const Page& page);
Idea with_updates(const Idea& idea, const IdeaUpdate& changes);

Rollup evaluate_rollup(std::vector<i64> values);
i64 percentile(const std::vector<i64>& values, int num);
i64 median(const std::vector<i64>& values);
i64 mean_bps(i64 total, i64 count);
std::vector<std::string> format_find(const std::string& nb_id, i64 total, i64 matched,
                                     const std::vector<Idea>& rows);
std::vector<std::string> format_board(const std::string& nb_id,
                                      const std::vector<PageScore>& pages,
                                      const Rollup& summary, i64 limit);

std::vector<std::string> run_find(const Registry& registry, const std::vector<Field>& fields);
std::vector<std::string> run_board(const Registry& registry, const std::vector<Field>& fields);
std::vector<PageScore> page_ladder(const Registry& registry, const std::string& nb_id);
void order_ideas(std::vector<Idea>& rows, const std::string& sort_key, bool descending);

}  // namespace engine

#endif
