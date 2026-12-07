#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::opsRegister(Registry &registry, const vector<string> &args) {
    KeyValues kv;
    lexParseKv(args, {"id", "from", "to", "distance", "base", "lanes"}, kv);
    string id = lexDecodeId(lexGet(kv, "id"));
    string from = lexDecodeId(lexGet(kv, "from"));
    string to = lexDecodeId(lexGet(kv, "to"));
    i64 distance = lexDecodeInt(lexGet(kv, "distance"), 1, 1000000000LL);
    i64 base = lexDecodeInt(lexGet(kv, "base"), 1, 1000000LL);
    i64 lanes = lexDecodeInt(lexGet(kv, "lanes"), 1, 20);
    registry.add(domBuild(id, from, to, distance, base, lanes));
    return {"OK REGISTER id=" + id};
}

vector<string> engine::opsUpdate(Registry &registry, const vector<string> &args) {
    KeyValues kv;
    lexParseKv(args, {"id", "flow", "accidents", "closed"}, kv);
    Road &road = registry.get(lexDecodeId(lexGet(kv, "id")));
    i64 flow = lexDecodeInt(lexGet(kv, "flow"), 0, 1000000000LL);
    i64 accidents = lexDecodeInt(lexGet(kv, "accidents"), 0, 100);
    i64 closed = lexDecodeInt(lexGet(kv, "closed"), 0, 1);
    road.flow = flow;
    road.accidents = accidents;
    road.closed = closed != 0;
    ostringstream out;
    out << "OK UPDATE id=" << road.id << " congestion_bps=" << domCongestion(road)
        << " minutes=" << domMinutes(road) << " alert=" << domAlert(road);
    return {out.str()};
}

vector<string> engine::opsRemove(Registry &registry, const vector<string> &args) {
    if (args.size() != 1) throw runtime_error("SYNTAX");
    string id = lexDecodeId(args[0]);
    registry.remove(id);
    return {"OK REMOVE id=" + id};
}

i64 engine::opsEdgeCost(const Road &road, Mode mode) {
    if (mode == Mode::Shortest) return road.distance;
    if (mode == Mode::Balanced) return road.distance / 10 + domMinutes(road) * 3;
    return domMinutes(road);
}

vector<string> engine::opsRoute(Registry &registry, const vector<string> &args) {
    KeyValues kv;
    lexParseKv(args, {"from", "to", "mode"}, kv);
    string start = lexDecodeId(lexGet(kv, "from"));
    string goal = lexDecodeId(lexGet(kv, "to"));
    Mode mode = lexDecodeMode(lexGet(kv, "mode"));
    if (start == goal) {
        return {"OK ROUTE mode=" + modeName(mode) + " cost=0 distance=0 minutes=0 roads=-"};
    }
    using State = tuple<i64, i64, i64, string, string>;
    set<State> frontier;
    map<string, State> best;
    set<string> settled;
    State initial{0, 0, 0, "", start};
    frontier.insert(initial);
    best[start] = initial;
    while (!frontier.empty()) {
        State current = *frontier.begin();
        frontier.erase(frontier.begin());
        string node = get<4>(current);
        if (settled.count(node)) continue;
        settled.insert(node);
        if (node == goal) {
            ostringstream out;
            out << "OK ROUTE mode=" << modeName(mode) << " cost=" << get<0>(current)
                << " distance=" << get<1>(current) << " minutes=" << get<2>(current)
                << " roads=" << (get<3>(current).empty() ? "-" : get<3>(current));
            return {out.str()};
        }
        for (const auto &entry : registry.all()) {
            const Road &road = entry.second;
            if (road.closed || road.source != node) continue;
            string path = get<3>(current).empty() ? road.id : get<3>(current) + "|" + road.id;
            State candidate{get<0>(current) + opsEdgeCost(road, mode),
                            get<1>(current) + road.distance,
                            get<2>(current) + domMinutes(road), path, road.target};
            if (!settled.count(road.target) &&
                (best.count(road.target) == 0 || candidate < best[road.target])) {
                best[road.target] = candidate;
                frontier.insert(candidate);
            }
        }
    }
    throw runtime_error("NO_ROUTE");
}
