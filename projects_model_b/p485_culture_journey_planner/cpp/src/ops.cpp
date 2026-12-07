#include "common.hpp"
using namespace std;
namespace engine {
static Response failure(Status status) {
    return Response{status, {"ERR " + statusCode(status)}};
}
static Response success(const string &line) {
    return Response{Status::Ok, {line}};
}
Response opsRegister(const vector<string> &args, Registry &registry, Journal &journal) {
    if (args.size() != 6) {
        return failure(Status::BadArg);
    }
    if (!validToken(args[0]) || !validToken(args[1]) || !validToken(args[2])) {
        return failure(Status::BadArg);
    }
    i64 rating = 0;
    i64 cost = 0;
    if (!parseInteger(args[4], 0, 100, rating) || !parseInteger(args[5], 0, 1000000, cost)) {
        return failure(Status::BadArg);
    }
    if (!isCategory(args[3])) {
        return failure(Status::BadCategory);
    }
    Site site;
    if (!buildSite(args[0], args[1], args[2], args[3], rating, cost, site)) {
        return failure(Status::BadArg);
    }
    if (!regAdd(registry, site)) {
        return failure(Status::DupId);
    }
    jrnRecord(registry, journal);
    return success("OK REGISTER " + args[0]);
}
Response opsUpdate(const vector<string> &args, Registry &registry, Journal &journal) {
    if (args.size() != 3) {
        return failure(Status::BadArg);
    }
    Site *site = regFind(registry, args[0]);
    if (site == nullptr) {
        return failure(Status::NotFound);
    }
    const string &field = args[1];
    const string &value = args[2];
    if (field == "rating") {
        i64 parsed = 0;
        if (!parseInteger(value, 0, 100, parsed)) return failure(Status::BadArg);
        site->rating = parsed;
    } else if (field == "cost") {
        i64 parsed = 0;
        if (!parseInteger(value, 0, 1000000, parsed)) return failure(Status::BadArg);
        site->cost = parsed;
    } else if (field == "category") {
        if (!isCategory(value)) return failure(Status::BadArg);
        site->category = value;
    } else if (field == "country" || field == "city") {
        if (!validToken(value)) return failure(Status::BadArg);
        if (field == "country") site->country = value; else site->city = value;
    } else {
        return failure(Status::BadField);
    }
    jrnRecord(registry, journal);
    return success("OK UPDATE " + args[0] + " " + field);
}
Response opsRemove(const vector<string> &args, Registry &registry, Journal &journal) {
    if (args.size() != 1) {
        return failure(Status::BadArg);
    }
    if (!regRemove(registry, args[0])) {
        return failure(Status::NotFound);
    }
    jrnRecord(registry, journal);
    return success("OK REMOVE " + args[0]);
}
Response opsRollback(const vector<string> &args, Registry &registry, Journal &journal) {
    if (args.size() > 1) {
        return failure(Status::BadArg);
    }
    i64 steps = 1;
    if (!args.empty() && !parseInteger(args[0], 0, 10000, steps)) {
        return failure(Status::BadArg);
    }
    size_t newSize = 0;
    if (!jrnRollback(registry, journal, steps, newSize)) {
        return failure(Status::Range);
    }
    return success("OK ROLLBACK " + to_string(steps) + " " + to_string(newSize));
}
}
