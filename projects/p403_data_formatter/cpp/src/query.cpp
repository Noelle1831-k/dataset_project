#include "app.hpp"

using namespace std;

static string formatRow(const Record &record) {
    return "ROW " + to_string(record.id) + " " + record.name + " " +
        to_string(record.score) + " " + record.city + " " + to_string(record.active);
}

static bool compareInt(int left, int right, const string &op) {
    if (op == "EQ") {
        return left == right;
    }
    if (op == "NE") {
        return left != right;
    }
    if (op == "LT") {
        return left < right;
    }
    if (op == "LE") {
        return left <= right;
    }
    if (op == "GT") {
        return left > right;
    }
    if (op == "GE") {
        return left >= right;
    }
    return false;
}

static bool compareString(const string &left, const string &right, const string &op) {
    if (op == "EQ") {
        return left == right;
    }
    if (op == "NE") {
        return left != right;
    }
    return false;
}

static bool validOp(const string &op) {
    return op == "EQ" || op == "NE" || op == "LT" || op == "LE" || op == "GT" || op == "GE";
}

vector<string> queryRecords(const Store &store, const vector<string> &args) {
    if (args.size() == 1 && args[0] == "ALL") {
        vector<string> lines;
        vector<Record> records = store.allRecords();
        for (const Record &record : records) {
            lines.push_back(formatRow(record));
        }
        lines.push_back("COUNT " + to_string(records.size()));
        return lines;
    }
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    string op = args[1];
    for (char &ch : op) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    if (!validOp(op)) {
        return {"ERR ARGS"};
    }
    bool numeric = args[0] == "id" || args[0] == "score" || args[0] == "active";
    bool text = args[0] == "name" || args[0] == "city";
    if (!numeric && !text) {
        return {"ERR ARGS"};
    }
    int number = 0;
    if (numeric) {
        long long parsed = 0;
        if (!parseInteger(args[2], parsed)) {
            return {"ERR VALUE"};
        }
        number = static_cast<int>(parsed);
    } else if (op != "EQ" && op != "NE") {
        return {"ERR ARGS"};
    } else if (!isWord(args[2])) {
        return {"ERR VALUE"};
    }
    vector<string> matches;
    vector<Record> records = store.allRecords();
    for (const Record &record : records) {
        bool keep = false;
        if (args[0] == "id") {
            keep = compareInt(record.id, number, op);
        } else if (args[0] == "score") {
            keep = compareInt(record.score, number, op);
        } else if (args[0] == "active") {
            keep = compareInt(record.active, number, op);
        } else if (args[0] == "name") {
            keep = compareString(record.name, args[2], op);
        } else {
            keep = compareString(record.city, args[2], op);
        }
        if (keep) {
            matches.push_back(formatRow(record));
        }
    }
    matches.push_back("COUNT " + to_string(matches.size()));
    return matches;
}
