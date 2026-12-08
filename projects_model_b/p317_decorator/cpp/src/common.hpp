#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

inline constexpr i64 MAX_ABS_INT = 1000000000000000LL;
inline constexpr std::size_t MAX_WORD_LEN = 24;
inline constexpr std::size_t MAX_CMD_LEN = 12;
inline constexpr i64 MIN_INK = 0;
inline constexpr i64 MAX_INK = 999;
inline constexpr i64 MIN_SCALE = 1;
inline constexpr i64 MAX_SCALE = 400;
inline constexpr i64 MIN_SIDE = 1;
inline constexpr i64 MAX_SIDE = 999;
inline constexpr std::size_t MAX_MOTIFS = 1000;
inline constexpr std::size_t MAX_PANELS = 16;
inline constexpr std::size_t MAX_SLOTS = 128;
inline constexpr std::size_t JOURNAL_DEPTH = 32;

class ProtocolError {
public:
    explicit ProtocolError(std::string code) : code_(std::move(code)) {}
    [[nodiscard]] const std::string& code() const { return code_; }

private:
    std::string code_;
};

struct Reply {
    std::string status;
    std::vector<std::string> lines;
};

struct Motif {
    std::string ident;
    std::string kind;
    i64 width = 0;
    i64 height = 0;
    i64 ink = 0;

    [[nodiscard]] i64 area() const;
};

struct Placement {
    i64 slot = 0;
    std::string motif;
    i64 x = 0;
    i64 y = 0;
    i64 scale = 1;
    i64 ink = 0;
    i64 width = 0;
    i64 height = 0;

    [[nodiscard]] i64 eff_width() const;
    [[nodiscard]] i64 eff_height() const;
    [[nodiscard]] i64 area_bps() const;
};

struct Panel {
    std::string name;
    i64 width = 0;
    i64 height = 0;
    i64 next_slot = 1;
    std::vector<Placement> placements;

    [[nodiscard]] i64 area() const;
};

struct Snapshot {
    i64 next_slot = 1;
    std::vector<Placement> placements;
};

i64 effective(i64 base, i64 scale);
bool known_kind(const std::string& kind);
bool fits(i64 panel_w, i64 panel_h, i64 x, i64 y, i64 eff_w, i64 eff_h);

std::vector<std::string> tokenize(const std::string& line);
std::string decode_word(const std::string& token, std::size_t limit = MAX_WORD_LEN);
std::string decode_command(const std::string& token);
i64 decode_int(const std::string& token);
i64 decode_int_in(const std::string& token, i64 low, i64 high);
void expect_arity(const std::vector<std::string>& tokens, std::size_t low,
                  std::size_t high);

class Registry {
public:
    Motif& add_motif(Motif motif);
    const Motif& motif(const std::string& ident) const;
    Panel& add_panel(const std::string& name, i64 width, i64 height);
    Panel& panel(const std::string& name);
    std::size_t slot_index(const Panel& panel, i64 slot) const;
    std::vector<Motif> library() const;
    void bump(const std::string& key);

private:
    std::unordered_map<std::string, Motif> motifs_;
    std::map<std::string, Panel> panels_;
    std::map<std::string, i64> stats_{
        {"defines", 0}, {"frames", 0}, {"applies", 0},
        {"customizes", 0}, {"removes", 0}, {"rollbacks", 0}};
};

class JournalLog {
public:
    explicit JournalLog(std::size_t depth = JOURNAL_DEPTH);

    void record(const Panel& panel);
    std::size_t levels(const std::string& name) const;
    std::size_t rollback(Panel& panel, i64 steps);

private:
    std::unordered_map<std::string, std::deque<Snapshot>> stacks_;
    std::size_t depth_;
};

std::vector<Motif> filter_motifs(const std::vector<Motif>& motifs,
                                 const std::string& kind, i64 low_ink,
                                 i64 high_ink);
std::vector<Placement> top_placements(const std::vector<Placement>& placements,
                                      std::size_t top_k);

std::string density(i64 coverage);
i64 total_bps(const std::vector<Placement>& placements);
i64 mean_bps(const std::vector<i64>& values);
i64 median_bps(const std::vector<i64>& values);
std::size_t outliers(const std::vector<i64>& values, i64 mean);
std::string render_motif(const Motif& motif);
std::vector<std::string> report_lines(const Panel& panel, std::size_t top_k);

class Engine {
public:
    Engine(Registry& registry, JournalLog& journal);

    Reply run(const std::string& line);

private:
    Reply do_define(const std::vector<std::string>& args);
    Reply do_frame(const std::vector<std::string>& args);
    Reply do_apply(const std::vector<std::string>& args);
    Reply do_customize(const std::vector<std::string>& args);
    Reply do_rollback(const std::vector<std::string>& args);
    Reply do_filter(const std::vector<std::string>& args);
    Reply do_report(const std::vector<std::string>& args);

    Registry& registry_;
    JournalLog& journal_;
};

}  // namespace engine

#endif
