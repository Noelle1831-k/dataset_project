#include "app.hpp"

#include <iostream>

using namespace std;

static const string QUIT = "__quit__";

static string handleLoad(Store &state, const vector<string> &tokens) {
    if (!arity(tokens, 5)) {
        return "ERR BAD_ARGS";
    }
    if (!validId(tokens[1])) {
        return "ERR BAD_ID";
    }
    if (storeHas(state, tokens[1])) {
        return "ERR DUP_IMAGE";
    }
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    bool widthOk = parseRange(tokens[2], 1, MAX_DIM, width);
    bool heightOk = parseRange(tokens[3], 1, MAX_DIM, height);
    bool seedOk = parseRange(tokens[4], 0, 255, seed);
    if (!widthOk || !heightOk || !seedOk) {
        return "ERR BAD_RANGE";
    }
    if (storeFull(state)) {
        return "ERR LIMIT";
    }
    if (!addImage(state, tokens[1], static_cast<int>(width), static_cast<int>(height), static_cast<int>(seed))) {
        return "ERR LIMIT";
    }
    Image *image = getImage(state, tokens[1]);
    if (image == NULL) {
        return "ERR LIMIT";
    }
    return "OK LOADED " + image->ident + " " + to_string(image->width) + " " + to_string(image->height) + " " +
           to_string(image->count);
}

static string handleFilter(Store &state, const vector<string> &tokens) {
    if (!arity(tokens, 4)) {
        return "ERR BAD_ARGS";
    }
    if (!validId(tokens[1])) {
        return "ERR BAD_ID";
    }
    string name = parseFilter(tokens[2]);
    if (name.empty()) {
        return "ERR BAD_FILTER";
    }
    long long intensity = 0;
    if (!parseRange(tokens[3], INTENSITY_MIN, INTENSITY_MAX, intensity)) {
        return "ERR BAD_RANGE";
    }
    Image *image = getImage(state, tokens[1]);
    if (image == NULL) {
        return "ERR NO_IMAGE";
    }
    return applyFilter(state, *image, name, static_cast<int>(intensity));
}

static string handleUndo(Store &state, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "ERR BAD_ARGS";
    }
    if (!validId(tokens[1])) {
        return "ERR BAD_ID";
    }
    Image *image = getImage(state, tokens[1]);
    if (image == NULL) {
        return "ERR NO_IMAGE";
    }
    int remaining = 0;
    if (!undoSnapshot(state, *image, remaining)) {
        return "ERR EMPTY_HISTORY";
    }
    return "OK UNDO " + image->ident + " " + to_string(remaining);
}

static string handlePreview(Store &state, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "ERR BAD_ARGS";
    }
    if (!validId(tokens[1])) {
        return "ERR BAD_ID";
    }
    Image *image = getImage(state, tokens[1]);
    if (image == NULL) {
        return "ERR NO_IMAGE";
    }
    return previewLine(*image);
}

static string handleHist(Store &state, const vector<string> &tokens) {
    if (!arity(tokens, 3)) {
        return "ERR BAD_ARGS";
    }
    if (!validId(tokens[1])) {
        return "ERR BAD_ID";
    }
    Image *image = getImage(state, tokens[1]);
    if (image == NULL) {
        return "ERR NO_IMAGE";
    }
    long long bucket = 0;
    if (!parseRange(tokens[2], 0, BUCKETS - 1, bucket)) {
        return "ERR BAD_RANGE";
    }
    int count = histogramCount(*image, static_cast<int>(bucket));
    return "OK HIST " + image->ident + " " + to_string(bucket) + " " + to_string(count) + " " +
           to_string(image->count);
}

static int selector(const vector<string> &tokens, size_t index, string &name) {
    if (tokens.size() <= index) {
        return 0;
    }
    if (tokens[index] == "-") {
        name = "-";
        return 1;
    }
    if (parseFilter(tokens[index]).empty()) {
        return 2;
    }
    name = tokens[index];
    return 1;
}

static string handleList(Store &state, const vector<string> &tokens) {
    if (tokens.size() < 1 || tokens.size() > 2) {
        return "ERR BAD_ARGS";
    }
    string name;
    int mode = selector(tokens, 1, name);
    if (mode == 2) {
        return "ERR BAD_FILTER";
    }
    bool useFilter = mode == 1;
    vector<string> ids = selectedIds(state, name, useFilter);
    return listLine(ids);
}

static string handleRank(Store &state, const vector<string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return "ERR BAD_ARGS";
    }
    long long limit = 0;
    if (!parseRange(tokens[1], 0, MAX_IMAGES, limit)) {
        return "ERR BAD_RANGE";
    }
    string name;
    int mode = selector(tokens, 2, name);
    if (mode == 2) {
        return "ERR BAD_FILTER";
    }
    bool useFilter = mode == 1;
    vector<string> ids = selectedIds(state, name, useFilter);
    return rankLine(state, ids, static_cast<int>(limit));
}

static string dispatch(Store &state, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "LOAD") {
        return handleLoad(state, tokens);
    }
    if (command == "FILTER") {
        return handleFilter(state, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(state, tokens);
    }
    if (command == "PREVIEW") {
        return handlePreview(state, tokens);
    }
    if (command == "HIST") {
        return handleHist(state, tokens);
    }
    if (command == "LIST") {
        return handleList(state, tokens);
    }
    if (command == "RANK") {
        return handleRank(state, tokens);
    }
    if (command == "QUIT") {
        return QUIT;
    }
    return "ERR UNKNOWN_COMMAND";
}

int main(void) {
    Store state;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string result = dispatch(state, tokens);
        if (result == QUIT) {
            break;
        }
        cout << result << "\n";
    }
    return 0;
}
