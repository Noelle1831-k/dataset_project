#include "app.hpp"

HistoryEntry::HistoryEntry() : hasOld(false), oldK(0) {}

bool canRecord(const State &state) {
    return state.history.size() < 4096;
}

void recordCreate(State &state, const std::string &datasetId) {
    HistoryEntry entry;
    entry.action = "CREATE";
    entry.datasetId = datasetId;
    state.history.push_back(entry);
}

void recordSet(State &state, const std::string &datasetId, const std::string &sampleId,
               const Sample *oldSample) {
    HistoryEntry entry;
    entry.action = "SET";
    entry.datasetId = datasetId;
    entry.sampleId = sampleId;
    entry.hasOld = oldSample != nullptr;
    if (entry.hasOld) {
        entry.oldSample = *oldSample;
    }
    state.history.push_back(entry);
}

void recordDel(State &state, const std::string &datasetId, const Sample &oldSample) {
    HistoryEntry entry;
    entry.action = "DEL";
    entry.datasetId = datasetId;
    entry.sampleId = oldSample.sampleId;
    entry.hasOld = true;
    entry.oldSample = oldSample;
    state.history.push_back(entry);
}

void recordTrain(State &state, const std::string &datasetId, int oldK) {
    HistoryEntry entry;
    entry.action = "TRAIN";
    entry.datasetId = datasetId;
    entry.oldK = oldK;
    state.history.push_back(entry);
}

std::pair<std::string, std::string> undo(State &state) {
    if (state.history.empty()) {
        return std::make_pair(std::string(), std::string("NOHIST"));
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    Dataset *dataset = findDataset(state, entry.datasetId);
    if (entry.action == "CREATE") {
        removeDataset(state, entry.datasetId);
        return std::make_pair(entry.action, std::string());
    }
    if (dataset == nullptr) {
        return std::make_pair(entry.action, std::string("NOENT"));
    }
    if (entry.action == "SET") {
        if (!entry.hasOld) {
            removeSample(*dataset, entry.sampleId);
        } else {
            setSample(*dataset, entry.oldSample);
        }
    } else if (entry.action == "DEL") {
        setSample(*dataset, entry.oldSample);
    } else if (entry.action == "TRAIN") {
        dataset->modelK = entry.oldK;
    } else {
        return std::make_pair(entry.action, std::string("CMD"));
    }
    return std::make_pair(entry.action, std::string());
}
