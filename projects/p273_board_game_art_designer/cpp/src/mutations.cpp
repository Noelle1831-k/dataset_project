#include "app.hpp"

using namespace std;

namespace artstudio {

vector<string> addAsset(Store &store, History &history,
                        const vector<string> &args) {
    AddArgs record{};
    string error;
    if (!parseAdd(args, record, error)) {
        return {error};
    }
    if (store.contains(static_cast<int>(record.id))) {
        return {"ERR DUP"};
    }
    if (store.count() >= MAX_ASSETS) {
        return {"ERR FULL"};
    }
    history.push(store.snapshot());
    Asset asset{static_cast<int>(record.id), record.kind, record.name,
                record.palette, record.complexity, record.layer};
    store.insert(asset);
    return {"OK ADD " + to_string(record.id)};
}

vector<string> updateAsset(Store &store, History &history,
                           const vector<string> &args) {
    UpdateArgs parsed{};
    string error;
    if (!parseUpdate(args, parsed, error)) {
        return {error};
    }
    const Asset *current = store.get(static_cast<int>(parsed.id));
    if (current == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    history.push(store.snapshot());
    Asset changed{static_cast<int>(parsed.id), current->kind, current->name,
                  parsed.palette, parsed.complexity, parsed.layer};
    store.insert(changed);
    return {"OK UPDATE " + to_string(parsed.id)};
}

vector<string> deleteAsset(Store &store, History &history,
                           const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    long long id = 0;
    if (!parseIntStrict(args[0], id) || !inRange(id, 1, MAX_ID)) {
        return {"ERR ID"};
    }
    int assetId = static_cast<int>(id);
    if (!store.contains(assetId)) {
        return {"ERR NOT_FOUND"};
    }
    history.push(store.snapshot());
    store.remove(assetId);
    return {"OK DELETE " + to_string(id)};
}

vector<string> undoCommands(Store &store, History &history,
                            const vector<string> &args) {
    long long count = 0;
    string error;
    if (!parseUndo(args, count, error)) {
        return {error};
    }
    if (history.empty()) {
        return {"ERR NO_HISTORY"};
    }
    long long restored = 0;
    Snapshot snapshot;
    while (restored < count && !history.empty()) {
        if (!history.pop(snapshot)) {
            break;
        }
        store.restore(snapshot);
        restored += 1;
    }
    return {"OK UNDO " + to_string(restored) + " " +
            to_string(history.remaining())};
}

}  // namespace artstudio
