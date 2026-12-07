#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(const vector<string> &tokens, OperationEngine &engine) {
    string command = lex_command(tokens[0]);
    if (command == "CREATE") {
        lex_arity(tokens, 5);
        string canvas_id = lex_id(tokens[1]);
        int width = lex_uint(tokens[2], MAX_SIDE);
        int height = lex_uint(tokens[3], MAX_SIDE);
        int background = lex_uint(tokens[4], MAX_COLOR);
        Canvas &canvas = engine.create(canvas_id, width, height, background);
        return {met_render_create(canvas)};
    }
    if (command == "PLACE") {
        lex_arity(tokens, 7);
        string canvas_id = lex_id(tokens[1]);
        string image_id = lex_id(tokens[2]);
        int x = lex_uint(tokens[3], MAX_SIDE);
        int y = lex_uint(tokens[4], MAX_SIDE);
        int w = lex_uint(tokens[5], MAX_SIDE);
        int h = lex_uint(tokens[6], MAX_SIDE);
        Placement &placement = engine.place(canvas_id, image_id, x, y, w, h);
        return {met_render_place(canvas_id, placement)};
    }
    if (command == "ADJUST") {
        lex_arity(tokens, 5);
        string canvas_id = lex_id(tokens[1]);
        string image_id = lex_id(tokens[2]);
        string field = lex_field(tokens[3]);
        int maximum = MAX_SIDE;
        if (field == "rotation") {
            maximum = 270;
        } else if (field == "border") {
            maximum = MAX_BORDER;
        }
        int value = lex_uint(tokens[4], maximum);
        engine.adjust(canvas_id, image_id, field, value);
        return {met_render_adjust(canvas_id, image_id, field, value)};
    }
    if (command == "REMOVE") {
        lex_arity(tokens, 3);
        string canvas_id = lex_id(tokens[1]);
        string image_id = lex_id(tokens[2]);
        engine.remove(canvas_id, image_id);
        return {"OK REMOVE " + canvas_id + " " + image_id};
    }
    if (command == "ROLLBACK") {
        lex_arity(tokens, 3);
        string canvas_id = lex_id(tokens[1]);
        int steps = lex_uint(tokens[2], MAX_STEPS);
        int count = engine.rollback(canvas_id, steps);
        ostringstream out;
        out << "OK ROLLBACK " << canvas_id << " steps=" << steps << " images=" << count;
        return {out.str()};
    }
    if (command == "FILTER") {
        if (tokens.size() < 2) {
            throw EngineError("SYNTAX");
        }
        string canvas_id = lex_id(tokens[1]);
        Canvas &canvas = reg_canvas(engine.repository(), canvas_id);
        vector<string> options(tokens.begin() + 2, tokens.end());
        FilterSpec spec = srch_parse(options);
        vector<const Placement *> chosen = srch_select(canvas, spec);
        vector<string> lines;
        lines.push_back("COUNT " + to_string(chosen.size()));
        for (const Placement *placement : chosen) {
            lines.push_back(met_render_item(*placement));
        }
        return lines;
    }
    if (command == "REPORT") {
        lex_arity(tokens, 2);
        string canvas_id = lex_id(tokens[1]);
        Canvas &canvas = reg_canvas(engine.repository(), canvas_id);
        return {met_render_report(canvas_id, met_calculate(canvas), canvas.background)};
    }
    throw EngineError("SYNTAX");
}

}  // namespace

int main() {
    Registry registry;
    OperationEngine engine(registry);
    vector<string> output;
    string raw;
    bool finished = false;
    while (getline(cin, raw)) {
        vector<string> tokens = lex_tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                finished = true;
                break;
            }
            output.push_back("ERR SYNTAX");
            continue;
        }
        try {
            vector<string> lines = dispatch(tokens, engine);
            for (const string &line : lines) {
                output.push_back(line);
            }
        } catch (const EngineError &fault) {
            output.push_back("ERR " + fault.code);
        }
    }
    (void)finished;
    for (const string &line : output) {
        cout << line << '\n';
    }
    return 0;
}
