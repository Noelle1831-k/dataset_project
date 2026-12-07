#include "common.hpp"
using namespace std;
using namespace engine;

int Registry::assetCount() const {
    return static_cast<int>(assets.size());
}

int Registry::clipCount() const {
    return static_cast<int>(clips.size());
}

void Registry::addAsset(const Asset &asset) {
    if (assets.count(asset.ident) != 0) {
        throw ProtocolError("EXISTS");
    }
    if (assetCount() >= MAX_ASSETS) {
        throw ProtocolError("FULL");
    }
    assets[asset.ident] = asset;
}

const Asset &Registry::getAsset(const string &ident) const {
    auto found = assets.find(ident);
    if (found == assets.end()) {
        throw ProtocolError("NOT_FOUND");
    }
    return found->second;
}

Clip Registry::addClip(const Asset &asset, const string &track, i64 start,
                       i64 in, i64 out, const string &effect, int strength,
                       i64 gain) {
    if (clipCount() >= MAX_CLIPS) {
        throw ProtocolError("FULL");
    }
    string ident = "c" + to_string(next_clip);
    Clip clip = makeClip(ident, asset, track, start, in, out, effect, strength, gain);
    next_clip += 1;
    clips[ident] = clip;
    order.push_back(ident);
    return clip;
}

const Clip &Registry::getClip(const string &ident) const {
    auto found = clips.find(ident);
    if (found == clips.end()) {
        throw ProtocolError("NOT_FOUND");
    }
    return found->second;
}

void Registry::replaceClip(const Clip &clip) {
    clips[clip.ident] = clip;
}

void Registry::removeClip(const string &ident) {
    getClip(ident);
    clips.erase(ident);
}
