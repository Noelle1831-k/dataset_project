#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const int MAX_LAYERS = 128;
const int MAX_STROKES = 1024;
const int MAX_HISTORY = 64;

struct Layer {
    int id;
    string name;
};

struct Stroke {
    int id;
    int layer;
    int x1;
    int y1;
    int x2;
    int y2;
    int width;
    int opacity;
    int color;
    long long ink;
};

struct Snapshot {
    int width = 0;
    int height = 0;
    vector<Layer> layers;
    vector<Stroke> strokes;
};

struct Doodle {
    int width;
    int height;
    vector<Layer> layers;
    vector<Stroke> strokes;
    vector<Snapshot> history;

    Doodle(int w = 0, int h = 0);
    void reset();
    int layerIndex(int layerId) const;
    Layer *findLayer(int layerId);
    Stroke *findStroke(int strokeId);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

bool parseInteger(const string &token, int minimum, int maximum, int &out);
bool parseColor(const string &token, int &out);
string colorText(int value);
vector<string> splitTokens(const string &line);

const char *addLayer(Doodle &doodle, int layerId, const string &name);
const char *moveLayer(Doodle &doodle, int layerId, int position);
const char *dropLayer(Doodle &doodle, int layerId);
const char *drawStroke(Doodle &doodle, int strokeId, int layerId, int x1,
                       int y1, int x2, int y2, int width, int opacity,
                       int color);
const char *eraseStroke(Doodle &doodle, int strokeId);

void remember(Doodle &doodle);
const char *undo(Doodle &doodle);
int depth(const Doodle &doodle);

string strokeLine(const Stroke &stroke);
vector<string> getStroke(Doodle &doodle, int strokeId);
vector<string> layerView(Doodle &doodle, int layerId);
vector<string> listView(Doodle &doodle);

vector<string> rankedStrokes(const Doodle &doodle);
string rankLine(int position, const Stroke &stroke);
int rankLimit(const Doodle &doodle, int limit);
vector<string> rankView(Doodle &doodle, int limit);

vector<string> statsView(Doodle &doodle);
vector<string> histogramView(Doodle &doodle, int buckets);

#endif
