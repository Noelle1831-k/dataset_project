#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trim(const string &value) {
    size_t first = 0;
    while (first < value.size() && isspace(static_cast<unsigned char>(value[first]))) {
        ++first;
    }
    size_t last = value.size();
    while (last > first && isspace(static_cast<unsigned char>(value[last - 1]))) {
        --last;
    }
    return value.substr(first, last - first);
}

void upper(string &value) {
    for (char &character : value) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
}

void emitError(Status status) {
    cout << "ERR " << statusName(status) << "\n";
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        size_t marker = 0;
        while (marker < line.size() &&
               !isspace(static_cast<unsigned char>(line[marker]))) {
            ++marker;
        }
        string command = line.substr(0, marker);
        upper(command);
        string tail = marker < line.size() ? line.substr(marker + 1) : "";
        Fields fields;
        Status status = lexTokenize(tail, fields);
        if (status != Status::Ok) {
            emitError(status);
            continue;
        }
        if (command == "EXIT" || command == "QUIT" || command == "EOF") {
            if (!fields.empty()) {
                emitError(Status::BadArg);
                continue;
            }
            break;
        }
        string lineOut;
        if (command == "REGISTER") {
            status = opsRegister(registry, journal, fields, lineOut);
        } else if (command == "UPDATE") {
            status = opsUpdate(registry, journal, fields, lineOut);
        } else if (command == "REMOVE") {
            status = opsRemove(registry, journal, fields, lineOut);
        } else if (command == "ROLLBACK") {
            status = opsRollback(registry, journal, fields, lineOut);
        } else if (command == "INSPECT") {
            Receipt receipt;
            status = opsInspect(registry, fields, receipt);
            if (status == Status::Ok) {
                lineOut = domLine(receipt);
            }
        } else if (command == "FILTER") {
            Selection selection;
            status = srchFilter(registry, fields, selection);
            if (status == Status::Ok) {
                if (selection.rows.empty()) {
                    cout << "EMPTY\n";
                } else {
                    for (const Receipt *receipt : selection.rows) {
                        cout << domLine(*receipt) << "\n";
                    }
                }
            }
        } else if (command == "REPORT") {
            if (!fields.empty()) {
                status = Status::BadArg;
            } else {
                for (const string &lineItem : metReport(registry)) {
                    cout << lineItem << "\n";
                }
            }
        } else {
            status = Status::Unknown;
        }
        if (status != Status::Ok) {
            emitError(status);
        } else if (!lineOut.empty()) {
            cout << lineOut << "\n";
        }
    }
    return 0;
}
