#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

const vector<string> KIND_VALUES = {"animal", "plant"};
const vector<string> HABITAT_VALUES = {"desert", "forest", "grassland",
                                       "pond", "reef", "tundra"};
const vector<string> WEATHER_VALUES = {"cloudy", "foggy", "rainy", "sunny"};

bool inValues(const vector<string> &values, const string &candidate) {
    return find(values.begin(), values.end(), candidate) != values.end();
}

}  // namespace

bool isKind(const string &value) {
    return inValues(KIND_VALUES, value);
}

bool isHabitat(const string &value) {
    return inValues(HABITAT_VALUES, value);
}

bool isWeather(const string &value) {
    return inValues(WEATHER_VALUES, value);
}

i64 scorePoints(i64 rarity, i64 count, i64 conf) {
    return (rarity * count * conf) / 100;
}

bool buildSpecies(const map<string, string> &kv, Species &out) {
    if (!hasExactKeys(kv, {"sid", "name", "kind", "habitat", "rarity"})) {
        return false;
    }
    if (!isId(kv.at("sid")) || !isId(kv.at("name"))) {
        return false;
    }
    if (!isKind(kv.at("kind")) || !isHabitat(kv.at("habitat"))) {
        return false;
    }
    i64 rarity = 0;
    if (!toInt(kv.at("rarity"), RARITY_LOW, RARITY_HIGH, rarity)) {
        return false;
    }
    out.sid = kv.at("sid");
    out.name = kv.at("name");
    out.kind = kv.at("kind");
    out.habitat = kv.at("habitat");
    out.rarity = rarity;
    return true;
}

bool buildObservation(const map<string, string> &kv, const Species &species,
                      Observation &out) {
    if (!hasExactKeys(kv, {"oid", "sid", "count", "conf", "weather"})) {
        return false;
    }
    if (!isId(kv.at("oid")) || !isWeather(kv.at("weather"))) {
        return false;
    }
    i64 count = 0;
    i64 conf = 0;
    if (!toInt(kv.at("count"), COUNT_LOW, COUNT_HIGH, count)) {
        return false;
    }
    if (!toInt(kv.at("conf"), CONF_LOW, CONF_HIGH, conf)) {
        return false;
    }
    out.oid = kv.at("oid");
    out.sid = species.sid;
    out.count = count;
    out.conf = conf;
    out.weather = kv.at("weather");
    out.points = scorePoints(species.rarity, count, conf);
    return true;
}

Observation cloneObservation(const Observation &source) {
    return source;
}

}  // namespace engine
