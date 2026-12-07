#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::handleFilter(Registry &reg, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return errLine(ErrCode::BadSyntax);
    }
    i64 minTop = 0;
    i64 minGrip = 0;
    if (!decodeBounded(tokens[1], 0, 400, minTop) || !decodeBounded(tokens[2], 0, 100, minGrip)) {
        return errLine(ErrCode::BadArg);
    }
    return renderFilter(reg.allCars(), minTop, minGrip);
}

vector<string> engine::handleBoard(Registry &reg, const vector<string> &tokens) {
    if (tokens.size() != 2 && tokens.size() != 3) {
        return errLine(ErrCode::BadSyntax);
    }
    Race *race = reg.getRace(tokens[1]);
    if (race == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    i64 limit = -1;
    if (tokens.size() == 3) {
        if (!decodeBounded(tokens[2], 1, 64, limit)) {
            return errLine(ErrCode::BadArg);
        }
    }
    return renderBoard(race, limit);
}

vector<string> engine::handleStats(Registry &reg, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return errLine(ErrCode::BadSyntax);
    }
    return renderStats(reg.getRace(tokens[1]));
}

vector<string> engine::dispatch(Registry &reg, Journal &jrn, const vector<string> &tokens) {
    string verb = tokens[0];
    for (char &ch : verb) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (verb == "REGISTER") {
        return opRegister(reg, tokens);
    }
    if (verb == "RACE") {
        return opRace(reg, tokens);
    }
    if (verb == "SHIFT") {
        return opShift(reg, jrn, tokens);
    }
    if (verb == "ROLLBACK") {
        return opRollback(reg, jrn, tokens);
    }
    if (verb == "FILTER") {
        return handleFilter(reg, tokens);
    }
    if (verb == "LEADERBOARD") {
        return handleBoard(reg, tokens);
    }
    if (verb == "STATS") {
        return handleStats(reg, tokens);
    }
    return errLine(ErrCode::BadSyntax);
}

int engine::run(std::istream &in, std::ostream &out) {
    Registry reg;
    Journal jrn;
    string line;
    while (std::getline(in, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string verb = tokens[0];
        for (char &ch : verb) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        if (verb == "EXIT" || verb == "QUIT" || verb == "EOF") {
            break;
        }
        vector<string> reply = dispatch(reg, jrn, tokens);
        for (const string &entry : reply) {
            out << entry << '\n';
        }
    }
    out.flush();
    return 0;
}

int main() {
    return engine::run(std::cin, std::cout);
}
