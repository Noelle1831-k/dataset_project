#include "app.hpp"

static bool readRange(const std::string &text, int low, int high, int &value, std::string &error) {
    int parsed = 0;
    if (!parseIntStrict(text, parsed)) {
        error = "ARG";
        return false;
    }
    if (parsed < low || parsed > high) {
        error = "RANGE";
        return false;
    }
    value = parsed;
    return true;
}

static std::vector<std::string> handleInit(World &world, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!expectTokens(tokens, 4, 4)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int level = 0;
    int maxHp = 0;
    int energy = 0;
    std::string error;
    if (!readRange(tokens[1], 1, 5, level, error)) {
        out.push_back("ERR " + error);
        return out;
    }
    if (!readRange(tokens[2], 50, 200, maxHp, error)) {
        out.push_back("ERR " + error);
        return out;
    }
    if (!readRange(tokens[3], 0, 120, energy, error)) {
        out.push_back("ERR " + error);
        return out;
    }
    resetWorld(world, level, maxHp, energy);
    out.push_back("OK " + std::to_string(level) + " " + std::to_string(maxHp) + " " +
                  std::to_string(energy));
    return out;
}

static std::vector<std::string> handleQuery(World &world, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!expectTokens(tokens, 2, 3)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string mode = tokens[1];
    for (size_t i = 0; i < mode.size(); i += 1) {
        mode[i] = static_cast<char>(std::tolower(mode[i]));
    }
    int intArg = 0;
    std::string textArg = "";
    if (mode == "all" || mode == "alive") {
        if (tokens.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
    } else if (mode == "tier") {
        if (tokens.size() != 3) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        std::string error;
        if (!readRange(tokens[2], 1, 3, intArg, error)) {
            out.push_back("ERR " + error);
            return out;
        }
    } else if (mode == "hp") {
        if (tokens.size() != 3) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        std::string error;
        if (!readRange(tokens[2], 0, 500, intArg, error)) {
            out.push_back("ERR " + error);
            return out;
        }
    } else if (mode == "name") {
        if (tokens.size() != 3 || !isIdentifier(tokens[2])) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        textArg = tokens[2];
    } else {
        out.push_back("ERR SYNTAX");
        return out;
    }
    return runQuery(world, mode, textArg, intArg);
}

std::vector<std::string> dispatch(World &world, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    std::string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        cmd[i] = static_cast<char>(std::toupper(cmd[i]));
    }
    if (cmd == "INIT") {
        return handleInit(world, tokens);
    }
    if (!world.initialized) {
        out.push_back("ERR STATE");
        return out;
    }
    if (cmd == "SPAWN") {
        if (!expectTokens(tokens, 6, 6)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        if (!isIdentifier(tokens[1]) || !isName(tokens[2])) {
            out.push_back("ERR ARG");
            return out;
        }
        int hp = 0;
        int atk = 0;
        int tier = 0;
        std::string error;
        if (!readRange(tokens[3], 1, 500, hp, error) ||
            !readRange(tokens[4], 1, 80, atk, error) ||
            !readRange(tokens[5], 1, 3, tier, error)) {
            out.push_back("ERR " + error);
            return out;
        }
        std::string line;
        if (!spawn(world, tokens[1], tokens[2], hp, atk, tier, error, line)) {
            out.push_back("ERR " + error);
            return out;
        }
        out.push_back(line);
        return out;
    }
    if (cmd == "STRIKE") {
        if (!expectTokens(tokens, 3, 3)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int combo = 0;
        std::string error;
        if (!readRange(tokens[2], 1, 8, combo, error)) {
            out.push_back("ERR " + error);
            return out;
        }
        std::string line;
        if (!strike(world, tokens[1], combo, error, line)) {
            out.push_back("ERR " + error);
            return out;
        }
        out.push_back(line);
        return out;
    }
    if (cmd == "GUARD") {
        if (!expectTokens(tokens, 3, 3)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int shield = 0;
        std::string error;
        if (!readRange(tokens[2], 0, 40, shield, error)) {
            out.push_back("ERR " + error);
            return out;
        }
        std::string line;
        if (!guardMove(world, tokens[1], shield, error, line)) {
            out.push_back("ERR " + error);
            return out;
        }
        out.push_back(line);
        return out;
    }
    if (cmd == "SPECIAL") {
        if (!expectTokens(tokens, 3, 3)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        std::string kind = tokens[2];
        for (size_t i = 0; i < kind.size(); i += 1) {
            kind[i] = static_cast<char>(std::tolower(kind[i]));
        }
        if (kind != "flurry" && kind != "heavy" && kind != "sweep") {
            out.push_back("ERR ARG");
            return out;
        }
        std::string error;
        std::string line;
        if (!special(world, tokens[1], kind, error, line)) {
            out.push_back("ERR " + error);
            return out;
        }
        out.push_back(line);
        return out;
    }
    if (cmd == "UNDO") {
        if (!expectTokens(tokens, 2, 2)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int count = 0;
        std::string error;
        if (!readRange(tokens[1], 1, 64, count, error)) {
            out.push_back("ERR " + error);
            return out;
        }
        int applied = undo(world, count);
        if (applied == 0) {
            out.push_back("ERR NOUNDO");
            return out;
        }
        out.push_back("UNDO " + std::to_string(applied) + " " + std::to_string(world.score));
        return out;
    }
    if (cmd == "QUERY") {
        return handleQuery(world, tokens);
    }
    if (cmd == "RANK") {
        if (!expectTokens(tokens, 2, 2)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int k = 0;
        std::string error;
        if (!readRange(tokens[1], 1, 48, k, error)) {
            out.push_back("ERR " + error);
            return out;
        }
        return rank(world, k);
    }
    if (cmd == "STATS") {
        if (!expectTokens(tokens, 1, 1)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return buildStats(world);
    }
    out.push_back("ERR SYNTAX");
    return out;
}

int main() {
    World world = newWorld();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        std::string cmd = tokens[0];
        for (size_t i = 0; i < cmd.size(); i += 1) {
            cmd[i] = static_cast<char>(std::toupper(cmd[i]));
        }
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatch(world, tokens);
        for (size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}
