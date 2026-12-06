#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <map>
#include <string>
#include <vector>

struct Session {
    int ident;
    std::vector<int> notes;

    Session();
    Session(int id, const std::vector<int> &values);
    void replace(const std::vector<int> &values);
    int size() const;
};

struct Store {
    std::map<int, Session> items;

    Store();
    int count() const;
    bool has(int ident) const;
    Session *get(int ident);
    bool insert(int ident, const std::vector<int> &notes);
    bool update(int ident, const std::vector<int> &notes);
    bool remove(int ident, std::vector<int> &removed);
    std::vector<int> ids() const;
    void clear();
};

struct JournalEntry {
    std::string action;
    int ident;
    std::vector<int> notes;
    bool has_notes;
};

struct KeyResult {
    int ident;
    int tonic;
    std::string mode;
    int score;
    int confidence;
    int inside;
    int total_notes;
};

struct KeyStats {
    int count;
    int notes;
    int distinct;
    int average;
    int median;
    int minimum;
    int maximum;
    int major;
    int minor;
};

bool parse_integer(const std::string &token, int &value);
bool parse_positive(const std::string &token, int &value);
bool parse_pitch(const std::string &token, int &pitch);
bool parse_notes(const std::vector<std::string> &tokens, std::vector<int> &notes);
std::string pitch_name(int pitch);

void record(std::vector<JournalEntry> &history, const std::string &action,
            int ident, const std::vector<int> *notes);
bool undo(std::vector<JournalEntry> &history, Store &store, std::string &action,
          int &ident);
int depth(const std::vector<JournalEntry> &history);
void clear(std::vector<JournalEntry> &history);

std::string add_session(Store &store, std::vector<JournalEntry> &history, int ident,
                        const std::vector<int> &notes);
std::string update_session(Store &store, std::vector<JournalEntry> &history,
                           int ident, const std::vector<int> &notes);
std::string delete_session(Store &store, std::vector<JournalEntry> &history,
                           int ident);

std::vector<Session> collect(const Store &store);
Session *lookup(Store &store, int ident);
int note_count(const Session *session);
int distinct_count(const std::vector<int> &notes);
int occurrences(const std::vector<int> &notes, int pitch);

KeyResult candidate_score(const std::vector<int> &notes, int tonic,
                          const std::string &mode);
KeyResult analyze(const std::vector<int> &notes);
std::vector<KeyResult> rank_collections(Store &store, int limit);
std::string format_key(const KeyResult &result);

KeyStats statistics(const Store &store);
std::string stats_line(const KeyStats &stats);

int dispatch(const std::vector<std::string> &tokens, Store &store,
             std::vector<JournalEntry> &history, std::vector<std::string> &output);

#endif
