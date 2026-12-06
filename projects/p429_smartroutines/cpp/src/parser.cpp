#include "app.hpp"
#include <cctype>
#include <climits>

App makeApp() {
    App app;
    return app;
}

bool splitLine(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return !tokens.empty();
}

bool parseInteger(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = text[0] == '-' ? 1 : 0;
    if (index == text.size()) {
        return false;
    }
    for (std::size_t i = index; i < text.size(); i += 1) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    long long number = 0;
    for (std::size_t i = index; i < text.size(); i += 1) {
        number = number * 10 + (text[i] - '0');
        if (number > 2000000000LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        number = -number;
    }
    if (number < INT_MIN || number > INT_MAX) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parseExercise(const std::vector<std::string> &tokens, int start, Exercise &out, std::string &error) {
    if (static_cast<int>(tokens.size()) - start != 7) {
        error = "SYNTAX";
        return false;
    }
    std::string name = tokens[start + 1];
    if (!validId(tokens[start]) || !validId(name)) {
        error = "BAD_ID";
        return false;
    }
    std::string category = tokens[start + 2];
    if (category != "strength" && category != "cardio" && category != "mobility") {
        error = "BAD_CATEGORY";
        return false;
    }
    std::string equipment = tokens[start + 5];
    if (equipment != "none" && equipment != "home" && equipment != "gym") {
        error = "BAD_EQUIPMENT";
        return false;
    }
    int minutes = 0;
    int intensity = 0;
    int calories = 0;
    if (!parseInteger(tokens[start + 3], minutes) || !parseInteger(tokens[start + 4], intensity) ||
        !parseInteger(tokens[start + 6], calories)) {
        error = "BAD_RANGE";
        return false;
    }
    if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 || calories < 0 || calories > 5000) {
        error = "BAD_RANGE";
        return false;
    }
    out.id = tokens[start];
    out.name = name;
    out.category = category;
    out.equipment = equipment;
    out.minutes = minutes;
    out.intensity = intensity;
    out.calories = calories;
    out.popularity = 0;
    return true;
}

bool parseProfile(const std::vector<std::string> &tokens, int start, User &out, std::string &error) {
    if (static_cast<int>(tokens.size()) - start != 5) {
        error = "SYNTAX";
        return false;
    }
    if (!validId(tokens[start])) {
        error = "BAD_ID";
        return false;
    }
    std::string goal = tokens[start + 2];
    if (goal != "strength" && goal != "cardio" && goal != "weight" && goal != "flex") {
        error = "BAD_CATEGORY";
        return false;
    }
    std::string equipment = tokens[start + 4];
    if (equipment != "none" && equipment != "home" && equipment != "gym") {
        error = "BAD_EQUIPMENT";
        return false;
    }
    int level = 0;
    int maximum = 0;
    if (!parseInteger(tokens[start + 1], level) || !parseInteger(tokens[start + 3], maximum)) {
        error = "BAD_RANGE";
        return false;
    }
    if (level < 1 || level > 5 || maximum < 5 || maximum > 600) {
        error = "BAD_RANGE";
        return false;
    }
    out.id = tokens[start];
    out.level = level;
    out.goal = goal;
    out.maxMinutes = maximum;
    out.equipment = equipment;
    return true;
}

int equipmentTier(const std::string &name) {
    if (name == "none") {
        return 0;
    }
    if (name == "home") {
        return 1;
    }
    return name == "gym" ? 2 : -1;
}

int goalBonus(const std::string &goal, const std::string &category) {
    if (goal == "strength") {
        return category == "strength" ? 120 : (category == "cardio" ? 20 : 30);
    }
    if (goal == "cardio") {
        return category == "cardio" ? 120 : (category == "strength" ? 40 : 20);
    }
    if (goal == "weight") {
        return category == "mobility" ? 20 : 75;
    }
    return category == "mobility" ? 120 : (category == "cardio" ? 30 : 20);
}
