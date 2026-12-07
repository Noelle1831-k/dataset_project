#include "common.hpp"

namespace engine {

using namespace std;

static Outcome handle_bare(const string &name, size_t count, Registry &registry) {
    Outcome result;
    if (count > 0) {
        result.err = "BAD_KEY";
        return result;
    }
    if (name == "STATS") {
        Outcome stats = summarise(registry);
        result.lines = stats.lines;
        result.err = stats.err;
        return result;
    }
    result.stop = true;
    return result;
}

Outcome route(const string &name, const vector<string> &rest, OperationEngine &engine, Registry &registry) {
    if (name == "EXIT" || name == "QUIT" || name == "STATS") {
        return handle_bare(name, rest.size(), registry);
    }
    Fields fields;
    string err = split_pairs(rest, fields);
    if (!err.empty()) {
        Outcome failed;
        failed.err = err;
        return failed;
    }
    if (name == "FILTER") {
        return select(registry, fields);
    }
    if (name == "RANK") {
        return rank_top(registry, fields);
    }
    if (name == "CREATE") {
        return engine.create(fields);
    }
    if (name == "SET") {
        return engine.set_param(fields);
    }
    if (name == "APPLY") {
        return engine.apply_pixel(fields);
    }
    if (name == "INSPECT") {
        return engine.inspect(fields);
    }
    if (name == "REMOVE") {
        return engine.remove(fields);
    }
    if (name == "ROLLBACK") {
        return engine.rollback(fields);
    }
    Outcome unknown;
    unknown.err = "UNKNOWN_CMD";
    return unknown;
}

void run_stream(istream &in, ostream &out) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(in, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string name = tokens[0];
        for (size_t index = 0; index < name.size(); ++index) {
            name[index] = static_cast<char>(toupper(static_cast<unsigned char>(name[index])));
        }
        vector<string> rest(tokens.begin() + 1, tokens.end());
        Outcome result = route(name, rest, engine, registry);
        if (!result.err.empty()) {
            out << format_error(result.err) << "\n";
        } else {
            for (size_t index = 0; index < result.lines.size(); ++index) {
                out << result.lines[index] << "\n";
            }
        }
        if (result.stop) {
            break;
        }
    }
}

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    engine::run_stream(std::cin, std::cout);
    return 0;
}
