#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(OperationEngine &engine, const string &command, const Args &args) {
    if (command == "REGISTER") {
        return engine.register_record(args);
    }
    if (command == "UPDATE") {
        return engine.update_record(args);
    }
    if (command == "REMOVE") {
        return engine.remove_record(args);
    }
    if (command == "ROLLBACK") {
        return engine.rollback_record(args);
    }
    if (command == "INSPECT") {
        return engine.inspect_record(args);
    }
    if (command == "FILTER") {
        vector<Record> rows = filter_records(engine.registry.all(), args);
        vector<string> lines = {"OK FILTER count=" + to_string(rows.size())};
        for (const Record &record : rows) {
            lines.push_back(record.row());
        }
        return lines;
    }
    if (command == "LEADERBOARD") {
        RankResult ranked = leaderboard(engine.registry.all(), args);
        vector<string> lines = {"OK LEADERBOARD metric=" + ranked.metric +
                                " count=" + to_string(ranked.count)};
        for (size_t index = 0; index < ranked.rows.size(); ++index) {
            lines.push_back("RANK rank=" + to_string(index + 1) +
                            " id=" + ranked.rows[index].record.id +
                            " value=" + to_string(ranked.rows[index].value));
        }
        return lines;
    }
    if (command == "REPORT") {
        return render_report(filter_records(engine.registry.all(), args));
    }
    throw ProtocolError(Status::Syntax, "unknown-command");
}

string trim_copy(const string &value) {
    size_t begin = 0;
    size_t end = value.size();
    while (begin < end && isspace(static_cast<unsigned char>(value[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(begin, end - begin);
}

string first_token(const string &value) {
    istringstream stream(value);
    string token;
    stream >> token;
    return token;
}

}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string trimmed = trim_copy(raw);
        if (trimmed.empty()) {
            continue;
        }
        string first = first_token(trimmed);
        for (char &ch : first) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (first == "EXIT" || first == "QUIT") {
            return 0;
        }
        try {
            Decoded decoded = decode_command(raw);
            vector<string> lines = dispatch(engine, decoded.command, decoded.args);
            for (const string &line : lines) {
                cout << line << '\n';
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << status_text(error.status) << '\n';
        }
    }
    return 0;
}
