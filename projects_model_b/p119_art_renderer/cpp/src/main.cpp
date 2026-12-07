#include "common.hpp"

using namespace std;
using namespace engine;

static Status inspectLayer(Registry &registry, const vector<string> &args,
                           vector<string> &lines) {
    if (args.size() != 1) {
        return Status::Args;
    }
    string key;
    if (!lex::resolveId(args[0], key)) {
        return Status::Id;
    }
    Layer *layer = reg::find(registry, key);
    if (layer == nullptr) {
        return Status::NotFound;
    }
    lines.push_back(met::layerLine(*layer));
    return Status::Ok;
}

static Status rankLayers(Registry &registry, const vector<string> &args, vector<string> &lines) {
    if (args.size() != 1) {
        return Status::Args;
    }
    i64 limit = 0;
    if (!lex::parseInt(args[0], 1, kRankMax, limit)) {
        return Status::Range;
    }
    srch::renderRank(registry, limit, lines);
    return Status::Ok;
}

static Status dispatch(Registry &registry, Journal &journal, const string &name,
                       const vector<string> &args, vector<string> &lines) {
    if (name == "CREATE") {
        return ops::create(registry, journal, args, lines);
    }
    if (name == "STROKE") {
        return ops::stroke(registry, journal, args, lines);
    }
    if (name == "FILTER") {
        return ops::filter(registry, journal, args, lines);
    }
    if (name == "REMOVE") {
        return ops::remove(registry, journal, args, lines);
    }
    if (name == "ROLLBACK") {
        return ops::rollback(registry, journal, args, lines);
    }
    if (name == "INSPECT") {
        return inspectLayer(registry, args, lines);
    }
    if (name == "RANK") {
        return rankLayers(registry, args, lines);
    }
    return Status::Cmd;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex::split(line);
        if (tokens.empty()) {
            continue;
        }
        const string name = lex::upper(tokens[0]);
        if (name == "EXIT" || name == "QUIT") {
            return 0;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> lines;
        const Status status = dispatch(registry, journal, name, args, lines);
        if (status == Status::Ok) {
            for (const string &text : lines) {
                cout << text << "\n";
            }
        } else {
            cout << "ERR " << statusCode(status) << "\n";
        }
    }
    return 0;
}
