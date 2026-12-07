#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

constexpr int MAX_STEPS = 64;
constexpr int MAX_HISTORY = 64;

struct Step {
    std::string id;
    int root;
    std::string quality;
    int beats;
    int velocity;
};

struct Snapshot {
    int bpm;
    int shift;
    std::vector<Step> steps;
};

struct Store {
    int bpm;
    int shift;
    std::vector<Step> steps;
    std::vector<Snapshot> history;
    Store();
};

extern const std::vector<std::string> ROOTS;
extern const std::map<std::string, std::vector<int>> QUALITIES;

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int low, int high, int &out);
bool validId(const std::string &token);
bool parseRoot(const std::string &token, int &out);
bool parseQuality(const std::string &token, std::string &out);
std::string noteName(int root, int shift);

int indexOf(const Store &store, const std::string &stepId);
bool hasId(const Store &store, const std::string &stepId);
Step *getStep(Store &store, const std::string &stepId);
Snapshot snapshot(const Store &store);
void restore(Store &store, const Snapshot &snap);
int beatsTotal(const Store &store);

std::vector<std::string> addStep(Store &store, const std::vector<std::string> &args);
std::vector<std::string> setStep(Store &store, const std::vector<std::string> &args);
std::vector<std::string> deleteStep(Store &store, const std::vector<std::string> &args);
std::vector<std::string> moveStep(Store &store, const std::vector<std::string> &args);
std::vector<std::string> setTempo(Store &store, const std::vector<std::string> &args);
std::vector<std::string> transpose(Store &store, const std::vector<std::string> &args);

void prune(Store &store);
void push(Store &store);
int depth(const Store &store);
bool canUndo(const Store &store);
int rewind(Store &store, int target);
std::vector<std::string> undo(Store &store);

bool visibleBounds(const Store &store, int low, int high, int &first, int &last);
std::string formatRow(const Store &store, int index);
std::vector<std::string> listRange(Store &store, const std::vector<std::string> &args);

int tritonePairs(const std::vector<int> &intervals);
int secondGaps(const std::vector<int> &intervals);
int tensionScore(int root, const std::string &quality);
std::vector<std::string> rankSteps(Store &store, const std::vector<std::string> &args);

int medianBeats(const Store &store);
std::string dominantQuality(const Store &store);
int distinctRoots(const Store &store);
std::vector<std::string> stats(Store &store, const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, const std::string &line);

#endif
