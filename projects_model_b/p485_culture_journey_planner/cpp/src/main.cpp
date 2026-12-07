#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {
int runCli() {
    Registry registry;
    Journal journal;
    jrnSeed(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(), ::toupper);
        vector<string> args(tokens.begin() + 1, tokens.end());
        bool stop = false;
        Response response;
        if (command == "EXIT" || command == "QUIT") {
            stop = true;
        } else if (command == "REGISTER") {
            response = opsRegister(args, registry, journal);
        } else if (command == "UPDATE") {
            response = opsUpdate(args, registry, journal);
        } else if (command == "REMOVE") {
            response = opsRemove(args, registry, journal);
        } else if (command == "ROLLBACK") {
            response = opsRollback(args, registry, journal);
        } else if (command == "FILTER") {
            FilterOptions options;
            if (!srchParse(args, options)) {
                response = Response{Status::BadFilter, {"ERR BAD_FILTER"}};
            } else {
                response = Response{Status::Ok, srchFilter(regItems(registry), options)};
            }
        } else if (command == "LEADERBOARD") {
            i64 count = 5;
            if (args.size() > 1 || (!args.empty() && !parseInteger(args[0], 1, 50, count))) {
                response = Response{Status::BadArg, {"ERR BAD_ARG"}};
            } else {
                response = Response{Status::Ok, srchLeaderboard(regItems(registry), count)};
            }
        } else if (command == "REPORT") {
            if (!args.empty()) {
                response = Response{Status::BadArg, {"ERR BAD_ARG"}};
            } else {
                response = Response{Status::Ok, metReport(regItems(registry))};
            }
        } else if (command == "INSPECT") {
            const Site *site = args.size() == 1 ? regFind(registry, args[0]) : nullptr;
            if (site == nullptr) {
                response = Response{args.size() == 1 ? Status::NotFound : Status::BadArg,
                                    {"ERR " + string(args.size() == 1 ? "NOT_FOUND" : "BAD_ARG")}};
            } else {
                response = Response{Status::Ok, {canonicalSite(*site)}};
            }
        } else {
            response = Response{Status::Unknown, {"ERR UNKNOWN"}};
        }
        for (const string &out : response.lines) {
            cout << out << '\n';
        }
        if (stop) break;
    }
    return 0;
}
}
int main() {
    return engine::runCli();
}
