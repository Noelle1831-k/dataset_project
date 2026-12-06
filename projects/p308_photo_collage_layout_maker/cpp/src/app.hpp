#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>

constexpr int MAX_PHOTOS = 64;
constexpr int MAX_W = 80;
constexpr int MAX_H = 40;
constexpr int MAX_BORDER = 8;
constexpr int MAX_EFFECT = 3;
constexpr int MAX_HISTORY = 200;
constexpr int ID_MAX = 12;
constexpr int INT_MAX_LEN = 6;

struct Item {
    std::string id;
    int x;
    int y;
    int w;
    int h;
    int border;
    int effect;
};

struct Snapshot {
    int cw;
    int ch;
    std::vector<Item> items;
};

struct State {
    bool ready;
    int cw;
    int ch;
    std::vector<Item> items;
    std::vector<Snapshot> hist;
};

std::vector<std::string> tokenize(const std::string &line);
bool validId(const std::string &text);
bool toInt(const std::string &text, int &out);
bool inRange(int value, int lo, int hi);
bool argcIs(const std::vector<std::string> &tokens, std::initializer_list<int> allowed);
std::string commandOf(const std::vector<std::string> &tokens);

State newState();
void resetState(State &state, int cw, int ch);
int itemCount(const State &state);
int findIndex(const State &state, const std::string &pid);
bool overlaps(const State &state, int x, int y, int w, int h, const std::string &ignoreId);
bool fitPosition(const State &state, int w, int h, int &outX, int &outY);
Item makeItem(const std::string &pid, int x, int y, int w, int h);
void appendItem(State &state, const Item &item);
void removeAt(State &state, int idx);
std::vector<Item> cloneItems(const State &state);
void restoreItems(State &state, const std::vector<Item> &snaps);

void historyPush(State &state);
int historyDepth(const State &state);
bool historyUndo(State &state, int steps);
std::vector<std::string> historyHandle(State &state, const std::vector<std::string> &tokens);

bool mutationsApply(State &state, const std::string &cmd,
                    const std::vector<std::string> &tokens,
                    std::vector<std::string> &out);

int areaOf(const Item &item);
std::vector<const Item *> topItems(const State &state, int k);
std::vector<std::string> rankingHandle(State &state, const std::vector<std::string> &tokens);
std::vector<int> sortedAreas(const State &state);
int medianArea(const std::vector<int> &areas);
int maxArea(const State &state);

std::vector<std::string> queryHandle(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> analyticsStats(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> analyticsRender(State &state);
std::vector<std::string> analyticsHandle(State &state, const std::vector<std::string> &tokens);

#endif
