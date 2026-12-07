#ifndef DESIGNBOARD_COMMON_HPP
#define DESIGNBOARD_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::map;
using std::pair;
using std::string;
using std::unordered_map;
using std::vector;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

constexpr int kCanvasW = 1000;
constexpr int kCanvasH = 1000;
constexpr int kMaxToken = 64;
constexpr int kMaxId = 16;
constexpr int kMaxNote = 40;
constexpr i64 kMinInt = -100000;
constexpr i64 kMaxInt = 100000;

struct Failure {
    explicit Failure(const string& error_code) : code(error_code) {}
    string code;
};

struct Element {
    string eid;
    string kind;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    string style;
    string note;
};

struct Edge {
    string from;
    string to;
    string label;
};

struct Snapshot {
    i64 rev = 0;
    vector<Element> items;
    vector<Edge> edges;
    vector<string> order;
};

const vector<string>& kinds();
const vector<string>& styles();
const vector<string>& labels();

string trim_copy(const string& text);
bool tokenize(const string& line, string& cmd, map<string, string>& pairs);
i64 decode_int(const string& text, i64 lo = kMinInt, i64 hi = kMaxInt);
void decode_ints(const string& text, int count, vector<i64>& out);
string decode_id(const string& text);
string decode_note(const string& text);
string decode_enum(const string& text, const vector<string>& allowed);
bool has_key(const map<string, string>& pairs, const string& key);
string require_key(const map<string, string>& pairs, const string& key);
void reject_extra(const map<string, string>& pairs, const vector<string>& allowed);

bool fits_canvas(int x, int y, int w, int h);
int clamp_int(int value, int lo, int hi);
int box_area(const Element& element);
Element build_element(const string& eid, const string& kind, int x, int y,
                      int w, int h, const string& style, const string& note);
void apply_move(Element& element, int dx, int dy);
void apply_scale(Element& element, int scale_bp);
string element_fields(const Element& element);

class Registry {
public:
    void add(const Element& element);
    bool has(const string& eid) const;
    const Element& get(const string& eid) const;
    Element& get_mut(const string& eid);
    vector<string> ids() const;
    vector<Element> elements() const;
    int count() const;
    int edge_count() const;
    void link(const string& source, const string& target, const string& label);
    vector<pair<string, string>> outgoing(const string& eid) const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
    void totals(int& element_count, int& edge_count_out, i64& area) const;
    i64 rev = 0;

private:
    Element* find(const string& eid);

    vector<Element> items_;
    unordered_map<string, std::size_t> index_;
    vector<Edge> edges_;
};

class Journal {
public:
    void record(const Snapshot& snapshot);
    Status rollback(int count, Snapshot& base, int& undone);
    std::size_t depth() const;
    void reset();

private:
    vector<Snapshot> entries_;
};

class Engine {
public:
    vector<string> execute(const string& cmd, const map<string, string>& pairs);
    Registry& registry();

private:
    vector<string> handle_define(const map<string, string>& pairs);
    vector<string> handle_update(const map<string, string>& pairs);
    vector<string> handle_link(const map<string, string>& pairs);
    vector<string> handle_inspect(const map<string, string>& pairs);
    vector<string> handle_filter(const map<string, string>& pairs);
    vector<string> handle_rollback(const map<string, string>& pairs);
    vector<string> handle_report(const map<string, string>& pairs);

    Registry registry_;
    Journal journal_;
};

vector<string> run_filter(const Registry& registry, const map<string, string>& pairs);
vector<string> render_report(const Registry& registry);

}  // namespace engine

#endif
