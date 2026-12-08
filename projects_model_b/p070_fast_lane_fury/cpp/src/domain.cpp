#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> CAR_MODELS = {"APEX", "VORTEX", "NOVA", "PHANTOM"};
}

bool engine::dom_normalize_id(const string& raw, string& ident) {
    if (raw.size() < 1 || raw.size() > 24) return false;
    string text = lex_upper(raw);
    for (char ch : text) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_') return false;
    }
    ident = text;
    return true;
}

bool engine::dom_normalize_car(const string& raw, string& car) {
    string text = lex_upper(raw);
    for (const string& model : CAR_MODELS) {
        if (text == model) {
            car = text;
            return true;
        }
    }
    return false;
}

i64 engine::dom_score(i64 speed, i64 grip, i64 boost, i64 laps) {
    return ((speed * 5 + grip * 3 + boost * 2) * laps) / 10;
}

i64 engine::dom_lap(i64 speed, i64 grip, i64 boost) {
    return 100000 / (speed + grip + boost);
}

string engine::dom_status_for(i64 points) {
    if (points >= 1000) return "ACE";
    if (points >= 400) return "PRO";
    return "ROOKIE";
}

Racer engine::dom_make_racer(const string& ident, const string& car, i64 speed, i64 grip) {
    Racer racer;
    racer.ident = ident;
    racer.car = car;
    racer.speed = speed;
    racer.grip = grip;
    return racer;
}
