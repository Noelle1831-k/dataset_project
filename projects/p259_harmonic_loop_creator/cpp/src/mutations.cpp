#include "app.hpp"

using namespace std;

vector<string> addStep(Store &store, const vector<string> &args) {
    if (args.size() < 4 || args.size() > 5) {
        return {"ERR ARGS"};
    }
    if (!validId(args[0])) {
        return {"ERR ARGS"};
    }
    int root = 0;
    if (!parseRoot(args[1], root)) {
        return {"ERR ROOT"};
    }
    string quality;
    if (!parseQuality(args[2], quality)) {
        return {"ERR QUALITY"};
    }
    int beats = 0;
    if (!parseInteger(args[3], 1, 16, beats)) {
        return {"ERR RANGE"};
    }
    int velocity = 100;
    if (args.size() == 5 && !parseInteger(args[4], 1, 127, velocity)) {
        return {"ERR RANGE"};
    }
    if (hasId(store, args[0])) {
        return {"ERR DUP"};
    }
    if (static_cast<int>(store.steps.size()) >= MAX_STEPS) {
        return {"ERR CAP"};
    }
    push(store);
    Step step{args[0], root, quality, beats, velocity};
    store.steps.push_back(step);
    return {"OK ADD " + args[0] + " " + to_string(indexOf(store, args[0]))};
}

vector<string> setStep(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    Step *step = getStep(store, args[0]);
    if (step == nullptr) {
        return {"ERR NOID"};
    }
    int beats = 0;
    int velocity = 0;
    if (!parseInteger(args[1], 1, 16, beats) || !parseInteger(args[2], 1, 127, velocity)) {
        return {"ERR RANGE"};
    }
    push(store);
    step->beats = beats;
    step->velocity = velocity;
    return {"OK SET " + args[0]};
}

vector<string> deleteStep(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int index = indexOf(store, args[0]);
    if (index < 0) {
        return {"ERR NOID"};
    }
    push(store);
    store.steps.erase(store.steps.begin() + index);
    return {"OK DEL " + args[0] + " " + to_string(store.steps.size())};
}

vector<string> moveStep(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    int index = indexOf(store, args[0]);
    if (index < 0) {
        return {"ERR NOID"};
    }
    int target = 0;
    if (!parseInteger(args[1], 0, 63, target)) {
        return {"ERR RANGE"};
    }
    if (target >= static_cast<int>(store.steps.size())) {
        return {"ERR RANGE"};
    }
    push(store);
    Step moved = store.steps[static_cast<size_t>(index)];
    store.steps.erase(store.steps.begin() + index);
    store.steps.insert(store.steps.begin() + target, moved);
    return {"OK MOVE " + args[0] + " " + to_string(target)};
}

vector<string> setTempo(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int bpm = 0;
    if (!parseInteger(args[0], 40, 300, bpm)) {
        return {"ERR RANGE"};
    }
    push(store);
    store.bpm = bpm;
    return {"OK TEMPO " + to_string(bpm)};
}

vector<string> transpose(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int delta = 0;
    if (!parseInteger(args[0], -24, 24, delta)) {
        return {"ERR RANGE"};
    }
    push(store);
    store.shift = ((store.shift + delta) % 12 + 12) % 12;
    return {"OK TRANSPOSE " + to_string(store.shift)};
}
