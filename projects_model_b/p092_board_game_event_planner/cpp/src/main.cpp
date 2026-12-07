#include "common.hpp"

#include <exception>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

namespace {
vector<string> renderReport(Repository &repository, SearchEngine &search,
                            const map<string, string> &fields) {
    lexRequireFields(fields, {"event"}, {"maxcomplexity", "maxminutes"});
    Event &event = repository.event(lexWord(fields.at("event")));
    const i64 maxComplexity =
        fields.count("maxcomplexity") != 0
            ? lexInt(fields.at("maxcomplexity"), 1, 5)
            : 5;
    const i64 maxMinutes =
        fields.count("maxminutes") != 0
            ? lexInt(fields.at("maxminutes"), 1, 600)
            : 600;
    const Summary summary = metEvaluate(event);
    const vector<Game> games =
        search.eligibleGames(repository, event, maxComplexity, maxMinutes);
    vector<string> lines = metRenderSummary(event, summary);
    const vector<string> recs = search.renderRecommendations(event.id, games);
    lines.insert(lines.end(), recs.begin(), recs.end());
    const vector<Plan> top = search.topSessions(event);
    const vector<string> topLines = search.renderTop(event.id, top);
    lines.insert(lines.end(), topLines.begin(), topLines.end());
    return lines;
}

vector<string> dispatch(Repository &repository, OperationEngine &operations,
                        SearchEngine &search, const string &name,
                        const map<string, string> &fields) {
    if (name == "EVENT") {
        return operations.createEvent(fields);
    }
    if (name == "GAME") {
        return operations.createGame(fields);
    }
    if (name == "JOIN") {
        return operations.join(fields);
    }
    if (name == "PLAN") {
        return operations.plan(fields);
    }
    if (name == "CANCEL") {
        return operations.cancel(fields);
    }
    if (name == "REPORT") {
        return renderReport(repository, search, fields);
    }
    if (name == "UNDO") {
        return operations.undo(fields);
    }
    throw ProtocolFault(Status::UnknownCommand);
}
}  // namespace

int engine::runCli(istream &input, ostream &output) {
    Repository repository;
    JournalLog journal;
    OperationEngine operations(repository, journal);
    SearchEngine search;
    string raw;
    while (getline(input, raw)) {
        vector<string> tokens = lexSplit(raw);
        if (tokens.empty()) {
            continue;
        }
        try {
            LexedCommand command = lexDecode(tokens);
            if (command.name == "EXIT" || command.name == "QUIT") {
                break;
            }
            vector<string> lines =
                dispatch(repository, operations, search, command.name,
                         command.fields);
            for (const string &line : lines) {
                output << line << '\n';
            }
        } catch (const ProtocolFault &fault) {
            output << "ERR " << statusCode(fault.status) << '\n';
        } catch (const exception &) {
            output << "ERR BAD_ARG\n";
        }
    }
    return 0;
}

int main() {
    return engine::runCli(cin, cout);
}
