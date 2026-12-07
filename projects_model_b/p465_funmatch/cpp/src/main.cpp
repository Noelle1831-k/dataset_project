#include "common.hpp"

namespace engine {

using namespace std;

namespace {

string dispatch(const ParsedLine &line, OperationEngine &engine,
                Registry &repository, Journal &journal,
                SearchService &search) {
    if (line.command == "REGISTER") {
        return engine.registerPlayer(line.fields);
    }
    if (line.command == "UPDATE") {
        return engine.update(line.fields);
    }
    if (line.command == "REMOVE") {
        return engine.remove(line.fields);
    }
    if (line.command == "PLAY") {
        return engine.play(line.fields);
    }
    if (line.command == "ROLLBACK") {
        return journal.handle(line.fields, repository);
    }
    if (line.command == "FILTER") {
        return search.handleFilter(line.fields);
    }
    if (line.command == "LEADERBOARD") {
        return search.handleLeaderboard(line.fields);
    }
    throw ProtocolError("SYNTAX");
}

} // namespace

int run(istream &input) {
    Registry repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    SearchService search(repository);
    string raw;
    while (getline(input, raw)) {
        try {
            ParsedLine line;
            if (!tokenizeLine(raw, line)) {
                continue;
            }
            if (line.command == "EXIT" || line.command == "QUIT") {
                if (!line.fields.empty()) {
                    throw ProtocolError("ARG");
                }
                break;
            }
            const string output =
                dispatch(line, engine, repository, journal, search);
            if (!output.empty()) {
                cout << output << "\n";
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code() << "\n";
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}

} // namespace engine

int main() {
    return engine::run(std::cin);
}
