#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

void dispatch(Engine &engine, const ParsedLine &parsed,
              vector<string> &lines, bool &stop) {
    const string &name = parsed.name;
    if (name == "EXIT" || name == "QUIT") {
        if (!parsed.pairs.empty()) {
            throw AppError(Status::BadArg);
        }
        stop = true;
        lines.clear();
        return;
    }
    if (name == "REGISTER") {
        lines = engine.register_track(parsed.pairs);
    } else if (name == "CAPTION") {
        lines = engine.caption(parsed.pairs);
    } else if (name == "UPDATE") {
        lines = engine.update(parsed.pairs);
    } else if (name == "REMOVE") {
        lines = engine.remove(parsed.pairs);
    } else if (name == "ROLLBACK") {
        lines = engine.rollback(parsed.pairs);
    } else if (name == "FILTER") {
        lines = engine.filter(parsed.pairs);
    } else if (name == "REPORT") {
        lines = engine.report(parsed.pairs);
    } else {
        throw AppError(Status::Unknown);
    }
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        bool stop = false;
        try {
            ParsedLine parsed = parse_line(raw);
            if (parsed.name.empty()) {
                continue;
            }
            vector<string> lines;
            dispatch(engine, parsed, lines, stop);
            for (const string &line : lines) {
                cout << line << '\n';
            }
        } catch (const AppError &error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (...) {
            cout << "ERR STATE" << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
