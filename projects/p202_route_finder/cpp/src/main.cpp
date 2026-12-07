#include "app.hpp"
#include <exception>
#include <iostream>
#include <sstream>

using namespace std;

string execute(Store &store, vector<HistoryEntry> &history, const vector<string> &tokens) {
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    try {
        if (command == "ADD_ROAD") {
            Road road = parse_add(args);
            string error = add_road(store, history, road);
            return error.empty() ? "OK ADD " + road.id : "ERR " + error;
        }
        if (command == "UPDATE_ROAD") {
            Road update = parse_update(args);
            string error = update_road(store, history, update);
            return error.empty() ? "OK UPDATE " + update.id : "ERR " + error;
        }
        if (command == "DELETE_ROAD") {
            string id = parse_delete(args);
            string error = delete_road(store, history, id);
            return error.empty() ? "OK DELETE " + id : "ERR " + error;
        }
        if (command == "ROUTE") {
            RouteArgs request = parse_route(args);
            PathResult result = shortest_path(store, request.src, request.dst);
            if (!result.ok) {
                return "ERR " + result.error;
            }
            string output = "ROUTE " + to_string(result.cost) + " " +
                to_string(result.hops);
            for (int node : result.path) {
                output += " " + to_string(node);
            }
            return output;
        }
        if (command == "RANK") {
            RankArgs request = parse_rank(args);
            vector<RankRow> rows = rank_roads(store, request.limit,
                request.min_quality, request.max_traffic);
            string output = "RANK " + to_string(rows.size());
            for (const RankRow &row : rows) {
                output += "\n" + to_string(row.position) + " " + row.road.id + " " +
                    to_string(row.road_score) + " " + to_string(row.road.distance) + " " +
                    to_string(row.road.traffic) + " " + to_string(row.road.quality);
            }
            return output;
        }
        if (command == "STATS") {
            if (!args.empty()) {
                throw ParseError{"BAD_ARGS"};
            }
            Stats stats = network_stats(store);
            return "STATS roads=" + to_string(stats.roads) + " nodes=" +
                to_string(stats.nodes) + " total_distance=" + to_string(stats.total) +
                " avg_distance=" + to_string(stats.average) + " min_distance=" +
                to_string(stats.minimum) + " max_distance=" + to_string(stats.maximum) +
                " incidents=" + to_string(stats.incidents) + " components=" +
                to_string(stats.components);
        }
        if (command == "UNDO") {
            if (!args.empty()) {
                throw ParseError{"BAD_ARGS"};
            }
            string action;
            string id;
            if (!undo(store, history, action, id)) {
                return "ERR EMPTY";
            }
            return "UNDO " + action + " " + id;
        }
    } catch (const ParseError &error) {
        return "ERR " + error.code;
    } catch (const exception &) {
        return "ERR UNKNOWN";
    }
    return "ERR UNKNOWN";
}

int main() {
    Store store;
    vector<HistoryEntry> history;
    string line;
    while (getline(cin, line)) {
        istringstream stream(line);
        vector<string> tokens;
        string token;
        while (stream >> token) {
            tokens.push_back(token);
        }
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        cout << execute(store, history, tokens) << '\n';
    }
    return 0;
}
