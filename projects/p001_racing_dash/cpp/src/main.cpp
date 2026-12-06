#include "app.hpp"

#include <iostream>

namespace {

std::string cmdUndo(World &world, const std::vector<std::string> &args) {
    needArgs(args, 0);
    return "OK UNDO " + undo(world);
}

std::string upperName(const std::string &token) {
    std::string name = token;
    for (std::size_t i = 0; i < name.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(name[i]);
        name[i] = static_cast<char>(std::toupper(ch));
    }
    return name;
}

std::string dispatch(World &world, const std::string &name,
                     const std::vector<std::string> &args) {
    if (name == "INIT") {
        return cmdInit(world, args);
    }
    if (name == "ADD_CAR") {
        return cmdAddCar(world, args);
    }
    if (name == "STEP") {
        return cmdStep(world, args);
    }
    if (name == "TRAFFIC") {
        return cmdTraffic(world, args);
    }
    if (name == "BOOST") {
        return cmdBoost(world, args);
    }
    if (name == "UNDO") {
        return cmdUndo(world, args);
    }
    if (name == "STANDINGS") {
        return cmdStandings(world, args);
    }
    if (name == "STATE") {
        return cmdState(world, args);
    }
    if (name == "STATS") {
        return cmdStats(world, args);
    }
    return "ERR UNKNOWN";
}

}  // namespace

int main() {
    World world;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> args = tokenize(line);
        if (args.empty()) {
            continue;
        }
        std::string name = upperName(args[0]);
        if (name == "QUIT") {
            break;
        }
        std::vector<std::string> tail;
        for (std::size_t i = 1; i < args.size(); i += 1) {
            tail.push_back(args[i]);
        }
        try {
            std::string out = dispatch(world, name, tail);
            if (!out.empty()) {
                std::cout << out << "\n";
            }
        } catch (const DashError &err) {
            std::cout << err.code << "\n";
        } catch (...) {
            std::cout << "ERR UNKNOWN\n";
        }
    }
    return 0;
}
