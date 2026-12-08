#include "common.hpp"
using namespace std;
using namespace engine;

struct Router {
    OperationEngine engine;

    vector<string> execute(const string &command, const Fields &fields, bool &stop) {
        stop = false;
        if (command == "INDEX" || command == "UPDATE" || command == "REMOVE" || command == "ROLLBACK")
            return engine.apply(command, fields);
        if (command == "REPORT") {
            auto report = prepareReport(fields);
            vector<FileRecord> records = engine.repo.activeRecords();
            if (report.first == "stats") return renderStats(records);
            return renderGroups(records, report.second);
        }
        if (command == "FILTER") {
            FilterSpec spec = prepareFilter(fields);
            vector<FileRecord> records = engine.repo.activeRecords();
            return renderFilter(filterRecords(records, spec), spec.limit);
        }
        if (command == "EXIT" || command == "QUIT") {
            requireOnly(fields, {});
            stop = true;
            return {"BYE active=" + to_string(engine.repo.size()) + " history=" + to_string(engine.journal.size())};
        }
        throw ProtocolError(Status::Syntax);
    }
};

int main() {
    ios::sync_with_stdio(false);
    Router router;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            string command;
            Fields fields;
            if (!parseLine(line, command, fields)) continue;
            bool stop = false;
            vector<string> output = router.execute(command, fields, stop);
            for (const string &row : output) cout << row << '\n';
            if (stop) break;
        } catch (const ProtocolError &error) {
            cout << statusText(error.status()) << '\n';
        }
    }
    return 0;
}
