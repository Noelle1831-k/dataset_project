#include "app.hpp"

using namespace std;

MutationResult::MutationResult(bool success, const string &text)
    : ok(success), message(text) {}

MutationResult AddAsset(Store &store, const string &asset_id,
                        const string &category, int weight,
                        const vector<string> &tags) {
    if (store.Has(asset_id)) {
        return MutationResult(false, "ERR DUP_ID");
    }
    if (static_cast<int>(tags.size()) > MAX_TAGS) {
        return MutationResult(false, "ERR RANGE");
    }
    store.Insert(Asset(asset_id, category, weight, tags));
    string message = "OK ADD " + asset_id + " " + to_string(store.Count());
    return MutationResult(true, message);
}

MutationResult UpdateAsset(Store &store, const string &asset_id,
                           const string &category, int weight,
                           const vector<string> &tags) {
    Asset *asset = store.Get(asset_id);
    if (asset == NULL) {
        return MutationResult(false, "ERR NO_ID");
    }
    if (static_cast<int>(tags.size()) > MAX_TAGS) {
        return MutationResult(false, "ERR RANGE");
    }
    asset->category = category;
    asset->weight = weight;
    asset->tags = tags;
    return MutationResult(true, "OK UPDATE " + asset_id);
}

MutationResult AttachTag(Store &store, const string &asset_id,
                         const string &tag) {
    Asset *asset = store.Get(asset_id);
    if (asset == NULL) {
        return MutationResult(false, "ERR NO_ID");
    }
    for (const string &existing : asset->tags) {
        if (existing == tag) {
            return MutationResult(false, "ERR DUP_TAG");
        }
    }
    if (static_cast<int>(asset->tags.size()) >= MAX_TAGS) {
        return MutationResult(false, "ERR RANGE");
    }
    asset->tags.push_back(tag);
    string message = "OK TAG " + asset_id + " " + tag + " " +
                     to_string(asset->tags.size());
    return MutationResult(true, message);
}

MutationResult RemoveAsset(Store &store, const string &asset_id) {
    if (!store.Has(asset_id)) {
        return MutationResult(false, "ERR NO_ID");
    }
    store.Remove(asset_id);
    string message = "OK REMOVE " + asset_id + " " + to_string(store.Count());
    return MutationResult(true, message);
}
