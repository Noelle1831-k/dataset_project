#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr int MAX_TOKENS = 8;
constexpr int ID_MAX = 24;
constexpr int MAX_DIM = 32;
constexpr int JOURNAL_CAP = 8;
constexpr i64 TRANSPARENT = -1;
constexpr i64 COLOR_MIN = 0;
constexpr i64 COLOR_MAX = 255;

inline const std::string ERR_SYNTAX = "ERR SYNTAX";
inline const std::string ERR_BAD_ARG = "ERR BAD_ARG";
inline const std::string ERR_DUP_ID = "ERR DUP_ID";
inline const std::string ERR_NO_PHOTO = "ERR NO_PHOTO";
inline const std::string ERR_NO_HISTORY = "ERR NO_HISTORY";
inline const std::string ERR_BAD_MODE = "ERR BAD_MODE";
inline const std::string ERR_BAD_FILTER = "ERR BAD_FILTER";

struct Photo {
    std::string pid;
    int w = 0;
    int h = 0;
    std::vector<i64> colors;
    std::vector<int> masks;
    int version = 0;

    int index(int x, int y) const { return y * w + x; }
    bool inside(int x, int y) const { return x >= 0 && x < w && y >= 0 && y < h; }
};

struct Snapshot {
    std::vector<i64> colors;
    std::vector<int> masks;
    int version = 0;
};

class Registry {
public:
    bool add(const Photo& photo);
    Photo* find(const std::string& pid);
    std::vector<Photo*> all();
    std::vector<std::string> ids() const;
    std::size_t count() const;

private:
    std::vector<Photo> photos_;
    std::unordered_map<std::string, std::size_t> index_;
};

class JournalLog {
public:
    void push(const Photo& photo);
    std::size_t depth() const;
    bool rollback(Photo& photo, int steps);

private:
    std::vector<Snapshot> states_;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry);
    std::vector<std::string> load(const std::vector<std::string>& tokens);
    std::vector<std::string> paint(const std::vector<std::string>& tokens);
    std::vector<std::string> mask(const std::vector<std::string>& tokens);
    std::vector<std::string> apply(const std::vector<std::string>& tokens);
    std::vector<std::string> rollback(const std::vector<std::string>& tokens);

private:
    Registry& registry_;
    std::unordered_map<std::string, JournalLog> journals_;
    JournalLog& logFor(const std::string& pid);
    void commit(Photo& photo);
    int cutout(Photo& photo);
    int replace(Photo& photo, i64 color);
    int refine(Photo& photo, int radius);
};

bool tokenizeLine(const std::string& line, std::vector<std::string>& tokens);
bool parseInteger(const std::string& text, i64& value);
bool parseId(const std::string& text, std::string& pid);
bool parseRange(const std::string& text, i64 low, i64 high, i64& value);

bool validDimension(i64 value);
bool validColor(i64 value);
std::string upperText(const std::string& text);
bool modeOf(const std::string& text, std::string& mode);
Photo buildPhoto(const std::string& pid, int w, int h, i64 bg);
bool checkInvariants(const Photo& photo);

bool resolveKey(const std::string& text, std::string& key);
bool resolveOp(const std::string& text, std::string& op);
bool matches(const Photo& photo, const std::string& key,
             const std::string& op, i64 value);
std::vector<std::string> filterPhotos(const std::vector<Photo*>& photos,
                                      const std::string& key,
                                      const std::string& op, i64 value);

int subjectCount(const Photo& photo);
int removedCount(const Photo& photo);
i64 coverageBp(const Photo& photo);
std::vector<i64> subjectColors(const Photo& photo);
i64 meanColor(const Photo& photo);
i64 percentile(const Photo& photo, int pct);
struct BoundingBox {
    bool present = false;
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
};
BoundingBox boundingBox(const Photo& photo);
std::string renderInspect(const Photo& photo);

}  // namespace engine

#endif
