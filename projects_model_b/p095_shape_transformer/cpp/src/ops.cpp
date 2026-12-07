#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> fail(const string &code) {
    return {"ERR " + code};
}

bool hasKey(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

void appendAllowed(vector<string> &allowed, const string &name) {
    allowed.push_back(name);
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::registerShape(const Args &args) {
    Shape shape;
    string error;
    if (buildShape(args, shape, error) != Status::Ok) {
        return fail(error);
    }
    if (!registryCanRegister(registry_, shape.ident)) {
        return fail(registry_.get(shape.ident) != nullptr ? "EXISTS" : "FULL");
    }
    if (!registry_.add(shape)) {
        return fail("FULL");
    }
    const size_t version = journal_.commit(registry_);
    ostringstream line;
    line << "OK REGISTER id=" << shape.ident << " version=" << version
         << " area=" << shape.area();
    return {line.str()};
}

vector<string> OperationEngine::transform(const Args &args) {
    if (!hasKey(args, "id") || !hasKey(args, "op")) {
        return fail("ARG");
    }
    const string ident = args.at("id");
    const string op = args.at("op");
    vector<string> allowed = {"id", "op"};
    if (op == "move") {
        appendAllowed(allowed, "dx");
        appendAllowed(allowed, "dy");
    } else if (op == "scale") {
        appendAllowed(allowed, "factor");
    } else if (op == "rotate") {
        appendAllowed(allowed, "angle");
    } else if (op == "skew") {
        appendAllowed(allowed, "sx");
    } else if (op == "distort") {
        appendAllowed(allowed, "amount");
    } else {
        return fail("ARG");
    }
    string error;
    if (requireKeys(args, allowed, {}, error) != Status::Ok) {
        return fail(error);
    }
    Shape *shape = registry_.get(ident);
    if (shape == nullptr) {
        return fail("NOT_FOUND");
    }
    if (op == "move") {
        if (!hasKey(args, "dx") && !hasKey(args, "dy")) {
            return fail("ARG");
        }
        i64 dx = 0;
        i64 dy = 0;
        if (parseInteger(hasKey(args, "dx") ? args.at("dx") : "0",
                         -10000, 10000, dx) != Status::Ok ||
            parseInteger(hasKey(args, "dy") ? args.at("dy") : "0",
                         -10000, 10000, dy) != Status::Ok) {
            return fail("ARG");
        }
        shape->x += dx;
        shape->y += dy;
    } else if (op == "scale") {
        i64 factor = 0;
        if (!hasKey(args, "factor") ||
            parseInteger(args.at("factor"), 10, 400, factor) != Status::Ok) {
            return fail("ARG");
        }
        shape->scale = static_cast<int>(factor);
    } else if (op == "rotate") {
        i64 angle = 0;
        if (!hasKey(args, "angle") ||
            parseInteger(args.at("angle"), -3600, 3600, angle) != Status::Ok) {
            return fail("ARG");
        }
        shape->rot = static_cast<int>(((shape->rot + angle) % 360 + 360) % 360);
    } else if (op == "skew") {
        i64 skew = 0;
        if (!hasKey(args, "sx") ||
            parseInteger(args.at("sx"), -80, 80, skew) != Status::Ok) {
            return fail("ARG");
        }
        shape->skew = static_cast<int>(skew);
    } else {
        i64 amount = 0;
        if (!hasKey(args, "amount") ||
            parseInteger(args.at("amount"), 0, 50, amount) != Status::Ok) {
            return fail("ARG");
        }
        shape->distort = static_cast<int>(amount);
    }
    shape->transforms += 1;
    const size_t version = journal_.commit(registry_);
    ostringstream line;
    line << "OK TRANSFORM id=" << shape->ident << " op=" << op
         << " version=" << version << " area=" << shape->area();
    return {line.str()};
}

vector<string> OperationEngine::removeShape(const Args &args) {
    string error;
    if (requireKeys(args, {"id"}, {"id"}, error) != Status::Ok) {
        return fail(error);
    }
    if (registry_.get(args.at("id")) == nullptr) {
        return fail("NOT_FOUND");
    }
    registry_.remove(args.at("id"));
    const size_t version = journal_.commit(registry_);
    ostringstream line;
    line << "OK REMOVE id=" << args.at("id") << " version=" << version;
    return {line.str()};
}

vector<string> OperationEngine::rollback(const Args &args) {
    string error;
    if (requireKeys(args, {"version"}, {"version"}, error) != Status::Ok) {
        return fail(error);
    }
    i64 target = 0;
    if (parseInteger(args.at("version"), 0, static_cast<i64>(journal_.version()),
                     target) != Status::Ok) {
        return fail("VERSION");
    }
    if (!journal_.restore(registry_, static_cast<size_t>(target))) {
        return fail("VERSION");
    }
    ostringstream line;
    line << "OK ROLLBACK version=" << journal_.version()
         << " shapes=" << registry_.count();
    return {line.str()};
}
