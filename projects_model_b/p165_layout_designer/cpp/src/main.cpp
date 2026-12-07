#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool blank_line(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

} // namespace

namespace engine {

CommandResult dispatch(const string &command, const Fields &fields,
                       OperationEngine &engine, Registry &registry) {
    CommandResult result;
    if (command == "EXIT" || command == "QUIT") {
        result.stop = true;
        return result;
    }
    if (command == "REGISTER") {
        result.lines.push_back(engine.register_element(fields));
    } else if (command == "UPDATE") {
        result.lines.push_back(engine.update(fields));
    } else if (command == "REMOVE") {
        result.lines.push_back(engine.remove(fields));
    } else if (command == "ALIGN") {
        result.lines.push_back(engine.align(fields));
    } else if (command == "ROLLBACK") {
        result.lines.push_back(engine.rollback(fields));
    } else if (command == "FILTER") {
        result.lines = render_filter(apply_filter(registry.all(), decode_filter(fields)));
    } else if (command == "REPORT") {
        MetricsCalculator calculator(registry);
        if (fields.count("id")) {
            check_keys(fields, {"id"});
            string eid = parse_id(fields.at("id"));
            const Element *item = registry.get(eid);
            if (item == nullptr) fail(Status::NotFound);
            result.lines.push_back(calculator.item_report(*item));
        } else {
            check_keys(fields, {"scope"});
            if (fields.at("scope") != "all") fail(Status::BadArg);
            result.lines.push_back(calculator.summary_report());
        }
    } else {
        fail(Status::BadSyntax);
    }
    return result;
}

int run_cli(istream &input) {
    Registry registry;
    JournalLog journal(registry.state());
    OperationEngine engine(registry, journal);
    string line;
    while (getline(input, line)) {
        if (blank_line(line)) continue;
        try {
            Lexed lexed = decode_line(line);
            CommandResult result = dispatch(lexed.command, lexed.fields, engine, registry);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) return 0;
        } catch (const Fault &fault) {
            cout << "ERR " << status_code(fault.status) << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

} // namespace engine

int main() {
    ios::sync_with_stdio(false);
    return engine::run_cli(cin);
}
