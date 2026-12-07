#include "app.hpp"

using namespace std;

CommandResult addRoute(RouteStore &store, History &history,
                       const vector<string> &args)
{
    Route record;
    string error;
    if (!parseRouteArgs(args, record, error)) {
        return CommandResult{false, "ERR " + error};
    }
    if (store.has(record.id)) {
        return CommandResult{false, "ERR DUP"};
    }
    history.remember("ADD " + record.id, store);
    store.put(record);
    long long score = computeScore(record);
    return CommandResult{true, "OK ADD " + record.id + " " + to_string(score)};
}

CommandResult updateRoute(RouteStore &store, History &history,
                          const vector<string> &args)
{
    if (args.size() != 3) {
        return CommandResult{false, "ERR SYNTAX"};
    }
    if (!validToken(args[0])) {
        return CommandResult{false, "ERR ARG"};
    }
    Route *route = store.get(args[0]);
    if (route == nullptr) {
        return CommandResult{false, "ERR NOTFOUND"};
    }
    string field = fieldName(args[1]);
    if (field.empty()) {
        return CommandResult{false, "ERR ARG"};
    }
    string normalized = args[2];
    long long parsed = 0;
    string error;
    if (field == "MODE") {
        if (modeCode(args[2]) < 0) {
            return CommandResult{false, "ERR MODE"};
        }
        normalized = upperText(args[2]);
    } else if (field == "ORIGIN" || field == "DEST") {
        if (!validToken(args[2])) {
            return CommandResult{false, "ERR ARG"};
        }
    } else {
        long long low = 0;
        long long high = 0;
        if (field == "DIST") {
            low = 1;
            high = 1000000;
        } else if (field == "MINUTES") {
            low = 1;
            high = 10000;
        } else if (field == "COST") {
            high = 1000000;
        } else {
            high = 100;
        }
        if (!parseBounded(args[2], low, high, parsed, error)) {
            return CommandResult{false, "ERR " + error};
        }
        normalized = to_string(parsed);
    }
    long long oldScore = computeScore(*route);
    history.remember("UPD " + args[0], store);
    if (field == "MODE") {
        route->mode = normalized;
    } else if (field == "ORIGIN") {
        route->origin = normalized;
    } else if (field == "DEST") {
        route->dest = normalized;
    } else if (field == "DIST") {
        route->dist = parsed;
    } else if (field == "MINUTES") {
        route->minutes = parsed;
    } else if (field == "COST") {
        route->cost = parsed;
    } else {
        route->traffic = parsed;
    }
    long long newScore = computeScore(*route);
    return CommandResult{true, "OK UPD " + args[0] + " " +
                         to_string(oldScore) + " " + to_string(newScore)};
}

CommandResult deleteRoute(RouteStore &store, History &history,
                          const vector<string> &args)
{
    if (args.size() != 1) {
        return CommandResult{false, "ERR SYNTAX"};
    }
    if (!validToken(args[0])) {
        return CommandResult{false, "ERR ARG"};
    }
    if (!store.has(args[0])) {
        return CommandResult{false, "ERR NOTFOUND"};
    }
    history.remember("DEL " + args[0], store);
    store.remove(args[0]);
    return CommandResult{true, "OK DEL " + args[0]};
}
