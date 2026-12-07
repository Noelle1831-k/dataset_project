#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

const vector<string> KINDS = {"HOST", "SERVER", "NETWORK", "IDENTITY", "DATA"};

string upperText(const string& raw) {
    string value = raw;
    for (char& character : value) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    return value;
}

}  // namespace

string engine::normalizeKind(const string& raw) {
    string value = upperText(raw);
    for (const string& kind : KINDS) {
        if (kind == value) {
            return kind;
        }
    }
    return "";
}

string engine::parseStatus(const string& raw) {
    string value = upperText(raw);
    if (value == "SAFE" || value == "WATCH" || value == "ALERT") {
        return value;
    }
    return "";
}

Asset engine::createAsset(const string& asset_id, const string& kind,
                          i64 criticality, i64 exposure, i64 threat) {
    Asset asset{asset_id, kind, criticality, exposure, threat};
    if (!invariantOk(asset)) {
        return Asset{};
    }
    return asset;
}

bool engine::invariantOk(const Asset& asset) {
    if (normalizeKind(asset.kind).empty()) {
        return false;
    }
    if (asset.criticality < 1 || asset.criticality > 5) {
        return false;
    }
    if (asset.exposure < 0 || asset.exposure > 10000) {
        return false;
    }
    if (asset.threat < 0 || asset.threat > 100) {
        return false;
    }
    return true;
}

i64 engine::riskOf(const Asset& asset) {
    i64 score = asset.criticality * 900 + asset.exposure / 2 + asset.threat * 15;
    return score < 10000 ? score : 10000;
}

string engine::statusOf(const Asset& asset) {
    return classify(riskOf(asset));
}

string engine::classify(i64 score) {
    if (score >= 7000) {
        return "ALERT";
    }
    if (score >= 4000) {
        return "WATCH";
    }
    return "SAFE";
}
