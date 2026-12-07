#include "common.hpp"
using namespace std;
using namespace engine;

class App {
public:
    App() : engine_(registry_, journal_) {}

    Status execute(const string &raw, vector<string> &out, bool &stop) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            return Status::Ok;
        }
        string command = tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            stop = true;
            return Status::Ok;
        }
        FieldParse parsed = parseFields(vector<string>(tokens.begin() + 1, tokens.end()));
        if (parsed.error != Status::Ok) {
            out.push_back("ERR " + statusText(parsed.error));
            return Status::Ok;
        }
        Reply reply;
        if (command == "REGISTER") {
            reply = engine_.addFile(parsed.fields);
        } else if (command == "UPDATE") {
            reply = engine_.update(parsed.fields);
        } else if (command == "RENAME") {
            reply = engine_.rename(parsed.fields);
        } else if (command == "REMOVE") {
            reply = engine_.remove(parsed.fields);
        } else if (command == "FILTER") {
            reply = filterRecords(parsed.fields);
        } else if (command == "REPORT") {
            reply = report(parsed.fields);
        } else if (command == "ROLLBACK") {
            reply = engine_.rollback(parsed.fields);
        } else {
            out.push_back("ERR CMD");
            return Status::Ok;
        }
        if (reply.error != Status::Ok) {
            out.push_back("ERR " + statusText(reply.error));
            return Status::Ok;
        }
        out.insert(out.end(), reply.lines.begin(), reply.lines.end());
        return Status::Ok;
    }

private:
    Reply filterRecords(const Fields &fields) {
        Reply reply;
        Status code = shape(fields, {},
                            {"kind", "min", "max", "folder", "sort", "order", "limit"});
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
        string kind = fields.has("kind") ? fields.get("kind") : "all";
        if (kind != "all") {
            string parsed;
            code = parseEnum(kind, {"audio", "image", "video"}, parsed);
            if (code != Status::Ok) {
                reply.error = code;
                return reply;
            }
            kind = parsed;
        }
        string folder = fields.has("folder") ? fields.get("folder") : "all";
        if (folder != "all") {
            string parsed;
            code = parseFolder(folder, parsed);
            if (code != Status::Ok) {
                reply.error = code;
                return reply;
            }
            folder = parsed;
        }
        i64 minimum = 0;
        if (fields.has("min")) {
            code = parseSize(fields.get("min"), minimum);
            if (code != Status::Ok) {
                reply.error = code;
                return reply;
            }
        }
        i64 maximum = 1000000000LL;
        if (fields.has("max")) {
            code = parseSize(fields.get("max"), maximum);
            if (code != Status::Ok) {
                reply.error = code;
                return reply;
            }
        }
        if (minimum > maximum) {
            reply.error = Status::Value;
            return reply;
        }
        string sortKey = fields.has("sort") ? fields.get("sort") : "id";
        if (sortKey != "id" && sortKey != "name" && sortKey != "size" &&
            sortKey != "kind") {
            reply.error = Status::Value;
            return reply;
        }
        string order = fields.has("order") ? fields.get("order") : "asc";
        if (order != "asc" && order != "desc") {
            reply.error = Status::Value;
            return reply;
        }
        i64 limit = 20;
        if (fields.has("limit")) {
            code = parseNumber(fields.get("limit"), 0, 1000, limit);
            if (code != Status::Ok) {
                reply.error = code;
                return reply;
            }
        }
        ScanResult result = scan(registry_.allRecords(), kind, minimum, maximum,
                                 folder, sortKey, order, static_cast<size_t>(limit));
        reply.lines = renderResult(result.rows, result.total);
        return reply;
    }

    Reply report(const Fields &fields) {
        Reply reply;
        Status code = shape(fields, {"by"}, {});
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
        string by = fields.get("by");
        if (by != "kind" && by != "folder") {
            reply.error = Status::Value;
            return reply;
        }
        vector<Group> groups = groupValues(registry_.allRecords(), by);
        size_t files = 0;
        i64 total = 0;
        for (const Group &group : groups) {
            reply.lines.push_back(formatGroup(group.key, group.values));
            files += group.values.size();
            for (i64 value : group.values) {
                total += value;
            }
        }
        reply.lines.push_back("OK REPORT groups=" + to_string(groups.size()) +
                              " files=" + to_string(files) + " total=" + to_string(total));
        return reply;
    }

    Registry registry_;
    JournalLog journal_;
    OperationEngine engine_;
};

int main() {
    App app;
    string line;
    while (getline(cin, line)) {
        vector<string> out;
        bool stop = false;
        app.execute(line, out, stop);
        for (const string &text : out) {
            cout << text << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
