#include "app.hpp"
#include <iostream>

static CommandResult failure(const std::string &error) {
    CommandResult result;
    result.error = error;
    return result;
}

static CommandResult success(std::vector<std::string> lines) {
    CommandResult result;
    result.lines = lines;
    return result;
}

static CommandResult handleEx(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return failure("SYNTAX");
    }
    if (tokens[1] == "ADD") {
        Exercise values;
        std::string error;
        if (!parseExercise(tokens, 2, values, error)) {
            return failure(error);
        }
        std::string err = addExercise(app, values);
        return err.empty() ? success({"OK EX ADD " + values.id}) : failure(err);
    }
    if (tokens[1] == "UPD") {
        if (tokens.size() != 6 || !validId(tokens[2])) {
            return failure("SYNTAX");
        }
        int minutes = 0;
        int intensity = 0;
        int calories = 0;
        if (!parseInteger(tokens[3], minutes) || !parseInteger(tokens[4], intensity) ||
            !parseInteger(tokens[5], calories)) {
            return failure("BAD_RANGE");
        }
        if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 || calories < 0 || calories > 5000) {
            return failure("BAD_RANGE");
        }
        std::string err = updateExercise(app, tokens[2], minutes, intensity, calories);
        return err.empty() ? success({"OK EX UPD " + tokens[2]}) : failure(err);
    }
    if (tokens[1] == "DEL") {
        if (tokens.size() != 3 || !validId(tokens[2])) {
            return failure("SYNTAX");
        }
        std::string err = deleteExercise(app, tokens[2]);
        return err.empty() ? success({"OK EX DEL " + tokens[2]}) : failure(err);
    }
    if (tokens[1] == "LIST") {
        if (tokens.size() > 3) {
            return failure("SYNTAX");
        }
        bool hasCategory = tokens.size() == 3;
        if (hasCategory && tokens[2] != "strength" && tokens[2] != "cardio" && tokens[2] != "mobility") {
            return failure("BAD_CATEGORY");
        }
        return success(exerciseLines(app, hasCategory, hasCategory ? tokens[2] : ""));
    }
    return failure("SYNTAX");
}

static CommandResult handleUser(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return failure("SYNTAX");
    }
    if (tokens[1] == "SET") {
        User values;
        std::string error;
        if (!parseProfile(tokens, 2, values, error)) {
            return failure(error);
        }
        std::string err = setProfile(app, values);
        return err.empty() ? success({"OK USER SET " + values.id}) : failure(err);
    }
    if (tokens[1] == "SHOW") {
        if (tokens.size() != 3 || !validId(tokens[2])) {
            return failure("SYNTAX");
        }
        User *user = findUser(app, tokens[2]);
        if (user == nullptr) {
            return failure("USER_NOT_FOUND");
        }
        return success({profileLine(*user)});
    }
    return failure("SYNTAX");
}

static CommandResult handleGen(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3 || !validId(tokens[1]) || !validId(tokens[2])) {
        return failure("SYNTAX");
    }
    Plan plan;
    std::string err = generatePlan(app, tokens[1], tokens[2], plan);
    return err.empty() ? success(planLines(plan)) : failure(err);
}

static CommandResult handleLog(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4 || !validId(tokens[1]) || !validId(tokens[2])) {
        return failure("SYNTAX");
    }
    int minutes = 0;
    if (!parseInteger(tokens[3], minutes) || minutes < 1 || minutes > 600) {
        return failure("BAD_RANGE");
    }
    int earned = 0;
    std::string err = logPlan(app, tokens[1], tokens[2], minutes, earned);
    if (!err.empty()) {
        return failure(err);
    }
    return success({"LOG " + tokens[2] + " " + std::to_string(minutes) + " " + std::to_string(earned)});
}

static CommandResult handleTop(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return failure("SYNTAX");
    }
    int count = 0;
    if (!parseInteger(tokens[1], count) || count < 1 || count > 50) {
        return failure("BAD_RANGE");
    }
    bool hasCategory = tokens.size() == 3;
    if (hasCategory && tokens[2] != "strength" && tokens[2] != "cardio" && tokens[2] != "mobility") {
        return failure("BAD_CATEGORY");
    }
    return success(topLines(topExercises(app, count, hasCategory, hasCategory ? tokens[2] : "")));
}

static CommandResult handleStats(App &app, const std::vector<std::string> &tokens) {
    if (tokens.size() == 1) {
        return success({globalStats(app)});
    }
    if (tokens.size() == 2 && validId(tokens[1])) {
        std::string line;
        if (!userStats(app, tokens[1], line)) {
            return failure("USER_NOT_FOUND");
        }
        return success({line});
    }
    return failure("SYNTAX");
}

static CommandResult dispatch(App &app, const std::vector<std::string> &tokens) {
    if (tokens[0] == "EX") {
        return handleEx(app, tokens);
    }
    if (tokens[0] == "USER") {
        return handleUser(app, tokens);
    }
    if (tokens[0] == "GEN") {
        return handleGen(app, tokens);
    }
    if (tokens[0] == "LOG") {
        return handleLog(app, tokens);
    }
    if (tokens[0] == "TOP") {
        return handleTop(app, tokens);
    }
    if (tokens[0] == "STATS") {
        return handleStats(app, tokens);
    }
    if (tokens[0] == "UNDO") {
        if (tokens.size() != 1) {
            return failure("SYNTAX");
        }
        std::string kind;
        std::string id;
        std::string err = undo(app, kind, id);
        return err.empty() ? success({"OK UNDO " + kind + " " + id}) : failure(err);
    }
    return failure("SYNTAX");
}

int main() {
    App app = makeApp();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!splitLine(line, tokens)) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        CommandResult result = dispatch(app, tokens);
        if (!result.error.empty()) {
            std::cout << "ERR " << result.error << "\n";
        } else {
            for (const std::string &out : result.lines) {
                std::cout << out << "\n";
            }
        }
    }
    return 0;
}
