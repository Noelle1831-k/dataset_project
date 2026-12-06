#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int OVR_SLOTS = 30;
const int PERSON_COUNT = 6;

struct Verb {
    std::string vid;
    std::string lang;
    std::string inf;
    std::string group;
    std::string stem;
    std::string ovr[OVR_SLOTS];
    Verb();
    Verb(const std::string &id, const std::string &language,
         const std::string &infinitive, const std::string &verb_group,
         const std::string &root);
    Verb clone() const;
};

struct Store {
    std::vector<Verb> items;
    bool has(const std::string &vid) const;
    Verb *find(const std::string &vid);
    const Verb *find(const std::string &vid) const;
    void put(const Verb &verb);
    bool remove(const std::string &vid);
    int size() const;
    std::vector<std::string> ids() const;
    std::vector<Verb> all_verbs() const;
    std::vector<std::string> lang_ids() const;
};

struct Frame {
    std::string op;
    std::string id;
    bool had_prev;
    Verb prev;
    Frame();
};

struct History {
    std::vector<Frame> frames;
    int depth_limit;
    History();
    bool record(const Frame &frame);
    bool empty() const;
    int size() const;
    bool undo(Store &store, Frame &restored);
    void drain();
};

struct RankRow {
    std::string vid;
    int score;
    std::string form;
};

std::vector<std::string> tokenize(const std::string &line);
extern const std::vector<std::string> TENSES;
extern const std::vector<std::string> PERSONS;
extern const std::vector<std::string> GROUPS;
extern const std::vector<std::string> LANGS;
bool is_id(const std::string &tok);
bool is_word(const std::string &tok, int lo, int hi);
bool is_lang(const std::string &tok);
bool is_group(const std::string &tok);
bool is_tense(const std::string &tok);
bool is_person(const std::string &tok);
bool is_key(const std::string &tok);
int find_index(const std::string &tok, const std::vector<std::string> &table);
bool parse_range(const std::string &tok, int lo, int hi, int &out);

std::string add_verb(Store &store, const std::string &vid, const std::string &lang,
                     const std::string &inf, const std::string &group,
                     const std::string &stem, Frame &frame);
std::string set_field(Store &store, const std::string &vid, const std::string &key,
                      const std::string &value, Frame &frame);
std::string set_override(Store &store, const std::string &vid,
                         const std::string &tense, const std::string &person,
                         const std::string &form, Frame &frame);
std::string delete_verb(Store &store, const std::string &vid, Frame &frame);

bool match_prefix(const std::string &text, const std::string &prefix);
std::vector<Verb> filter_verbs(const Store &store, const std::string &lang,
                               const std::string &group, const std::string &prefix);
bool resolve_form(const Verb &verb, const std::string &tense,
                  const std::string &person, std::string &out);
bool slot_used(const Verb &verb, int ti, int pi);
std::vector<Verb> scan_by_lang(const Store &store, const std::string &lang);

bool conjugate(const Verb &verb, const std::string &tense,
               const std::string &person, std::string &out);
int prefix_overlap(const std::string &form, const std::string &inf);
int difficulty(const Verb &verb, const std::string &tense, const std::string &person);
std::vector<RankRow> rank_verbs(const Store &store, const std::string &tense,
                                const std::string &person, int k);

std::vector<Verb> collected(const Store &store, const std::string &lang);
int count_langs(const Store &store, const std::vector<Verb> &verbs, const std::string &lang);
int count_group(const std::vector<Verb> &verbs, const std::string &group);
int count_overrides(const std::vector<Verb> &verbs);
void length_summary(const std::vector<Verb> &verbs, int &mean, int &low,
                    int &high, int &median);
std::vector<std::string> render(const Store &store, const std::string &lang);

#endif
