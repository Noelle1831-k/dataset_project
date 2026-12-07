#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace vst {

constexpr int MAX_ID = 16;
constexpr int MAX_LANG = 8;
constexpr int MAX_TEXT = 80;
constexpr int MAX_PROJECTS = 32;
constexpr int MAX_CUES = 96;
constexpr int MAX_TRANS = 4;
constexpr int MAX_HISTORY = 6;
constexpr long long MAX_ORD = 2147483647LL;

using Lines = std::vector<std::string>;

struct Cue {
    int idx = 0;
    long long start = 0;
    long long end = 0;
    std::string text;
    std::map<std::string, std::string> translations;
};

struct Snapshot {
    int next_idx = 1;
    std::vector<Cue> cues;
};

struct Project {
    std::string pid;
    std::string src;
    std::string dst;
    long long duration = 0;
    int next_idx = 1;
    std::vector<Cue> cues;
    std::vector<Snapshot> history;

    Cue* find_cue(int idx);
    Cue& add_cue(long long start, long long end, const std::string& text);
    void remove_cue(Cue* cue);
    Snapshot export_state() const;
    void restore_state(const Snapshot& state);
};

struct Store {
    Store();
    Project* find(const std::string& pid);
    Project* create(const std::string& pid, const std::string& src,
                    const std::string& dst, long long duration,
                    std::string& error);
    std::vector<Project> projects;
};

struct UIntResult {
    const char* error = nullptr;
    long long value = 0;
};

std::vector<std::string> tokenize(const std::string& line);
bool valid_id(const std::string& value);
bool valid_lang(const std::string& value);
bool valid_text(const std::string& value);
bool parse_text(const std::vector<std::string>& tokens, std::size_t start,
                std::string& out);
UIntResult parse_uint(const std::string& token, long long low, long long high);
std::string fail(const char* code);

void record(Project& project);
bool undo(Project& project);
Lines undo_command(Store& store, const std::vector<std::string>& tokens);

Lines new_project(Store& store, const std::vector<std::string>& tokens);
Lines add_cue(Store& store, const std::vector<std::string>& tokens);
Lines set_translation(Store& store, const std::vector<std::string>& tokens);
Lines delete_cue(Store& store, const std::vector<std::string>& tokens);

Lines view(Store& store, const std::vector<std::string>& tokens);
Lines stats(Store& store, const std::vector<std::string>& tokens);

int text_score(const std::string& text);
int cue_score(const Cue& cue, const std::string& lang);
std::vector<const Cue*> rank_cues(const std::vector<const Cue*>& cues,
                                  const std::string& lang, std::size_t limit);
const Cue* best_cue(const Project& project, const std::string& lang, int& score);

Lines dispatch(Store& store, const std::vector<std::string>& tokens);
int run();

}  // namespace vst

#endif
