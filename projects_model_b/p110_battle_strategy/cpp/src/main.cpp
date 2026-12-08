#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> kReportKeys = {"id", "side", "zone", "top"};

string toUpper(const string &text) {
    string result = text;
    for (char &ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

}  // namespace

class BattleCli {
public:
    Registry registry;
    JournalLog journal;
    OperationEngine engine;

    BattleCli() : registry(), journal(), engine(registry, journal) {}

    vector<string> report(const vector<string> &args);
    bool runLine(const string &line, vector<string> &out);
};

vector<string> BattleCli::report(const vector<string> &args) {
    if (!registry.initialized()) {
        throw EngineError("STATE");
    }
    if (args.empty()) {
        return boardDigest(registry);
    }
    const vector<Field> fields = parseFields(args, kReportKeys);
    const string *uid = nullptr;
    const string *side = nullptr;
    const string *sideText = nullptr;
    const string *zoneText = nullptr;
    const string *topText = nullptr;
    for (const Field &field : fields) {
        if (field.key == "id") {
            uid = &field.value;
        } else if (field.key == "side") {
            sideText = &field.value;
        } else if (field.key == "zone") {
            zoneText = &field.value;
        } else if (field.key == "top") {
            topText = &field.value;
        }
    }
    if (sideText != nullptr) {
        static const vector<string> sides = {"BLUE", "RED"};
        decodeEnum(*sideText, sides);
        side = sideText;
    }
    const int zone = zoneText == nullptr ? 0
        : static_cast<int>(decodeInt(*zoneText, 1, registry.zones));
    const int limit = topText == nullptr ? 0
        : static_cast<int>(decodeInt(*topText, 1, MAX_UNITS));
    if (uid != nullptr) {
        registry.requireUnit(*uid);
    }
    const vector<Unit> rows = topK(filterUnits(registry.activeUnits(), side, zone, uid), limit);
    return renderUnits(rows);
}

bool BattleCli::runLine(const string &line, vector<string> &out) {
    const vector<string> tokens = splitLine(line);
    if (tokens.empty()) {
        return false;
    }
    const string head = toUpper(tokens[0]);
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (head == "EXIT" || head == "QUIT") {
        if (!args.empty()) {
            throw EngineError("SYNTAX");
        }
        return true;
    }
    vector<string> lines;
    if (head == "INIT") {
        lines = engine.initialize(args);
    } else if (head == "DEPLOY") {
        lines = engine.deploy(args);
    } else if (head == "MOVE") {
        lines = engine.move(args);
    } else if (head == "STRIKE") {
        lines = engine.strike(args);
    } else if (head == "ADVANCE") {
        lines = engine.advance(args);
    } else if (head == "UNDO") {
        lines = engine.undo(args);
    } else if (head == "REPORT") {
        lines = report(args);
    } else {
        throw EngineError("SYNTAX");
    }
    for (const string &text : lines) {
        out.push_back(text);
    }
    return false;
}

}  // namespace engine

int main() {
    using namespace engine;
    BattleCli cli;
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        try {
            const bool stop = cli.runLine(line, out);
            if (stop) {
                break;
            }
        } catch (const EngineError &error) {
            out.push_back("ERR " + error.code);
        }
    }
    for (const string &text : out) {
        cout << text << '\n';
    }
    return 0;
}
