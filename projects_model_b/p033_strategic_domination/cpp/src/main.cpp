#include "common.hpp"
using namespace std;
using namespace engine;
namespace {
vector<string> dispatch(Engine &engine, const string &verb, const map<string, string> &pairs) {
    if (verb == "INIT") return {engine.init(pairs)};
    if (verb == "REGISTER") return {engine.registerTerritory(pairs)};
    if (verb == "UPDATE") return {engine.update(pairs)};
    if (verb == "ADVANCE") return {engine.advance(pairs)};
    if (verb == "REMOVE") return {engine.remove(pairs)};
    if (verb == "ROLLBACK") return {engine.rollback(pairs)};
    if (verb != "REPORT") throw ProtocolError(StatusCode::Cmd);
    if (!pairs.count("scope")) throw ProtocolError(StatusCode::BadArg);
    map<string, string> rest = pairs;
    rest.erase("scope");
    const string scope = pairs.at("scope");
    if (scope == "state" && rest.empty()) {
        return {"STATE name=" + engine.campaignName() + " round=" + to_string(engine.round()) + " count=" + to_string(engine.registry().count()) + " history=" + to_string(engine.historySize())};
    }
    if (scope == "inspect") {
        if (rest.size() != 1 || !rest.count("id")) throw ProtocolError(StatusCode::BadArg);
        const Territory *item = engine.registry().get(rest.at("id"));
        if (!item) throw ProtocolError(StatusCode::NotFound);
        return {renderTerritory(*item)};
    }
    if (scope == "filter") {
        auto rows = filterRows(engine.registry().all(), rest);
        vector<string> lines = {"FILTER count=" + to_string(rows.size())};
        for (const Territory *item : rows) lines.push_back(renderRow(*item));
        return lines;
    }
    if (scope == "rank") {
        auto rows = rankRows(engine.registry().all(), rest);
        vector<string> lines = {"RANK count=" + to_string(rows.size())};
        int position = 1;
        for (const Territory *item : rows) lines.push_back(renderRank(position++, *item));
        return lines;
    }
    if (scope == "stats" && rest.empty()) return {statsLine(engine.registry().all())};
    throw ProtocolError(StatusCode::BadArg);
}
} // namespace
int main() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        if (trim(raw).empty()) continue;
        try {
            ParsedLine parsed = parseLine(raw);
            if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
                if (!parsed.pairs.empty()) throw ProtocolError(StatusCode::BadArg);
                break;
            }
            for (const string &line : dispatch(engine, parsed.verb, parsed.pairs)) cout << line << '\n';
        } catch (const ProtocolError &error) {
            cout << "ERR " << codeName(error.code) << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
