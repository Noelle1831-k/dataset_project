#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Element {
    std::string id;
    std::string kind;
    int x;
    int y;
    int w;
    int h;
    int style;
    int layer;
};

struct Canvas {
    int width;
    int height;
    std::map<std::string, Element> elements;
    std::vector<std::string> order;
    std::map<std::string, std::map<std::string, bool> > links;
    int linkCount;
    int nextLayer;
};

struct Frame {
    std::string cmd;
    int width;
    int height;
    int nextLayer;
    int linkCount;
    std::map<std::string, Element> elements;
    std::map<std::string, std::map<std::string, bool> > links;
    std::vector<std::string> order;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, long long &out);
bool parseBounded(const std::string &tok, long long lo, long long hi, long long &out);
bool isIdent(const std::string &tok);
bool parseKind(const std::string &tok, std::string &out);
int areaOf(const Element &elem);
long long squaredDistance(int ax, int ay, int aw, int ah,
                          int bx, int by, int bw, int bh);
bool insideBox(const Element &elem, int bx, int by, int bw, int bh);
bool containsRect(int x, int y, int w, int h, int px, int py, int pw, int ph);

void canvasInit(Canvas &canvas);
bool canvasReady(const Canvas &canvas);
void canvasReset(Canvas &canvas, int width, int height);
Element *findElement(Canvas &canvas, const std::string &id);
bool hasElement(const Canvas &canvas, const std::string &id);
void insertElement(Canvas &canvas, const Element &elem);
int removeElement(Canvas &canvas, const std::string &id);
bool addLink(Canvas &canvas, const std::string &src, const std::string &dst);
bool hasLink(const Canvas &canvas, const std::string &src, const std::string &dst);
int outDegree(const Canvas &canvas, const std::string &id);
int inDegree(const Canvas &canvas, const std::string &id);
int countLinks(const std::map<std::string, std::map<std::string, bool> > &links);

std::string cmdCanvas(Canvas &canvas, const std::vector<std::string> &args);
std::string cmdAdd(Canvas &canvas, const std::vector<std::string> &args);
std::string cmdMove(Canvas &canvas, const std::vector<std::string> &args);
std::string cmdStyle(Canvas &canvas, const std::vector<std::string> &args);
std::string cmdLink(Canvas &canvas, const std::vector<std::string> &args);
std::string cmdDel(Canvas &canvas, const std::vector<std::string> &args);

bool shouldRecord(const std::string &cmd);
Frame snapshot(const Canvas &canvas, const std::string &cmd);
void pushFrame(std::vector<Frame> &stack, const Frame &frame);
std::string replay(Canvas &canvas, const Frame &frame);
std::string cmdUndo(Canvas &canvas, const std::vector<std::string> &args,
                    std::vector<Frame> &stack);
std::size_t historyDepth(const std::vector<Frame> &stack);

bool rankLess(const Canvas &canvas, const std::string &left, const std::string &right);
std::vector<std::string> rankAll(const Canvas &canvas);
std::vector<std::string> cmdRank(Canvas &canvas, const std::vector<std::string> &args);
std::vector<std::string> topArea(const Canvas &canvas, int limit);
std::string bestStyle(const Canvas &canvas);

std::vector<std::string> querySortByPosition(const Canvas &canvas,
                                             const std::vector<std::string> &ids);
std::vector<std::string> queryDispatch(Canvas &canvas,
                                       const std::vector<std::string> &args);

struct Totals {
    int count;
    int areaTotal;
    int areaMax;
    int links;
};

Totals computeTotals(const Canvas &canvas);
int floorMean(int total, int count);
std::map<std::string, int> kindCounts(const Canvas &canvas);
std::vector<std::string> statsLines(const Canvas &canvas);
std::vector<std::string> exportLines(const Canvas &canvas);

std::vector<std::string> dispatchCommand(Canvas &canvas, std::vector<Frame> &stack,
                                         const std::string &cmd,
                                         const std::vector<std::string> &args);

#endif
