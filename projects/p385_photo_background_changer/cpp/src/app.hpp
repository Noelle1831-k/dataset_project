#ifndef PHOTO_APP_HPP
#define PHOTO_APP_HPP

#include <string>
#include <vector>

struct Canvas {
    std::string id;
    int w;
    int h;
    std::string bg;
    std::string newbg;
    std::vector<unsigned char> mask;
    int subject;
    int applied;
    int version;
};

struct HistoryEntry {
    bool existed;
    std::string id;
    Canvas snap;
};

struct State {
    std::vector<Canvas> canvases;
    std::vector<std::string> ids;
    std::vector<HistoryEntry> history;
};

const int MAX_CANVASES = 32;
const int HISTORY_LIMIT = 64;

void splitLine(const std::string &line, std::vector<std::string> &tokens);
bool parseIntToken(const std::string &tok, int &value);
bool parseIntIn(const std::string &tok, int low, int high, int &value);
bool parseIdToken(const std::string &tok, std::string &out);
bool parseColorToken(const std::string &tok, std::string &out);
std::string parseCanvasHeader(const std::vector<std::string> &args, Canvas &target);
std::string parseRect(const std::vector<std::string> &args, std::string &cid, int &x, int &y, int &rw, int &rh);
std::string parseRefine(const std::vector<std::string> &args, std::string &cid, std::string &mode, int &steps);
std::string parseRank(const std::vector<std::string> &args, int &limit, int &floor);

State newStore();
int canvasCount(const State &state);
Canvas *findCanvas(State &state, const std::string &cid);
const Canvas *findCanvasConst(const State &state, const std::string &cid);
Canvas *addCanvas(State &state, const std::string &cid, int w, int h, const std::string &bg);
bool dropCanvas(State &state, const std::string &cid);
void restoreIds(State &state);
int canvasArea(const Canvas &canvas);
int getPixel(const Canvas &canvas, int x, int y);
int putPixel(Canvas &canvas, int x, int y, int value);
int coverageBp(const Canvas &canvas);
bool isFull(const Canvas &canvas);

void recordHistory(State &state, const std::string &cid);
int historyDepth(const State &state);
std::string undoHistory(State &state, std::string &cid);

std::string cmdSubject(State &state, const std::string &cid, int x, int y, int rw, int rh);
std::string cmdRefine(State &state, const std::string &cid, const std::string &mode, int steps);
std::string cmdApply(State &state, const std::string &cid, const std::string &color);
std::string cmdDrop(State &state, const std::string &cid);
int neighbourTotal(const Canvas &canvas, int x, int y);
int morphOnce(Canvas &canvas, bool grow);

std::string backgroundLabel(const Canvas &canvas);
std::string showLine(const Canvas &canvas);
std::vector<std::string> cmdShow(State &state, const std::string &cid);
void selectByCoverage(const State &state, int floor, std::vector<const Canvas *> &out);

bool rankBefore(const Canvas &a, const Canvas &b);
std::vector<std::string> rankLines(const State &state, int limit, int floor);

int medianOf(const std::vector<int> &values);
std::string statsLine(const State &state);

std::vector<std::string> dispatch(State &state, const std::string &line);
int main();

#endif
