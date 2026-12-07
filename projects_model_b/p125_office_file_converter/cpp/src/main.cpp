#include "common.hpp"
#include <cctype>
#include <iostream>
using namespace std;
using namespace engine;

int main() {
    Registry store;
    OperationEngine operations(store);
    JournalLog journal;
    SearchService search(store);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex::tokenize(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) { cout << "ERR BAD_SYNTAX\n"; continue; }
            break;
        }
        if (command == "REGISTER" || command == "UPDATE" ||
            command == "REMOVE" || command == "CONVERT") {
            vector<Record> before = store.snapshot();
            Status code = Status::Ok;
            string id;
            i64 changes = 0, score = 0;
            Record record;
            if (command == "REGISTER") code = operations.registerJob(args, record);
            else if (command == "UPDATE") code = operations.update(args, id, changes);
            else if (command == "REMOVE") code = operations.remove(args, id);
            else code = operations.convert(args, id, score);
            if (code != Status::Ok) { cout << "ERR " << statusText(code) << "\n"; continue; }
            journal.capture(before);
            if (command == "REGISTER") cout << "OK REGISTER id=" << record.id << "\n";
            else if (command == "UPDATE") cout << "OK UPDATE id=" << id << " changes=" << changes << "\n";
            else if (command == "REMOVE") cout << "OK REMOVE id=" << id << "\n";
            else cout << "OK CONVERT id=" << id << " score=" << score << " status=converted\n";
            continue;
        }
        if (command == "ROLLBACK") {
            i64 steps = 1;
            if (args.size() > 1) cout << "ERR BAD_SYNTAX\n";
            else if (args.size() == 1 && !lex::decodeInt(args[0], 1, 50, steps)) {
                cout << "ERR BAD_ARG\n";
            } else if (journal.depth() == 0) {
                cout << "ERR EMPTY\n";
            } else if (!journal.rollback(store, steps)) {
                cout << "ERR BAD_ARG\n";
            } else {
                cout << "OK ROLLBACK steps=" << steps << " records=" << store.count() << "\n";
            }
        } else if (command == "FILTER") {
            vector<Record> selected;
            i64 count = 0;
            Status code = search.run(args, selected, count);
            if (code != Status::Ok) cout << "ERR " << statusText(code) << "\n";
            else {
                for (const Record& record : selected) cout << met::renderRecord(record) << "\n";
                cout << "OK FILTER n=" << count << "\n";
            }
        } else if (command == "REPORT") {
            if (!args.empty()) cout << "ERR BAD_SYNTAX\n";
            else cout << met::renderMetrics(store, journal.depth()) << "\n";
        } else if (command == "INSPECT") {
            string id;
            if (args.size() != 1) cout << "ERR BAD_SYNTAX\n";
            else if (!lex::decodeId(args[0], id)) cout << "ERR NOT_FOUND\n";
            else {
                const Record* record = store.find(id);
                if (record == nullptr) cout << "ERR NOT_FOUND\n";
                else {
                    string text = met::renderRecord(*record);
                    text.replace(0, 3, "ITEM");
                    cout << text << "\n";
                }
            }
        } else {
            cout << "ERR BAD_SYNTAX\n";
        }
    }
    return 0;
}
