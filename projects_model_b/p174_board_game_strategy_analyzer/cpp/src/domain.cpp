#include "common.hpp"
using namespace std;
namespace engine {
const vector<string>& knownArchetypes() {
    static const vector<string> values{"AGGRO", "CONTROL", "ECON", "TEMPO"};
    return values;
}
bool isArchetype(const string& text) {
    const auto& values = knownArchetypes();
    return find(values.begin(), values.end(), text) != values.end();
}
string normalizeArchetype(const string& text) {
    string upper = text;
    transform(upper.begin(), upper.end(), upper.begin(), [](unsigned char c) { return toupper(c); });
    return isArchetype(upper) ? upper : string();
}
i64 rateBps(i64 games, i64 wins) {
    if (games == 0) return 0;
    return (wins * 10000) / games;
}
Strategy makeStrategy(const string& sid, const string& name, const string& archetype,
                      i64 games, i64 wins) {
    if (sid.empty() || name.empty()) throw EngineError("ERR ARG");
    if (!isArchetype(archetype)) throw EngineError("ERR DOMAIN");
    if (games < 0 || wins < 0 || wins > games) throw EngineError("ERR DOMAIN");
    Strategy item;
    item.id = sid;
    item.name = name;
    item.archetype = archetype;
    item.games = games;
    item.wins = wins;
    item.rate = rateBps(games, wins);
    return item;
}
pair<i64, i64> applyDelta(i64 games, i64 wins, i64 dg, i64 dw) {
    i64 nextGames = games + dg;
    i64 nextWins = wins + dw;
    if (nextGames < 0 || nextWins < 0 || nextWins > nextGames) throw EngineError("ERR DOMAIN");
    return {nextGames, nextWins};
}
string publicRow(const Strategy& item) {
    ostringstream out;
    out << item.id << " name=" << item.name << " archetype=" << item.archetype
        << " games=" << item.games << " wins=" << item.wins << " rate=" << item.rate;
    return out.str();
}
}
