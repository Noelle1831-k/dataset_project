#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int VERS_CAP = 8;
const int UNDO_CAP = 32;
const int MAX_NOTES = 512;
const int MAX_DEVICES = 128;

struct Version {
    int seq;
    std::string body;
};

struct Note {
    std::string id;
    std::string title;
    std::string body;
    std::string tag;
    int rev;
    int mod_seq;
    int vnext;
    std::vector<Version> versions;

    Note();
    Note(const std::string &nid, const std::string &ttl, const std::string &bdy,
         const std::string &tg, int stamp);
    void record(const std::string &body);
    bool find_version(int seq, std::string &out) const;
};

struct Snapshot {
    std::map<std::string, Note> notes;
    std::map<std::string, int> devices;
    int seq;
    std::map<std::string, int> counters;
};

struct Store {
    std::map<std::string, Note> notes;
    std::map<std::string, int> devices;
    int seq;
    std::map<std::string, int> counters;

    Store();
    int next_seq();
    Note *get(const std::string &nid);
    void put(const Note &note);
    bool remove(const std::string &nid);
    int live_count() const;
    void bump(const std::string &key, int amount);
    Snapshot snapshot() const;
    void restore_snapshot(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> frames;
    void push(Store &st);
    bool pop(Store &st);
    int depth() const;
};

Note *find_note(Store &st, const std::string &nid);

std::vector<std::string> tokenize(const std::string &line);
bool is_ascii_digits(const std::string &text);
bool parse_uint(const std::string &text, int limit, int &out);
bool valid_token(const std::string &text, int limit);
bool valid_ident(const std::string &text, int limit);

std::vector<std::string> cmd_create(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_edit(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_tag(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_del(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_sync(Store &st, const std::vector<std::string> &argv);
std::vector<std::string> cmd_hist(Store &st, const std::vector<std::string> &argv);
std::vector<std::string> cmd_restore(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_undo(Store &st, History &hist, const std::vector<std::string> &argv);
std::vector<std::string> cmd_rank(Store &st, const std::vector<std::string> &argv);
std::vector<std::string> cmd_stats(Store &st, const std::vector<std::string> &argv);

bool match_tag(const Note &note, const std::string &tag);
std::vector<const Note *> filter_notes(Store &st, const std::string &tag);
std::vector<const Note *> live_notes(Store &st);
std::map<std::string, int> tag_counts(Store &st);
std::vector<int> revision_values(Store &st);
std::vector<const Note *> pending_for_device(Store &st, int cursor);
int score_of(const Note &note);
std::vector<std::pair<const Note *, int>> ranked(Store &st, const std::string &tag, int limit);
int mean_rev(Store &st);
int median_rev(Store &st);
std::string dominant_tag(Store &st);
int total_revs(Store &st);
