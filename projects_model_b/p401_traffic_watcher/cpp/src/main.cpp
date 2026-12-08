#include "common.hpp"

namespace engine {
using namespace std;

struct TurnResult {
    vector<string> lines;
    bool stop = false;
};

class Session {
public:
    Session() : engine_(registry_, journal_) {}

    TurnResult dispatch(const string &verb,
                        const map<string, string> &params) {
        if (verb == "REGISTER") {
            return TurnResult{engine_.registerSegment(params), false};
        }
        if (verb == "UPDATE") {
            return TurnResult{engine_.updateSegment(params), false};
        }
        if (verb == "REMOVE") {
            return TurnResult{engine_.removeSegment(params), false};
        }
        if (verb == "ROLLBACK") {
            return TurnResult{engine_.rollback(params), false};
        }
        if (verb == "FILTER") {
            return TurnResult{filterSegments(registry_, params), false};
        }
        if (verb == "LEADERBOARD") {
            return TurnResult{leaderboard(registry_, params), false};
        }
        if (verb == "REPORT") {
            return TurnResult{report(params), false};
        }
        if (verb == "EXIT") {
            ensureKeys(params, set<string>{});
            TurnResult end;
            end.stop = true;
            return end;
        }
        throw ProtocolError(Status::Syntax);
    }

private:
    vector<string> report(const map<string, string> &params) {
        ensureKeys(params, set<string>{"id"});
        auto idParam = params.find("id");
        if (idParam != params.end()) {
            string segmentId = decodeId(params, "id");
            const Segment *segment = registry_.get(segmentId);
            if (segment == nullptr) {
                throw ProtocolError(Status::NotFound);
            }
            return vector<string>{reportEntityLine(*segment)};
        }
        vector<Segment> segments = registry_.allSegments();
        string topId = "-";
        if (!segments.empty()) {
            topId = orderedSegments(segments)[0].id;
        }
        return vector<string>{
            aggregateLine(segments, registry_.statusCounts(), topId)};
    }

    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

}  // namespace engine

int main() {
    using namespace std;
    using namespace engine;
    Session session;
    string line;
    while (getline(cin, line)) {
        try {
            ParsedLine parsed;
            if (!parseLine(line, parsed)) {
                continue;
            }
            TurnResult result = session.dispatch(parsed.verb, parsed.params);
            for (const string &text : result.lines) {
                cout << text << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << statusText(error.code) << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
