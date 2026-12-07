#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <string>
#include <vector>

namespace app {

const int MAX_DIM = 64;
const int MAX_CELLS = 4096;
const int MAX_UNDO = 128;
const int MAX_TOP = 64;
const long long INT_LIMIT = 1000000000LL;

const int KIND_SKIP = 0;
const int KIND_QUIT = 1;
const int KIND_ERR = 2;
const int KIND_CALL = 3;

struct Canvas {
    int w;
    int h;
    std::vector<int> cells;
};

struct Engine {
    bool live;
    Canvas canvas;
};

struct Snapshot {
    bool has_canvas;
    int w;
    int h;
    std::vector<int> cells;
};

struct ParsedLine {
    int kind;
    std::string code;
    std::string cmd;
    std::vector<std::string> words;
    std::vector<long long> nums;
};

struct Reply {
    bool ok;
    std::string text;
};

struct History {
    std::size_t limit;
    std::vector<Snapshot> entries;
};

struct Component {
    int area;
    int minx;
    int miny;
};

bool parseInt(const std::string &token, long long *out);
bool inRange(long long value, long long low, long long high);
bool capacityOk(int width, int height);
bool isCommand(const std::string &name);
int fixedArity(const std::string &name);
ParsedLine parseLine(const std::string &line);

void canvasInit(Canvas &canvas, int width, int height, int fill);
int canvasIndex(const Canvas &canvas, int x, int y);
int canvasGet(const Canvas &canvas, int x, int y);
void canvasPut(Canvas &canvas, int x, int y, int value);
bool canvasInside(const Canvas &canvas, int x, int y);
int canvasArea(const Canvas &canvas);
bool buildCanvas(Canvas *out, int width, int height, int fill);
std::string dimsText(const Canvas &canvas);
Snapshot captureCanvas(const Canvas &canvas);
Snapshot emptySnapshot();
void restoreCanvas(Engine &engine, const Snapshot &snap);
std::vector<int> rowCounts(const Canvas &canvas);
int countValue(const Canvas &canvas, int value);

void historyInit(History &history, std::size_t limit);
void historyPush(History &history, const Snapshot &snap);
bool historyUndo(History &history, Snapshot *out);
Snapshot historyCapture(const Engine &engine);
bool historyRollback(History &history, Engine &engine);

Reply opInit(Engine &engine, const std::vector<long long> &args);
Reply opSet(Engine &engine, const std::vector<long long> &args);
Reply opRect(Engine &engine, const std::vector<long long> &args);
Reply opFlood(Engine &engine, const std::vector<long long> &args);
Reply opCrop(Engine &engine, const std::vector<long long> &args);

std::vector<Component> labelComponents(const Canvas &canvas);
bool componentLess(const Component &left, const Component &right);
std::vector<Component> rankComponents(const Canvas &canvas, int depth);
std::string rankLine(const Canvas &canvas, int depth);

bool queryBBox(const Canvas &canvas, int *minx, int *miny, int *maxx, int *maxy);
std::string bboxLine(const Canvas &canvas);
std::string histLine(const Canvas &canvas);
Reply opQuery(Engine &engine, const std::vector<std::string> &args);

long long coverageBp(long long foreground, long long total);
long long meanRowMilli(long long foreground, long long rows);
int medianOf(std::vector<int> values);
std::string statsLine(const Canvas &canvas);

Reply dispatch(Engine &engine, History &history, const ParsedLine &line);
int run();

}  // namespace app

#endif
