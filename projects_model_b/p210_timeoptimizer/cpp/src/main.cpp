#include "common.hpp"

namespace engine {

using namespace std;

namespace {

struct Outcome {
    string line;
    bool has_line = false;
    bool stop = false;
};

string trim(const string &text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) ++first;
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    return text.substr(first, last - first);
}

Outcome mutate(Engine &engine, Journal &journal, const string &action,
               const map<string, string> &values) {
    if (!journal.can_record()) throw DomainException{"LIMIT"};
    string ident;
    string extra;
    if (action == "ADD") {
        ident = engine.add(values).ident;
    } else if (action == "UPDATE") {
        ident = engine.update(values).ident;
    } else {
        pair<Task, int> removed = engine.remove(values);
        ident = removed.first.ident;
        extra = " detached=" + to_string(removed.second);
    }
    int version = journal.record(engine.registry().all_tasks());
    Outcome outcome;
    outcome.line = "OK " + action + " id=" + ident + extra + " version=" + to_string(version);
    outcome.has_line = true;
    return outcome;
}

Outcome dispatch(const ParseResult &request, Engine &engine, Journal &journal) {
    const string &cmd = request.cmd;
    if (cmd == "EXIT" || cmd == "QUIT") {
        if (!request.values.empty()) throw DomainException{"ARG"};
        Outcome outcome;
        outcome.stop = true;
        return outcome;
    }
    if (cmd == "ADD" || cmd == "UPDATE" || cmd == "REMOVE") {
        return mutate(engine, journal, cmd, request.values);
    }
    if (cmd == "SCHEDULE") {
        if (!request.values.empty()) throw DomainException{"ARG"};
        Outcome outcome;
        outcome.line = met_format_plan(engine.schedule());
        outcome.has_line = true;
        return outcome;
    }
    if (cmd == "FILTER") {
        Outcome outcome;
        outcome.line = met_format_filter(engine.filter(request.values));
        outcome.has_line = true;
        return outcome;
    }
    if (cmd == "REPORT") {
        if (!request.values.empty()) throw DomainException{"ARG"};
        Outcome outcome;
        outcome.line = engine.report(journal.version());
        outcome.has_line = true;
        return outcome;
    }
    if (cmd == "ROLLBACK") {
        if (request.values.size() != 1 || request.values.count("version") == 0) {
            throw DomainException{"ARG"};
        }
        i64 target = 0;
        if (!lex_decode_int(request.values.at("version"), 0, journal.version(), target)) {
            throw DomainException{"ARG"};
        }
        if (!journal.can_record()) throw DomainException{"LIMIT"};
        int version = engine.rollback(static_cast<int>(target), journal);
        Outcome outcome;
        outcome.line = "ROLLBACK restored=" + to_string(target) + " version=" + to_string(version);
        outcome.has_line = true;
        return outcome;
    }
    throw DomainException{"COMMAND"};
}

}  // namespace

Status cli_run(istream &input, ostream &output) {
    Registry registry;
    Journal journal;
    Engine engine(registry);
    string raw;
    while (getline(input, raw)) {
        string line = trim(raw);
        if (line.empty()) continue;
        ParseResult request = lex_parse_line(line);
        if (request.cmd.empty() && request.error.empty()) continue;
        if (!request.error.empty()) {
            output << "ERR " << request.error << '\n';
            continue;
        }
        try {
            Outcome outcome = dispatch(request, engine, journal);
            if (outcome.has_line) output << outcome.line << '\n';
            if (outcome.stop) break;
        } catch (const DomainException &exc) {
            output << "ERR " << exc.code << '\n';
        } catch (const exception &) {
            output << "ERR ARG\n";
        }
    }
    return Status::Ok;
}

}  // namespace engine

int main(void) {
    engine::Status status = engine::cli_run(std::cin, std::cout);
    return status == engine::Status::Ok ? 0 : 1;
}
