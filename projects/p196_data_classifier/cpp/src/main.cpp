#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>

static std::string upperWord(std::string text) {
    for (std::size_t i = 0; i < text.size(); i += 1) {
        text[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(text[i])));
    }
    return text;
}

static bool lookupDataset(State &state, const std::vector<std::string> &tokens,
                          Dataset *&dataset, std::string &error) {
    if (tokens.size() < 2) {
        error = "ARGS";
        return false;
    }
    const std::string &datasetId = tokens[1];
    if (!validId(datasetId)) {
        error = "ID";
        return false;
    }
    dataset = findDataset(state, datasetId);
    if (dataset == nullptr) {
        error = "NOENT";
        return false;
    }
    return true;
}

static bool parseFeatures(const std::vector<std::string> &tokens, std::size_t start,
                          std::vector<int> &features) {
    for (std::size_t i = start; i < tokens.size(); i += 1) {
        int value = 0;
        if (!parseFeature(tokens[i], value)) {
            return false;
        }
        features.push_back(value);
    }
    return true;
}

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string command = upperWord(tokens[0]);
    if (command == "CREATE") {
        return createDataset(state, tokens);
    }
    if (command == "SET" || command == "DEL" || command == "TRAIN" ||
        command == "PREDICT" || command == "EVAL") {
        Dataset *dataset = nullptr;
        std::string error;
        if (!lookupDataset(state, tokens, dataset, error)) {
            return {"ERR " + error};
        }
        if (command == "SET") {
            return setSample(state, tokens, *dataset);
        }
        if (command == "DEL") {
            return deleteSample(state, tokens, *dataset);
        }
        if (command == "TRAIN") {
            return trainModel(state, tokens, *dataset);
        }
        if (command == "PREDICT") {
            if (tokens.size() != static_cast<std::size_t>(2 + dataset->featureCount)) {
                return {"ERR ARGS"};
            }
            std::vector<int> features;
            if (!parseFeatures(tokens, 2, features)) {
                return {"ERR NUM"};
            }
            if (dataset->modelK <= 0) {
                return {"ERR MODEL"};
            }
            VoteResult result;
            if (!predict(*dataset, features, result)) {
                return {"ERR MODEL"};
            }
            return {"OK PREDICT " + dataset->datasetId + " " + std::to_string(result.label) +
                    " " + std::to_string(result.confidence) + " " +
                    std::to_string(result.meanDistance)};
        }
        if (tokens.size() != 2) {
            return {"ERR ARGS"};
        }
        if (dataset->modelK <= 0 || dataset->samples.size() < 2) {
            return {"ERR MODEL"};
        }
        return evaluateDataset(*dataset);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        std::pair<std::string, std::string> result = undo(state);
        if (!result.second.empty()) {
            return {"ERR " + result.second};
        }
        return {"OK UNDO " + result.first};
    }
    return {"ERR CMD"};
}

int main() {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitWords(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperWord(tokens[0]) == "QUIT") {
            return 0;
        }
        std::vector<std::string> lines = dispatch(state, tokens);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
