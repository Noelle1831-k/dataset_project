#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int RACE_COUNT = 4;
const int CLASS_COUNT = 4;
const int ATTR_COUNT = 5;

extern const char *RACE_LIST[RACE_COUNT];
extern const char *CLASS_LIST[CLASS_COUNT];
extern const char *ATTR_LIST[ATTR_COUNT];

struct Character {
    std::string cid;
    std::string name;
    std::string race;
    std::string klass;
    int level;
    int strv;
    int dexv;
    int intv;
    int vitv;
    std::vector<std::string> equipped;
    Character();
    Character(const std::string &c, const std::string &n,
              const std::string &r, const std::string &k);
};

struct Store {
    long long points;
    long long total_created;
    long long total_deleted;
    std::vector<Character> items;
    std::map<std::string, int> index;
    Store();
    void reset(long long budget);
    Character *lookup(const std::string &cid);
    bool has(const std::string &cid) const;
    void add(const Character &ch);
    bool remove(const std::string &cid, Character *out);
    void insert_at(int pos, const Character &ch);
    int count() const;
};

struct Frame {
    std::string op;
    std::string cid;
    std::string attr;
    std::string item;
    int prev;
    int count;
    int pos;
    Character snap;
    bool has_snap;
    Frame();
};

struct History {
    std::vector<Frame> frames;
    void clear();
    void push(const Frame &frame);
    bool empty() const;
    bool undo(Store &store, std::string &op_out);
};

std::vector<std::string> split_line(const std::string &line);
bool is_int_tok(const std::string &tok);
long long to_int_tok(const std::string &tok);
bool is_word_tok(const std::string &tok, int maxlen);
bool in_range_ll(long long value, long long low, long long high);
int race_index(const std::string &value);
int class_index(const std::string &value);
int attr_index(const std::string &value);
int *attr_slot(Character &ch, int index);

int attr_mod(int value);
long long char_score(const Character &ch);
long long char_power(const Character &ch);
long long spent_points(const Character &ch);
long long floor_div(long long num, long long den);

void cmd_init(Store &store, History &hist, const std::vector<std::string> &args,
              std::vector<std::string> &out);
void cmd_create(Store &store, History &hist, const std::vector<std::string> &args,
                std::vector<std::string> &out);
void cmd_set(Store &store, History &hist, const std::vector<std::string> &args,
             std::vector<std::string> &out);
void cmd_equip(Store &store, History &hist, const std::vector<std::string> &args,
               std::vector<std::string> &out);
void cmd_levelup(Store &store, History &hist, const std::vector<std::string> &args,
                 std::vector<std::string> &out);
void cmd_del(Store &store, History &hist, const std::vector<std::string> &args,
             std::vector<std::string> &out);

void cmd_get(Store &store, const std::vector<std::string> &args,
             std::vector<std::string> &out);
void cmd_list(Store &store, const std::vector<std::string> &args,
              std::vector<std::string> &out);
bool char_matches(const Character &ch, const std::string &race,
                  const std::string &klass);

bool rank_less(const Character &a, const Character &b);
void cmd_top(Store &store, const std::vector<std::string> &args,
             std::vector<std::string> &out);

void cmd_stats(Store &store, std::vector<std::string> &out);

bool dispatch(Store &store, History &hist, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);

#endif
