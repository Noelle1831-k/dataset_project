#include "common.hpp"

using namespace std;
using namespace engine;

const map<string, PlanetSpec> engine::PLANETS = {
    {"mars", {1000, 300, 220, 0, 10, 5500}},
    {"europa", {900, 240, 200, 10, 9, 6000}},
    {"terra", {850, 220, 260, 0, 10, 5000}},
};

const map<string, BuildSpec> engine::BUILD_SPECS = {
    {"hab", {120, 40}},
    {"lab", {180, 30}},
    {"extractor", {150, 60}},
    {"solar", {140, 20}},
};

GameError::GameError(const string& code_value, const string& detail_value)
    : code(code_value), detail(detail_value) {}

const char* GameError::what() const noexcept {
    return code.c_str();
}

ParseError::ParseError(const string& text) : message(text) {}

const char* ParseError::what() const noexcept {
    return message.c_str();
}

string Structure::label() const {
    return "S" + to_string(id);
}

ColonyState::ColonyState(const string& colony_name, const string& world) {
    const PlanetSpec& start = PLANETS.at(world);
    name = colony_name;
    planet = world;
    credits = start.credits;
    alloy = start.alloy;
    food = start.food;
    research = start.research;
    pop = start.pop;
    morale = start.morale;
}

i64 engine::structure_output(const string& kind, int level, const string& planet) {
    if (kind == "hab") {
        return static_cast<i64>(8 * level);
    }
    if (kind == "lab") {
        return static_cast<i64>(level + 2 + (planet == "europa" ? 1 : 0));
    }
    if (kind == "extractor") {
        return static_cast<i64>(2 * level + 3 + (planet == "mars" ? 1 : 0));
    }
    return static_cast<i64>(level + 4);
}
