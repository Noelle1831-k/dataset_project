#include "common.hpp"

using namespace std;

namespace {

struct Outcome {
    vector<string> lines;
    bool stop;
};

void rejectArgs(const engine::Args &args) {
    if (!args.empty()) {
        engine::fail(engine::Status::BadArg, "ARG");
    }
}

Outcome dispatch(const string &command, const engine::Args &args, engine::Registry &repo,
                  engine::OperationEngine &engine_obj) {
    if (command == "EXIT" || command == "QUIT") {
        rejectArgs(args);
        return Outcome{{}, true};
    }
    if (command == "INIT") {
        return Outcome{engine_obj.init(args), false};
    }
    if (!repo.initialized()) {
        engine::fail(engine::Status::Empty, "STATE");
    }
    if (command == "DEVELOP") {
        return Outcome{engine_obj.develop(args), false};
    }
    if (command == "MARCH") {
        return Outcome{engine_obj.march(args), false};
    }
    if (command == "STEP") {
        return Outcome{engine_obj.step(args), false};
    }
    if (command == "UNDO") {
        return Outcome{engine_obj.undo(args), false};
    }
    if (command == "FILTER") {
        return Outcome{engine::renderFilter(repo.state, args), false};
    }
    if (command == "REPORT") {
        rejectArgs(args);
        return Outcome{engine::renderReport(repo.state), false};
    }
    engine::fail(engine::Status::NotFound, "UNKNOWN");
}

vector<string> run(istream &input) {
    engine::Registry repo;
    engine::JournalLog journal;
    engine::OperationEngine engine_obj(repo, journal);
    vector<string> output;
    string line;
    while (getline(input, line)) {
        try {
            engine::ParsedLine parsed = engine::parseLine(line);
            if (parsed.blank) {
                continue;
            }
            Outcome outcome = dispatch(parsed.command, parsed.args, repo, engine_obj);
            output.insert(output.end(), outcome.lines.begin(), outcome.lines.end());
            if (outcome.stop) {
                break;
            }
        } catch (const engine::CommandError &err) {
            output.push_back("ERR " + string(err.code));
        }
    }
    return output;
}

}  // namespace

int main() {
    vector<string> lines = run(cin);
    for (const string &line : lines) {
        cout << line << '\n';
    }
    return 0;
}
