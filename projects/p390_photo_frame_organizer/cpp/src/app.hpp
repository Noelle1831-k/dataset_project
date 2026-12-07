#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <utility>
#include <iostream>

using std::map;
using std::pair;
using std::string;
using std::vector;

const int MAX_FRAMES = 4096;
const int MAX_CATS = 512;
const int MAX_TAGS = 8192;
const int MAX_ENTRIES = 2000;
const int HISTORY_LIMIT = 64;

struct Frame {
    string fid;
    string name;
    string category;
    int width;
    int height;
    int rating;
    vector<string> tags;

    Frame();
    Frame(const string &id, const string &nm, const string &cat, int w, int h, int r);
    bool hasTag(const string &tag) const;
    bool addTag(const string &tag);
    bool dropTag(const string &tag);
};

struct Category {
    string name;
    string theme;
    int frames;

    Category();
    Category(const string &nm, const string &th);
};

struct Entry {
    int seq;
    string kind;
    string a;
    string b;
    long long num;
    bool hasSnap;
    Frame snapFrame;
    string prevPhoto;
    bool hasPrev;

    Entry();
};

struct History {
    vector<Entry> entries;
    int seq;

    History();
};

struct Store {
    map<string, Frame> frames;
    vector<string> order;
    map<string, Category> categories;
    vector<string> catOrder;
    long long tagsTotal;
    long long applied;
    map<string, string> photos;

    Store();
};

/* parser */
vector<string> tokenize(const string &line);
bool isLowerIdent(const string &text);
bool isCommandWord(const string &text);
bool parseDigits(const string &text, int &out);
bool parseRanged(const string &text, int low, int high, int &out);
bool wantedArity(const vector<string> &tokens, size_t count);
string fail(const string &code);

/* store */
Frame *getFrame(Store &store, const string &fid);
Category *getCategory(Store &store, const string &name);
bool putFrame(Store &store, const Frame &frame);
bool removeFrame(Store &store, const string &fid, Frame &out);
bool putCategory(Store &store, const Category &category);
bool removeCategory(Store &store, const string &name, Category &out);
void allFrames(Store &store, vector<Frame *> &out);

/* history */
int historyRecord(History &history, const string &kind, const string &a, const string &b, long long num);
void historyAttachFrame(History &history, int index, const Frame &frame);
void historyAttachPrev(History &history, int index, bool hasPrev, const string &prev);
bool historyPop(History &history, Entry &out);
void historyRender(History &history, int limit, string &head, vector<string> &lines);

/* mutations */
string addFrame(Store &store, History &history, const string &fid, const string &name, const string &category, int width, int height, int rating);
string addCategory(Store &store, History &history, const string &name, const string &theme);
string addTag(Store &store, History &history, const string &fid, const string &tag);
string updateRating(Store &store, History &history, const string &fid, int rating);
string deleteFrame(Store &store, History &history, const string &fid);
string applyFrame(Store &store, History &history, const string &photo, const string &fid);
string undoLast(Store &store, History &history);

/* query */
bool frameMatches(const Frame &frame, const string &category, int minRating, const string &tag);
void searchFrames(Store &store, const string &category, int minRating, const string &tag, string &head, vector<string> &lines);
void listCategory(Store &store, const string &category, string &head, vector<string> &lines);
void scanTag(Store &store, const string &tag, string &head, vector<string> &lines);
string photoLookup(Store &store, const string &photo);

/* ranking */
int frameCompare(const Frame *a, const Frame *b);
void rankTop(Store &store, int k, string &head, vector<string> &lines);

/* analytics */
void computeStats(Store &store, string &line, string &detail);

#endif
