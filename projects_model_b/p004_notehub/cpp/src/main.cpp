#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Reply dispatch(const string &command, const Request &request,
               OperationEngine &engine, Registry &registry) {
    if (command == "REGISTER") return engine.registerNote(request);
    if (command == "UPDATE") return engine.updateNote(request);
    if (command == "REMOVE") return engine.removeNote(request);
    if (command == "ROLLBACK") return engine.rollback(request);
    if (command == "FILTER") return applyFilter(registry, request);
    if (command == "LEADERBOARD") return leaderboard(registry, request);
    if (command == "REPORT") return buildReport(registry, request);
    return failureReply(Status::Unknown);
}
}  // namespace

int main() {
    Registry registry;
    Journal journal(64);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        Request request;
        Status status = Status::Ok;
        if (!parseLine(line, request, status)) {
            cout << "ERR " << statusCode(status) << '\n';
            continue;
        }
        if (request.command == "EXIT" || request.command == "QUIT") break;
        Reply reply = dispatch(request.command, request, engine, registry);
        if (reply.ok) {
            for (const string &output : reply.lines) cout << output << '\n';
        } else {
            cout << "ERR " << statusCode(reply.status) << '\n';
        }
    }
    return 0;
}
