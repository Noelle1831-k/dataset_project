#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Shape {
    long long id;
    std::string type;
    long long x;
    long long y;
    long long w;
    long long h;
    long long color;
    long long group;
    long long seq;
};

struct State {
    std::map<long long, Shape> shapes;
    long long sequence;
    std::vector<std::map<long long, Shape> > history;
};

struct Stats {
    long long count;
    long long total;
    long long mean;
    long long minimum;
    long long maximum;
    long long bx0;
    long long by0;
    long long bx1;
    long long by1;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseIntStrict(const std::string &tok, long long &out);
bool validId(long long value);
bool validGroup(long long value);
bool validCoord(long long value);
bool validSize(long long value);
bool validColor(long long value);
bool validType(const std::string &kind);
std::string parseAxis(const std::string &tok);
bool parseRange(const std::vector<std::string> &tokens, size_t start, size_t count,
                std::vector<long long> &out);
std::string checkShapeArgs(long long sid, long long x, long long y, long long w,
                           long long h, long long color);

long long shapeArea(const Shape &shape);
Shape makeShape(long long sid, const std::string &kind, long long x, long long y,
                long long w, long long h, long long color, long long seq);
State initState();
bool storeAdd(State &state, const Shape &shape);
Shape *findShape(State &state, long long sid);
std::vector<Shape *> allShapes(State &state);
std::map<long long, Shape> snapshotShapes(const State &state);
void restoreShapes(State &state, const std::map<long long, Shape> &frame);

bool historyPush(State &state);
long long historyUndo(State &state);

std::string opAdd(State &state, const std::vector<std::string> &tokens);
std::string opDel(State &state, const std::vector<std::string> &tokens);
std::string opMove(State &state, const std::vector<std::string> &tokens);
std::string opStyle(State &state, const std::vector<std::string> &tokens);
std::string opGroup(State &state, const std::vector<std::string> &tokens);
std::string opAlign(State &state, const std::vector<std::string> &tokens);

bool queryMatches(const Shape &shape, long long group);
std::vector<Shape *> querySelect(State &state, long long group);
std::string queryRow(const Shape &shape);
std::string parseGroupArg(const std::vector<std::string> &tokens, long long &group);
std::string cmdList(State &state, const std::vector<std::string> &tokens);

bool rankCompare(const Shape *a, const Shape *b);
std::vector<Shape *> rankOrdered(State &state, long long group);
std::string cmdRank(State &state, const std::vector<std::string> &tokens);

Stats analyticsCompute(const std::vector<Shape *> &items);
std::string cmdStats(State &state, const std::vector<std::string> &tokens);

#endif
