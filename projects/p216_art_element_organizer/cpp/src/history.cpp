#include "app.hpp"

using namespace std;

vector<Asset> Capture(const Store &store) {
    vector<Asset> records;
    for (const Asset &asset : store.Ordered()) {
        records.push_back(asset.Clone());
    }
    return records;
}

int Push(HistoryStack &stack, const vector<Asset> &snapshot) {
    if (static_cast<int>(stack.size()) >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    stack.push_back(snapshot);
    return static_cast<int>(stack.size());
}

bool CanUndo(const HistoryStack &stack) {
    return !stack.empty();
}

MutationResult Undo(Store &store, HistoryStack &stack) {
    if (!CanUndo(stack)) {
        return MutationResult(false, "ERR NO_UNDO");
    }
    vector<Asset> records = stack.back();
    stack.pop_back();
    store.Restore(records);
    string message = "OK UNDO " + to_string(store.Count());
    return MutationResult(true, message);
}
