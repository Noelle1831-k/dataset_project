#include "app.hpp"

using namespace std;

string mutationAdd(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    long long assetId = 0;
    long long risk = 0;
    long long baseline = 0;
    if (!parseInteger(args[0], MIN_ID, MAX_ID, assetId)) {
        return "ERR ARG";
    }
    if (!parseInteger(args[3], 0, MAX_RISK, risk)) {
        return "ERR ARG";
    }
    if (!parseInteger(args[4], 0, MAX_HASH, baseline)) {
        return "ERR ARG";
    }
    if (!validName(args[1]) || !validKind(args[2])) {
        return "ERR ARG";
    }
    if (findAsset(store, static_cast<int>(assetId)) != nullptr) {
        return "ERR EXISTS";
    }
    pushHistory(history, store, "ADD", static_cast<int>(assetId));
    storeAddAsset(store, createAsset(static_cast<int>(assetId), args[1], args[2], risk, baseline));
    return "OK ADD " + to_string(assetId) + " " + to_string(risk) + " " + to_string(baseline);
}

string mutationScan(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    long long assetId = 0;
    long long severity = 0;
    if (!parseInteger(args[0], MIN_ID, MAX_ID, assetId)) {
        return "ERR ARG";
    }
    if (!parseInteger(args[2], 1, 5, severity)) {
        return "ERR ARG";
    }
    if (!validCode(args[1])) {
        return "ERR ARG";
    }
    if (findAsset(store, static_cast<int>(assetId)) == nullptr) {
        return "ERR NOT_FOUND";
    }
    pushHistory(history, store, "SCAN", static_cast<int>(assetId));
    Asset *asset = findAsset(store, static_cast<int>(assetId));
    long long points = severity * 10;
    asset->findings += 1;
    asset->threatPoints += points;
    if (severity > asset->maxSeverity) {
        asset->maxSeverity = severity;
    }
    if (severity >= 4) {
        storeAddAlert(store, static_cast<int>(assetId), "THREAT", severity, args[1]);
    }
    return "OK SCAN " + to_string(assetId) + " " + to_string(points) + " " + to_string(asset->findings);
}

string mutationVerify(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    long long assetId = 0;
    long long suppliedHash = 0;
    if (!parseInteger(args[0], MIN_ID, MAX_ID, assetId)) {
        return "ERR ARG";
    }
    if (!parseInteger(args[1], 0, MAX_HASH, suppliedHash)) {
        return "ERR ARG";
    }
    if (findAsset(store, static_cast<int>(assetId)) == nullptr) {
        return "ERR NOT_FOUND";
    }
    pushHistory(history, store, "VERIFY", static_cast<int>(assetId));
    Asset *asset = findAsset(store, static_cast<int>(assetId));
    asset->verifyCount += 1;
    asset->lastHash = suppliedHash;
    string status = "SAME";
    if (suppliedHash == asset->baselineHash) {
        asset->tampered = 0;
    } else {
        asset->tampered = 1;
        asset->drift += 1;
        storeAddAlert(store, static_cast<int>(assetId), "INTEGRITY", 3, "HASH_CHANGED");
        status = "CHANGED";
    }
    return "OK VERIFY " + to_string(assetId) + " " + status + " " + to_string(asset->drift);
}

string mutationUpdate(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    long long assetId = 0;
    long long newRisk = 0;
    if (!parseInteger(args[0], MIN_ID, MAX_ID, assetId)) {
        return "ERR ARG";
    }
    if (!parseInteger(args[1], 0, MAX_RISK, newRisk)) {
        return "ERR ARG";
    }
    Asset *asset = findAsset(store, static_cast<int>(assetId));
    if (asset == nullptr) {
        return "ERR NOT_FOUND";
    }
    long long oldRisk = asset->risk;
    pushHistory(history, store, "UPDATE", static_cast<int>(assetId));
    asset->risk = newRisk;
    return "OK UPDATE " + to_string(assetId) + " " + to_string(oldRisk) + " " + to_string(newRisk);
}

string mutationDelete(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    long long assetId = 0;
    if (!parseInteger(args[0], MIN_ID, MAX_ID, assetId)) {
        return "ERR ARG";
    }
    if (findAsset(store, static_cast<int>(assetId)) == nullptr) {
        return "ERR NOT_FOUND";
    }
    pushHistory(history, store, "DELETE", static_cast<int>(assetId));
    storeRemoveAsset(store, static_cast<int>(assetId));
    return "OK DELETE " + to_string(assetId);
}
