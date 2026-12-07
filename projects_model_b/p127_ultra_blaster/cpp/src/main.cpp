#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> handle(const Tokenized &token, OperationEngine &engine,
                             MetricsCalculator &metrics) {
    vector<string> lines;
    if (token.command == "INIT") {
        lines.push_back(engine.init(token.args));
    } else if (token.command == "DEPLOY") {
        lines.push_back(engine.deploy(token.args));
    } else if (token.command == "FIRE") {
        lines.push_back(engine.fire(token.args));
    } else if (token.command == "BOOST") {
        lines.push_back(engine.boost(token.args));
    } else if (token.command == "STEP") {
        lines.push_back(engine.step(token.args));
    } else if (token.command == "UNDO") {
        lines.push_back(engine.undo(token.args));
    } else if (token.command == "REPORT") {
        if (!engine.active) {
            throw LexError("ERR STATE");
        }
        Query query(token.args);
        vector<Enemy> enemies = engine.registry.ordered();
        vector<Enemy> matching = query.matches(enemies);
        vector<Enemy> selected = query.select(enemies);
        MetricsSummary summary = metrics.summarize(enemies);
        lines.push_back(metrics.header(engine.world, summary,
                                      static_cast<i64>(matching.size()),
                                      static_cast<i64>(selected.size())));
        for (const Enemy &enemy : selected) {
            lines.push_back(metrics.row(enemy));
        }
    } else {
        lines.push_back("ERR UNKNOWN");
    }
    return lines;
}

int main() {
    OperationEngine engine;
    MetricsCalculator metrics;
    string line;
    while (getline(cin, line)) {
        Tokenized token;
        try {
            if (!tokenize(line, token)) {
                continue;
            }
            if (token.command == "EXIT" || token.command == "QUIT") {
                break;
            }
            for (const string &response : handle(token, engine, metrics)) {
                cout << response << "\n";
            }
        } catch (const LexError &error) {
            cout << error.what() << "\n";
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
