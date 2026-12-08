#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

void handleRequest(Engine &engine, const Request &request, vector<string> &lines, bool &stop) {
    stop = false;
    const string &verb = request.verb;
    if (verb == "EXIT" || verb == "QUIT") {
        stop = true;
        return;
    }
    if (opsIsMutation(verb)) {
        opsApply(engine, request, lines);
        return;
    }
    ValueSet values;
    string err;
    if (verb == "FILTER") {
        if (!decodeRequest(request.fields, opsFilterSchema(), {}, values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        srchFilter(engine.registry, values, lines);
        return;
    }
    if (verb == "RANK") {
        if (!decodeRequest(request.fields, opsRankSchema(), {}, values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        srchRank(engine.registry, values, lines);
        return;
    }
    if (verb == "INSPECT") {
        if (!decodeRequest(request.fields, opsIdSchema(), {"id"}, values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        metInspect(engine.registry, textValue(values, "id"), lines);
        return;
    }
    if (verb == "REPORT") {
        if (!request.fields.empty()) {
            lines.push_back("ERR BAD_KEY");
            return;
        }
        metReport(engine.registry, lines);
        return;
    }
    lines.push_back("ERR UNKNOWN_CMD");
}

}  // namespace

int engine::run(std::istream &in, std::ostream &out) {
    Engine engine;
    opsInit(engine);
    string line;
    while (getline(in, line)) {
        if (isBlankLine(line)) {
            continue;
        }
        Request request;
        string err;
        if (!tokenizeLine(line, request, err)) {
            out << "ERR " << err << "\n";
            continue;
        }
        vector<string> lines;
        bool stop = false;
        handleRequest(engine, request, lines, stop);
        for (const string &row : lines) {
            out << row << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return engine::run(cin, cout);
}
