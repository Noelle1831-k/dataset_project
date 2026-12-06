#include "app.hpp"

#include <algorithm>
#include <set>

Sample::Sample() : label(0) {}

Sample::Sample(const std::string &id, int value, const std::vector<int> &items)
    : sampleId(id), label(value), features(items) {}

Dataset::Dataset() : featureCount(0), classCount(0), modelK(0) {}

Dataset::Dataset(const std::string &id, int features, int classes)
    : datasetId(id), featureCount(features), classCount(classes), modelK(0) {}

Dataset *findDataset(State &state, const std::string &datasetId) {
    for (std::size_t i = 0; i < state.datasets.size(); i += 1) {
        if (state.datasets[i].datasetId == datasetId) {
            return &state.datasets[i];
        }
    }
    return nullptr;
}

const Dataset *findDataset(const State &state, const std::string &datasetId) {
    for (std::size_t i = 0; i < state.datasets.size(); i += 1) {
        if (state.datasets[i].datasetId == datasetId) {
            return &state.datasets[i];
        }
    }
    return nullptr;
}

Sample *findSample(Dataset &dataset, const std::string &sampleId) {
    for (std::size_t i = 0; i < dataset.samples.size(); i += 1) {
        if (dataset.samples[i].sampleId == sampleId) {
            return &dataset.samples[i];
        }
    }
    return nullptr;
}

const Sample *findSample(const Dataset &dataset, const std::string &sampleId) {
    for (std::size_t i = 0; i < dataset.samples.size(); i += 1) {
        if (dataset.samples[i].sampleId == sampleId) {
            return &dataset.samples[i];
        }
    }
    return nullptr;
}

bool addDataset(State &state, const Dataset &dataset) {
    if (state.datasets.size() >= 64) {
        return false;
    }
    state.datasets.push_back(dataset);
    return true;
}

bool removeDataset(State &state, const std::string &datasetId) {
    for (std::size_t i = 0; i < state.datasets.size(); i += 1) {
        if (state.datasets[i].datasetId == datasetId) {
            state.datasets.erase(state.datasets.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool setSample(Dataset &dataset, const Sample &sample) {
    Sample *existing = findSample(dataset, sample.sampleId);
    if (existing != nullptr) {
        *existing = sample;
        return true;
    }
    if (dataset.samples.size() >= 256) {
        return false;
    }
    dataset.samples.push_back(sample);
    return true;
}

bool removeSample(Dataset &dataset, const std::string &sampleId) {
    for (std::size_t i = 0; i < dataset.samples.size(); i += 1) {
        if (dataset.samples[i].sampleId == sampleId) {
            dataset.samples.erase(dataset.samples.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

std::vector<const Sample *> sampleList(const Dataset &dataset) {
    std::vector<const Sample *> rows;
    for (std::size_t i = 0; i < dataset.samples.size(); i += 1) {
        rows.push_back(&dataset.samples[i]);
    }
    std::sort(rows.begin(), rows.end(), [](const Sample *left, const Sample *right) {
        return left->sampleId < right->sampleId;
    });
    return rows;
}

std::vector<int> usedClasses(const Dataset &dataset) {
    std::set<int> seen;
    for (std::size_t i = 0; i < dataset.samples.size(); i += 1) {
        seen.insert(dataset.samples[i].label);
    }
    std::vector<int> classes(seen.begin(), seen.end());
    return classes;
}
