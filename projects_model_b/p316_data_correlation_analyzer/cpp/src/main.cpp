#include "common.hpp"

using namespace std;

namespace engine {

namespace {

vector<string> dispatch(const string &verb, const vector<string> &args,
                        Registry &reg, Journal &journal) {
    map<string, string> kv;
    if (verb == "REGISTER") {
        decodeKv(args, kv);
        return applyRegister(reg, journal, kv);
    }
    if (verb == "UPDATE") {
        decodeKv(args, kv);
        return applyUpdate(reg, journal, kv);
    }
    if (verb == "REMOVE") {
        decodeKv(args, kv);
        return applyRemove(reg, journal, kv);
    }
    if (verb == "ROLLBACK") {
        decodeKv(args, kv);
        return applyRollback(reg, journal, kv);
    }
    if (verb == "CORRELATE") {
        if (args.size() != 2) {
            throw CliError("SYNTAX");
        }
        string left = parseVar(args[0]);
        string right = parseVar(args[1]);
        if (left == right) {
            throw CliError("ARG");
        }
        CorrResult entry = correlate(reg, left, right);
        entry.dir = summarizeDirection(entry.rBp);
        return vector<string>(1, formatCorrelate(entry));
    }
    if (verb == "RANK") {
        decodeKv(args, kv);
        int depth = 3;
        map<string, string>::const_iterator it = kv.find("k");
        if (it != kv.end()) {
            depth = static_cast<int>(parseBounded(it->second, 1, MAX_K, "K_RANGE"));
            if (kv.size() != 1) {
                throw CliError("ARG");
            }
        } else if (!kv.empty()) {
            throw CliError("ARG");
        }
        vector<CorrResult> ranked = rankPairs(reg, depth);
        vector<string> lines;
        ostringstream head;
        head << "OK RANK pairs=" << ranked.size();
        lines.push_back(head.str());
        for (size_t index = 0; index < ranked.size(); ++index) {
            lines.push_back(formatPair(static_cast<int>(index + 1), ranked[index]));
        }
        return lines;
    }
    if (verb == "REPORT") {
        decodeKv(args, kv);
        map<string, string>::const_iterator it = kv.find("var");
        if (kv.size() != 1 || it == kv.end()) {
            throw CliError("ARG");
        }
        string varName = parseVar(it->second);
        vector<i64> series;
        vector<Observation> rows = reg.rows();
        for (size_t index = 0; index < rows.size(); ++index) {
            map<string, i64>::const_iterator cell = rows[index].values.find(varName);
            if (cell != rows[index].values.end()) {
                series.push_back(cell->second);
            }
        }
        if (series.empty()) {
            throw CliError("NO_VAR");
        }
        return vector<string>(1, formatReport(varName, describe(series)));
    }
    throw CliError("UNKNOWN");
}

}  // namespace

int run(istream &streamIn, ostream &streamOut) {
    Registry reg;
    Journal journal;
    string raw;
    while (getline(streamIn, raw)) {
        vector<string> tokens = splitLine(raw);
        if (tokens.empty()) {
            continue;
        }
        string verb;
        vector<string> args;
        splitCommand(tokens, verb, args);
        if (verb == "EXIT" || verb == "QUIT") {
            break;
        }
        if (static_cast<int>(tokens.size()) > MAX_TOKENS) {
            streamOut << formatError("SYNTAX") << "\n";
            continue;
        }
        try {
            vector<string> lines = dispatch(verb, args, reg, journal);
            for (size_t index = 0; index < lines.size(); ++index) {
                streamOut << lines[index] << "\n";
            }
        } catch (const CliError &err) {
            streamOut << formatError(err.code) << "\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    return engine::run(std::cin, std::cout);
}
