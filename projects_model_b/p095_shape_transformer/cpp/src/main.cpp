#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

Outcome fail(const string &code) {
    return {{"ERR " + code}, false};
}

bool hasKey(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

class Application {
public:
    Application() : operations_(registry_, journal_) {}

    Outcome filter(const Args &args) {
        vector<Shape> rows;
        const string error = filterShapes(registry_.ordered(), args, rows);
        if (!error.empty()) {
            return fail(error);
        }
        vector<string> lines;
        lines.push_back("FILTER count=" + to_string(rows.size()));
        for (const Shape &shape : rows) {
            lines.push_back(formatMatch(shape));
        }
        lines.push_back("END count=" + to_string(rows.size()));
        return {lines, false};
    }

    Outcome report(const Args &args) {
        string error;
        if (requireKeys(args, {"top"}, {}, error) != Status::Ok) {
            return fail(error);
        }
        i64 top = 0;
        bool bounded = false;
        if (hasKey(args, "top")) {
            if (parseInteger(args.at("top"), 1, 10, top) != Status::Ok) {
                return fail("ARG");
            }
            bounded = true;
        }
        const Summary summary = summarize(registry_.ordered());
        vector<string> lines = {formatReport(summary, journal_.version())};
        if (bounded) {
            const vector<Shape> rows = leaderboard(
                registry_.ordered(), static_cast<size_t>(top));
            for (size_t i = 0; i < rows.size(); ++i) {
                lines.push_back(formatTop(i + 1, rows[i]));
            }
        }
        return {lines, false};
    }

    Outcome dispatch(const string &command, const Args &args) {
        if (command == "REGISTER") {
            return {operations_.registerShape(args), false};
        }
        if (command == "TRANSFORM") {
            return {operations_.transform(args), false};
        }
        if (command == "REMOVE") {
            return {operations_.removeShape(args), false};
        }
        if (command == "ROLLBACK") {
            return {operations_.rollback(args), false};
        }
        if (command == "INSPECT") {
            string error;
            if (requireKeys(args, {"id"}, {"id"}, error) != Status::Ok) {
                return fail(error);
            }
            const Shape *shape = registry_.get(args.at("id"));
            if (shape == nullptr) {
                return fail("NOT_FOUND");
            }
            return {{formatShape(*shape)}, false};
        }
        if (command == "FILTER") {
            return filter(args);
        }
        if (command == "REPORT") {
            return report(args);
        }
        if (command == "EXIT" || command == "QUIT") {
            string error;
            if (requireKeys(args, {}, {}, error) != Status::Ok) {
                return fail(error);
            }
            return {{}, true};
        }
        return fail("CMD");
    }

private:
    Registry registry_;
    Journal journal_;
    OperationEngine operations_;
};

}  // namespace

int main() {
    Application app;
    string line;
    while (getline(cin, line)) {
        Command command;
        string error;
        const Status status = parseLine(line, command, error);
        if (status == Status::Empty) {
            continue;
        }
        if (status != Status::Ok) {
            cout << "ERR " << error << '\n';
            continue;
        }
        Outcome outcome = app.dispatch(command.name, command.args);
        for (const string &text : outcome.lines) {
            cout << text << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
