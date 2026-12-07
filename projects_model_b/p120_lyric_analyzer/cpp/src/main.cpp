#include "common.hpp"
namespace engine {
using namespace std;

DispatchResult dispatch(const string& verb, const FieldMap& fields, Operations& operations,
                        Searcher& searcher, const Registry& registry) {
    DispatchResult result;
    if (verb == "EXIT" || verb == "QUIT") {
        if (!fields.values.empty()) throw Error(Status::BadArg);
        result.stop = true;
        return result;
    }
    if (verb == "REGISTER") {
        result.lines = operations.registerSong(fields);
        return result;
    }
    if (verb == "UPDATE") {
        result.lines = operations.update(fields);
        return result;
    }
    if (verb == "REMOVE") {
        result.lines = operations.remove(fields);
        return result;
    }
    if (verb == "ROLLBACK") {
        result.lines = operations.rollback(fields);
        return result;
    }
    if (verb == "ANALYZE") {
        rejectUnknown(fields, {"id"});
        string sid = textArg(fields, "id", true, 20);
        const Song* song = registry.get(sid);
        if (song == nullptr) throw Error(Status::NotFound);
        result.lines = renderAnalysis(*song, calculateSong(*song));
        return result;
    }
    if (verb == "FILTER") {
        result.lines = searcher.filter(fields);
        return result;
    }
    if (verb == "LEADERBOARD") {
        result.lines = searcher.leaderboard(fields);
        return result;
    }
    throw Error(Status::Unknown);
}

int run(istream& input) {
    Registry registry;
    Journal journal;
    Operations operations(registry, journal);
    Searcher searcher(registry);
    string line;
    while (getline(input, line)) {
        try {
            bool present = false;
            string verb;
            FieldMap fields = parseFields(line, verb, present);
            if (!present) continue;
            DispatchResult result = dispatch(verb, fields, operations, searcher, registry);
            for (const string& output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const Error& error) {
            cout << "ERR " << errorCode(error.code) << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

} // namespace engine

int main() {
    return engine::run(std::cin);
}
