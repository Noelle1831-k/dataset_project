#ifndef P196_APP_HPP
#define P196_APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Sample {
    std::string sampleId;
    int label;
    std::vector<int> features;

    Sample();
    Sample(const std::string &id, int value, const std::vector<int> &items);
};

struct Dataset {
    std::string datasetId;
    int featureCount;
    int classCount;
    int modelK;
    std::vector<Sample> samples;

    Dataset();
    Dataset(const std::string &id, int features, int classes);
};

struct Neighbor {
    long long distance;
    std::string sampleId;
    int label;
};

struct VoteResult {
    bool valid;
    int label;
    long long confidence;
    long long meanDistance;
};

struct ClassMetric {
    int label;
    int support;
    int correct;
    int precision;
    long long meanDistance;
};

struct HistoryEntry {
    std::string action;
    std::string datasetId;
    std::string sampleId;
    bool hasOld;
    Sample oldSample;
    int oldK;

    HistoryEntry();
};

struct State {
    std::vector<Dataset> datasets;
    std::vector<HistoryEntry> history;
};

bool validId(const std::string &text);
bool parseInteger(const std::string &text, long long &value);
bool parseFeature(const std::string &text, int &value);
std::vector<std::string> splitWords(const std::string &line);

Dataset *findDataset(State &state, const std::string &datasetId);
const Dataset *findDataset(const State &state, const std::string &datasetId);
Sample *findSample(Dataset &dataset, const std::string &sampleId);
const Sample *findSample(const Dataset &dataset, const std::string &sampleId);
bool addDataset(State &state, const Dataset &dataset);
bool removeDataset(State &state, const std::string &datasetId);
bool setSample(Dataset &dataset, const Sample &sample);
bool removeSample(Dataset &dataset, const std::string &sampleId);
std::vector<const Sample *> sampleList(const Dataset &dataset);
std::vector<int> usedClasses(const Dataset &dataset);

bool canRecord(const State &state);
void recordCreate(State &state, const std::string &datasetId);
void recordSet(State &state, const std::string &datasetId, const std::string &sampleId,
               const Sample *oldSample);
void recordDel(State &state, const std::string &datasetId, const Sample &oldSample);
void recordTrain(State &state, const std::string &datasetId, int oldK);
std::pair<std::string, std::string> undo(State &state);

long long squaredDistance(const std::vector<int> &left, const std::vector<int> &right);
std::vector<Neighbor> buildNeighbors(const Dataset &dataset, const std::vector<int> &features,
                                     const std::string *excludeId);
std::vector<Neighbor> selectNeighbors(const Dataset &dataset, const std::vector<int> &features,
                                      const std::string *excludeId);
VoteResult vote(const std::vector<Neighbor> &selected);
bool predict(const Dataset &dataset, const std::vector<int> &features, VoteResult &result);

std::vector<Neighbor> nearest(const std::vector<Neighbor> &neighbors, int limit);
std::vector<ClassMetric> rankClasses(const std::vector<ClassMetric> &metrics);

std::vector<std::string> createDataset(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> setSample(State &state, const std::vector<std::string> &tokens,
                                   Dataset &dataset);
std::vector<std::string> deleteSample(State &state, const std::vector<std::string> &tokens,
                                      Dataset &dataset);
std::vector<std::string> trainModel(State &state, const std::vector<std::string> &tokens,
                                    Dataset &dataset);
std::vector<std::string> evaluateDataset(const Dataset &dataset);
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);

#endif
