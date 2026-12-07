#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
using Params = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string& value) : code(value) {}
};

struct Note {
    i64 id = 0;
    i64 nb = 0;
    std::string title;
    std::vector<std::string> tags;
    i64 words = 0;
    i64 pinned = 0;
    i64 rev = 1;
};

struct Notebook {
    i64 id = 0;
    std::string name;
    std::string visibility;
    std::vector<i64> notes;
};

const std::vector<std::string> kVisibilities = {"private", "shared"};
const std::vector<std::string> kSortKeys = {"words", "title", "id"};
const i64 kWordsMax = 100000;
const std::size_t kTagsLimit = 6;
const int kMaxParams = 8;

// lexer.cpp
std::string trim_text(const std::string& text);
std::vector<std::string> split_words(const std::string& text);
bool is_word(const std::string& text);
std::string upper_text(const std::string& text);
Params tokenize(const std::string& line, std::string& cmd);
void reject_unknown(const Params& params, const std::vector<std::string>& allowed);
bool int_token(const std::string& text);
i64 decode_int(const std::string& text);
i64 int_param(const Params& params, const std::string& key,
              const std::vector<std::string>& allowed, bool required,
              i64 fallback);

// domain.cpp
std::string check_name(const std::string& value);
std::string check_title(const std::string& value);
std::string check_visibility(const std::string& value);
std::vector<std::string> parse_tags(const std::string& raw);
std::string canonical_tags(const std::vector<std::string>& tags);
std::string note_row(const Note& note);
std::string note_detail(const Note& note);
i64 check_words(i64 value);
i64 check_pinned(i64 value);
i64 lower_median(const std::vector<i64>& values);
Note copy_note(const Note& note);

// registry.cpp
class Registry {
public:
    std::map<i64, Notebook> notebooks;
    std::map<i64, Note> notes;
    std::map<std::string, i64> names;
    i64 next_nb = 1;
    i64 next_note = 1;
    i64 rev = 0;

    i64 touch();
    bool name_taken(const std::string& name) const;
    Notebook* add_notebook(const std::string& name, const std::string& visibility);
    Notebook* notebook(i64 id);
    Note* add_note(i64 nb_id, const std::string& title,
                   const std::vector<std::string>& tags, i64 words, i64 pinned);
    Note* note(i64 id);
    std::vector<Note*> notes_in(i64 nb_id);
    std::vector<Note*> live_notes();
    bool delete_note(i64 id);
    void restore_note(const Note& note);
    void drop_notebook(i64 id);
};

// journal.cpp
struct JournalEntry {
    std::string kind;
    i64 nb = 0;
    i64 note = 0;
    i64 seq = 0;
    Note before;
};

class Journal {
public:
    std::vector<JournalEntry> entries;
    i64 applied = 0;

    std::size_t depth() const;
    void record(const JournalEntry& entry);
    i64 undo(Registry& reg, i64 steps);
};

// ops.cpp
class OperationEngine {
public:
    Registry& reg;
    Journal& journal;

    OperationEngine(Registry& registry, Journal& log);
    std::vector<std::string> run_register(const Params& params);
    std::vector<std::string> run_add(const Params& params);
    std::vector<std::string> run_update(const Params& params);
    std::vector<std::string> run_remove(const Params& params);
    std::vector<std::string> run_rollback(const Params& params);
};

// search.cpp
std::vector<std::string> evaluate_filter(Registry& reg, const Params& params);

// metrics.cpp
std::vector<std::string> build_report(Registry& reg, const Params& params);

}  // namespace engine
