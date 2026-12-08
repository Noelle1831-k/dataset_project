#include "common.hpp"
#include <iostream>
#include <string>
using namespace std;
using namespace engine;

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        const InputLine parsed = splitLine(line);
        if (parsed.blank) {
            continue;
        }
        vector<string> output;
        bool stop = false;
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            stop = true;
        } else if (parsed.command == "REGISTER") {
            output = engine.registerRun(parsed.tokens);
        } else if (parsed.command == "UPDATE") {
            output = engine.updateRun(parsed.tokens);
        } else if (parsed.command == "REMOVE") {
            output = engine.removeRun(parsed.tokens);
        } else if (parsed.command == "ROLLBACK") {
            output = engine.rollback(parsed.tokens);
        } else if (parsed.command == "FILTER") {
            FieldSet fields;
            if (!parseFields(parsed.tokens, fields) ||
                !exactFields(fields, {"car", "min_score"})) {
                output = {"ERR ARG"};
            } else {
                i64 minimum = 0;
                const bool ok = parseIntStrict(fields.values.at("min_score"), 0, 1000000, minimum);
                const string car = fields.values.at("car");
                if (!ok || (car != "all" && !validCar(car))) {
                    output = {"ERR BAD_ARG"};
                } else {
                    output = renderFilter(filterRuns(engine.registry.allRuns(), car, minimum));
                }
            }
        } else if (parsed.command == "LEADERBOARD") {
            FieldSet fields;
            if (!parseFields(parsed.tokens, fields) || !exactFields(fields, {"top"})) {
                output = {"ERR ARG"};
            } else {
                i64 top = 0;
                if (!parseIntStrict(fields.values.at("top"), 1, 20, top)) {
                    output = {"ERR BAD_ARG"};
                } else {
                    output = renderBoard(leaderboard(engine.registry.allRuns(), static_cast<size_t>(top)));
                }
            }
        } else if (parsed.command == "REPORT") {
            FieldSet fields;
            if (!parseFields(parsed.tokens, fields) || !exactFields(fields, {})) {
                output = {"ERR ARG"};
            } else {
                output = {renderReport(summarize(engine.registry.allRuns()))};
            }
        } else {
            output = {"ERR CMD"};
        }
        for (const string &entry : output) {
            cout << entry << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
