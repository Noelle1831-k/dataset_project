#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

struct Dispatch {
    vector<string> lines;
    bool stop = false;
};

class CommandRouter {
public:
    CommandRouter() : engine_(registry_, journal_) {}
    Dispatch dispatch(const vector<string> &tokens) {
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                fail("SYNTAX");
            }
            return Dispatch{{}, true};
        }
        if (command == "REGISTER") {
            return Dispatch{engine_.registerProject(args), false};
        }
        if (command == "UPDATE") {
            return Dispatch{engine_.updateProject(args), false};
        }
        if (command == "REMOVE") {
            return Dispatch{engine_.removeProject(args), false};
        }
        if (command == "ROLLBACK") {
            return Dispatch{engine_.rollback(args), false};
        }
        if (command == "FILTER") {
            FilterSpec spec = parseFilter(args);
            vector<Project> selected = filterProjects(registry_.allProjects(), spec);
            vector<string> lines = {"OK FILTER count=" + to_string(selected.size())};
            for (const Project &project : selected) {
                lines.push_back(renderProject(project));
            }
            return Dispatch{lines, false};
        }
        if (command == "LEADERBOARD") {
            if (args.size() != 2) {
                fail("SYNTAX");
            }
            string metric = decodeEnum(args[0], {"progress", "spend", "risk"});
            int top = static_cast<int>(decodeInt(args[1], 1, 100));
            vector<Project> ranked = leaderboard(registry_.allProjects(), metric, top);
            vector<string> lines = {"OK LEADERBOARD metric=" + metric +
                                    " count=" + to_string(ranked.size())};
            for (size_t index = 0; index < ranked.size(); index += 1) {
                lines.push_back("RANK rank=" + to_string(index + 1) + " id=" +
                                ranked[index].ident + " value=" +
                                to_string(metricValue(ranked[index], metric)));
            }
            return Dispatch{lines, false};
        }
        if (command == "REPORT") {
            if (!args.empty()) {
                fail("SYNTAX");
            }
            return Dispatch{{renderReport(registry_.allProjects())}, false};
        }
        fail("UNKNOWN");
    }
private:
    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

}  // namespace

int runCli(istream &input, ostream &output) {
    CommandRouter router;
    string line;
    while (getline(input, line)) {
        vector<string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            Dispatch result = router.dispatch(tokens);
            for (const string &item : result.lines) {
                output << item << '\n';
            }
            if (result.stop) {
                return 0;
            }
        } catch (const CommandError &error) {
            output << "ERR " << error.code << '\n';
        }
    }
    return 0;
}

int main() {
    return runCli(cin, cout);
}
