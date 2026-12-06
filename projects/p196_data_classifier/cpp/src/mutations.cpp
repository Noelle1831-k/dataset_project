#include "app.hpp"

#include <string>

static bool bounded(const std::string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

std::vector<std::string> createDataset(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARGS"};
    }
    const std::string &datasetId = tokens[1];
    if (!validId(datasetId)) {
        return {"ERR ID"};
    }
    int featureCount = 0;
    int classCount = 0;
    if (!bounded(tokens[2], 1, 8, featureCount) ||
        !bounded(tokens[3], 2, 8, classCount)) {
        return {"ERR NUM"};
    }
    if (findDataset(state, datasetId) != nullptr) {
        return {"ERR EXISTS"};
    }
    if (state.datasets.size() >= 64) {
        return {"ERR CAP"};
    }
    Dataset dataset(datasetId, featureCount, classCount);
    if (!addDataset(state, dataset)) {
        return {"ERR CAP"};
    }
    recordCreate(state, datasetId);
    return {"OK CREATE " + datasetId + " " + std::to_string(featureCount) + " " +
            std::to_string(classCount)};
}

std::vector<std::string> setSample(State &state, const std::vector<std::string> &tokens,
                                   Dataset &dataset) {
    if (tokens.size() < 4) {
        return {"ERR ARGS"};
    }
    const std::string &sampleId = tokens[2];
    if (!validId(sampleId)) {
        return {"ERR ID"};
    }
    if (tokens.size() != static_cast<std::size_t>(4 + dataset.featureCount)) {
        return {"ERR ARGS"};
    }
    int label = 0;
    if (!bounded(tokens[3], 0, dataset.classCount - 1, label)) {
        return {"ERR NUM"};
    }
    std::vector<int> features;
    for (std::size_t i = 4; i < tokens.size(); i += 1) {
        int value = 0;
        if (!parseFeature(tokens[i], value)) {
            return {"ERR NUM"};
        }
        features.push_back(value);
    }
    if (!canRecord(state)) {
        return {"ERR HIST"};
    }
    Sample *oldSample = findSample(dataset, sampleId);
    if (oldSample == nullptr && dataset.samples.size() >= 256) {
        return {"ERR CAP"};
    }
    bool replacing = oldSample != nullptr;
    Sample saved;
    if (replacing) {
        saved = *oldSample;
    }
    recordSet(state, dataset.datasetId, sampleId, replacing ? &saved : nullptr);
    Sample sample(sampleId, label, features);
    setSample(dataset, sample);
    return {"OK " + std::string(replacing ? "UPDATE " : "ADD ") + dataset.datasetId + " " +
            sampleId};
}

std::vector<std::string> deleteSample(State &state, const std::vector<std::string> &tokens,
                                      Dataset &dataset) {
    if (tokens.size() != 3) {
        return {"ERR ARGS"};
    }
    const std::string &sampleId = tokens[2];
    if (!validId(sampleId)) {
        return {"ERR ID"};
    }
    Sample *oldSample = findSample(dataset, sampleId);
    if (oldSample == nullptr) {
        return {"ERR NOENT"};
    }
    if (!canRecord(state)) {
        return {"ERR HIST"};
    }
    recordDel(state, dataset.datasetId, *oldSample);
    removeSample(dataset, sampleId);
    return {"OK DEL " + dataset.datasetId + " " + sampleId};
}

std::vector<std::string> trainModel(State &state, const std::vector<std::string> &tokens,
                                    Dataset &dataset) {
    if (tokens.size() != 3) {
        return {"ERR ARGS"};
    }
    long long k = 0;
    if (!parseInteger(tokens[2], k)) {
        return {"ERR NUM"};
    }
    if (k < 1 || k > 20) {
        return {"ERR RANGE"};
    }
    std::vector<const Sample *> rows = sampleList(dataset);
    if (rows.size() < 2 || usedClasses(dataset).size() < 2) {
        return {"ERR MODEL"};
    }
    if (k > static_cast<long long>(rows.size())) {
        return {"ERR RANGE"};
    }
    if (!canRecord(state)) {
        return {"ERR HIST"};
    }
    recordTrain(state, dataset.datasetId, dataset.modelK);
    dataset.modelK = static_cast<int>(k);
    return {"OK TRAIN " + dataset.datasetId + " " + std::to_string(k) + " " +
            std::to_string(rows.size())};
}
