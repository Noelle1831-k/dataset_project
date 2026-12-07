#include "common.hpp"
using namespace std;
using namespace engine;

static bool blank_line(const string& line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

static vector<string> route(OperationEngine& engine, const Request& request) {
    if (request.command == "INIT") {
        ensure_keys(request.args, {"width", "shields"});
        const int width = static_cast<int>(parse_int_arg(request.args, "width", 5, 20));
        const int shields = static_cast<int>(parse_int_arg(request.args, "shields", 0, 10));
        return engine.initialize(width, shields);
    }
    if (request.command == "SPAWN") {
        ensure_keys(request.args, {"kind", "x", "hp"});
        const string name = parse_text_arg(request.args, "kind", {"SCOUT", "DRONE", "TANK"});
        const int x = static_cast<int>(parse_int_arg(request.args, "x", 0, 999));
        const int hp = static_cast<int>(parse_int_arg(request.args, "hp", 1, 5));
        return engine.spawn(kind_from_name(name), x, hp);
    }
    if (request.command == "MOVE") {
        ensure_keys(request.args, {"delta"});
        return engine.move(static_cast<int>(parse_int_arg(request.args, "delta", -3, 3)));
    }
    if (request.command == "FIRE") {
        ensure_keys(request.args, {"id"});
        return engine.fire(static_cast<int>(parse_int_arg(request.args, "id", 1, 9999)));
    }
    if (request.command == "STEP") {
        ensure_keys(request.args, {"n"});
        return engine.step(static_cast<int>(parse_int_arg(request.args, "n", 1, 20)));
    }
    if (request.command == "ROLLBACK") {
        ensure_keys(request.args, {"steps"});
        return engine.rollback(static_cast<int>(parse_int_arg(request.args, "steps", 1, 20)));
    }
    if (request.command == "REPORT") {
        ensure_keys(request.args, {"view", "kind", "n"});
        string view = "state";
        optional<string> kind;
        int limit = 5;
        if (request.args.count("view") != 0) {
            view = lower_text(parse_text_arg(request.args, "view", {"STATE", "ROSTER", "STATS", "TOP"}));
        }
        if (request.args.count("kind") != 0) {
            kind = parse_text_arg(request.args, "kind", {"SCOUT", "DRONE", "TANK"});
        }
        if (request.args.count("n") != 0) {
            limit = static_cast<int>(parse_int_arg(request.args, "n", 1, 20));
        }
        return engine.report(view, kind, limit);
    }
    throw ProtocolError("CMD");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) continue;
        try {
            Request request = decode_line(line);
            if (request.command == "EXIT" || request.command == "QUIT") return 0;
            const vector<string> lines = route(engine, request);
            for (const string& output : lines) cout << output << '\n';
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
