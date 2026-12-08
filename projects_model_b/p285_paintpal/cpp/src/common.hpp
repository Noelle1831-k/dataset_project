#ifndef PAINTPAL_COMMON_HPP
#define PAINTPAL_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadValue,
    BadKey,
    Duplicate,
    NotFound,
    Unknown,
    Empty
};

struct Stroke {
    std::string ident;
    std::string brush;
    i64 size = 0;
    i64 opacity = 0;
    std::string blend;
    i64 sequence = 0;
};

struct Alerts {
    i64 low = 0;
    i64 high = 0;
    i64 oversize = 0;
};

const std::vector<std::string>& brushes();
const std::vector<std::string>& blends();
const std::vector<std::string>& sorts();
const char* status_code(Status status);
bool valid_identifier(const std::string& text);
Status build_stroke(const std::string& ident, const std::string& brush,
                    i64 size, i64 opacity, const std::string& blend,
                    i64 sequence, Stroke& out);
Stroke clone_stroke(const Stroke& row);
bool is_low(i64 opacity);
bool is_high(i64 opacity);
bool is_oversize(i64 size);

std::vector<std::string> tokenize(const std::string& line);
std::string uppercase_copy(const std::string& text);
bool decode_i64(const std::string& token, i64& value);
Status decode_bounded(const std::string& token, i64 low, i64 high, i64& value);
bool split_key_value(const std::string& token, std::string& key,
                     std::string& value);
bool decode_choice(const std::string& token,
                   const std::vector<std::string>& choices,
                   std::string& value);
int id_compare(const std::string& left, const std::string& right);

class Registry {
public:
    i64 count() const;
    bool contains(const std::string& ident) const;
    Stroke* find(const std::string& ident);
    const Stroke* find(const std::string& ident) const;
    bool add(Stroke stroke);
    bool replace(const Stroke& stroke);
    bool remove(const std::string& ident);
    std::vector<Stroke> values() const;
    std::vector<Stroke> snapshot() const;
    void restore(const std::vector<Stroke>& rows);
    std::map<std::string, i64> count_by_brush() const;

private:
    std::map<std::string, Stroke> rows_;
    i64 next_sequence_ = 0;
};

class JournalLog {
public:
    std::size_t depth() const;
    void capture(const Registry& registry);
    i64 rollback(Registry& registry, i64 steps);
    void clear();

private:
    std::vector<std::vector<Stroke>> frames_;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry, JournalLog& journal);
    std::string add(const std::vector<std::string>& args);
    std::string update(const std::vector<std::string>& args);
    std::string remove(const std::vector<std::string>& args);
    std::string rollback(const std::vector<std::string>& args);
    Alerts alert_counts() const;
    Registry& registry();

private:
    void prepare();
    Registry& registry_;
    JournalLog& journal_;
};

class StrokeSearch {
public:
    explicit StrokeSearch(Registry& registry);
    std::vector<std::string> execute(const std::vector<std::string>& args);

private:
    Registry& registry_;
};

class MetricsCalculator {
public:
    MetricsCalculator(Registry& registry, const OperationEngine& engine);
    std::vector<std::string> report() const;
    static i64 median(const std::vector<i64>& values);
    static i64 percentile90(const std::vector<i64>& values);

private:
    Registry& registry_;
    const OperationEngine& engine_;
};

struct DispatchResult {
    std::vector<std::string> lines;
    bool stop = false;
};

class CommandRouter {
public:
    CommandRouter(OperationEngine& engine, StrokeSearch& search,
                  MetricsCalculator& metrics);
    DispatchResult dispatch(const std::vector<std::string>& tokens);

private:
    OperationEngine& engine_;
    StrokeSearch& search_;
    MetricsCalculator& metrics_;
};

}  // namespace engine

#endif
