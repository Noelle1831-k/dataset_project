#include "common.hpp"

namespace engine {
using namespace std;

namespace {
vector<string> error(const string& code) {
    return {"ERR " + code};
}

string upper(string text) {
    for (char& ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

vector<string> handle_query(const vector<string>& tail, OperationEngine& engine);

vector<string> handle_tokens(const vector<string>& tokens, OperationEngine& engine, bool& stop) {
    stop = false;
    if (tokens.empty()) return {};
    string command = upper(tokens[0]);
    vector<string> tail(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {"BYE"};
    }
    if (command == "INIT") {
        map<string, string> params;
        if (!parse_kv(tail, {"w", "h", "start", "exit"}, {"w", "h", "start", "exit"}, params)) {
            return error("INIT_ARGS");
        }
        i64 width = 0, height = 0;
        Pos start, exit_pos;
        if (decode_int(params["w"], 0, INT_LIMIT, width) != Status::Ok ||
            decode_int(params["h"], 0, INT_LIMIT, height) != Status::Ok ||
            decode_pair(params["start"], -INT_LIMIT, INT_LIMIT, start) != Status::Ok ||
            decode_pair(params["exit"], -INT_LIMIT, INT_LIMIT, exit_pos) != Status::Ok) {
            return error("INIT_ARGS");
        }
        string reason = engine.initialize(static_cast<int>(width), static_cast<int>(height),
                                          start, exit_pos);
        if (!reason.empty()) return error(reason);
        ostringstream line;
        line << "OK INIT w=" << width << " h=" << height << " start=" << start.first
             << "," << start.second << " exit=" << exit_pos.first << "," << exit_pos.second;
        return {line.str()};
    }
    if (command == "PLACE") {
        map<string, string> params;
        if (!parse_kv(tail, {"r", "c"}, {"r", "c"}, params)) return error("PLACE_ARGS");
        i64 row = 0, col = 0;
        if (decode_int(params["r"], -INT_LIMIT, INT_LIMIT, row) != Status::Ok ||
            decode_int(params["c"], -INT_LIMIT, INT_LIMIT, col) != Status::Ok) {
            return error("PLACE_ARGS");
        }
        PlaceResult result = engine.place(static_cast<int>(row), static_cast<int>(col));
        if (!result.error.empty()) return error(result.error);
        ostringstream line;
        line << "OK PLACE id=" << result.block_id << " r=" << row << " c=" << col
             << " blocks=" << engine.registry().count();
        return {line.str()};
    }
    if (command == "MOVE") {
        map<string, string> params;
        if (!parse_kv(tail, {"dir"}, {"dir"}, params)) return error("MOVE_ARGS");
        MoveResult result = engine.move(params["dir"]);
        if (!result.error.empty()) return error(result.error);
        ostringstream line;
        line << "OK MOVE r=" << result.row << " c=" << result.col
             << " shifted=" << result.shifted << " moves=" << engine.board().moves
             << " status=" << engine.board().status;
        return {line.str()};
    }
    if (command == "UNDO") {
        map<string, string> params;
        if (!parse_kv(tail, {"n"}, {}, params)) return error("UNDO_ARGS");
        int count = 1;
        if (params.count("n") != 0) {
            i64 decoded = 0;
            if (decode_int(params["n"], 1, MAX_UNDO, decoded) != Status::Ok) {
                return error("UNDO_ARGS");
            }
            count = static_cast<int>(decoded);
        }
        UndoResult result = engine.undo(count);
        if (!result.error.empty()) return error(result.error);
        ostringstream line;
        line << "OK UNDO reverted=" << result.actual << " moves=" << engine.board().moves
             << " status=" << engine.board().status;
        return {line.str()};
    }
    if (command == "STATE") {
        if (!tail.empty()) return error("SYNTAX");
        if (!engine.ready()) return error("NO_INIT");
        vector<BlockView> blocks = sorted_blocks(engine.registry());
        vector<string> lines = {render_state_header(engine.board(), static_cast<int>(blocks.size()))};
        for (const BlockView& view : blocks) {
            ostringstream line;
            line << "BLOCK id=" << view.id << " r=" << view.row << " c=" << view.col;
            lines.push_back(line.str());
        }
        ostringstream end;
        end << "END blocks=" << blocks.size();
        lines.push_back(end.str());
        return lines;
    }
    if (command == "QUERY") return handle_query(tail, engine);
    if (command == "REPORT") {
        if (!tail.empty()) return error("SYNTAX");
        if (!engine.ready()) return error("NO_INIT");
        return render_report(engine.board(), engine.journal(), engine.registry().count());
    }
    return error("UNKNOWN_CMD");
}

vector<string> handle_query(const vector<string>& tail, OperationEngine& engine) {
    if (tail.empty()) return error("QUERY_ARGS");
    if (!engine.ready()) return error("NO_INIT");
    string mode = upper(tail[0]);
    vector<string> rest(tail.begin() + 1, tail.end());
    if (mode == "CELL") {
        map<string, string> params;
        if (!parse_kv(rest, {"r", "c"}, {"r", "c"}, params)) return error("QUERY_ARGS");
        i64 row = 0, col = 0;
        if (decode_int(params["r"], -INT_LIMIT, INT_LIMIT, row) != Status::Ok ||
            decode_int(params["c"], -INT_LIMIT, INT_LIMIT, col) != Status::Ok) {
            return error("QUERY_ARGS");
        }
        ostringstream line;
        line << "CELL r=" << row << " c=" << col << " type="
             << cell_kind(engine.board(), engine.registry(),
                          static_cast<int>(row), static_cast<int>(col));
        return {line.str()};
    }
    if (mode == "NEAR") {
        map<string, string> params;
        if (!parse_kv(rest, {"r", "c", "radius", "k"}, {"r", "c", "radius", "k"}, params)) {
            return error("QUERY_ARGS");
        }
        i64 row = 0, col = 0, radius = 0, limit = 0;
        if (decode_int(params["r"], -INT_LIMIT, INT_LIMIT, row) != Status::Ok ||
            decode_int(params["c"], -INT_LIMIT, INT_LIMIT, col) != Status::Ok ||
            decode_int(params["radius"], 0, MAX_RADIUS, radius) != Status::Ok ||
            decode_int(params["k"], 1, MAX_TOP, limit) != Status::Ok) {
            return error("QUERY_ARGS");
        }
        int r = static_cast<int>(row), c = static_cast<int>(col);
        if (!in_bounds(engine.board(), r, c)) return error("QUERY_BOUNDS");
        vector<BlockView> found = near_blocks(engine.registry(), r, c,
                                               static_cast<int>(radius),
                                               static_cast<int>(limit));
        ostringstream head;
        head << "NEAR center=" << r << "," << c << " radius=" << radius
             << " count=" << found.size();
        vector<string> lines = {head.str()};
        for (const BlockView& view : found) {
            ostringstream line;
            line << "BLOCK id=" << view.id << " r=" << view.row << " c=" << view.col
                 << " d=" << view.distance;
            lines.push_back(line.str());
        }
        lines.push_back("END count=" + to_string(found.size()));
        return lines;
    }
    if (mode == "TOP") {
        map<string, string> params;
        if (!parse_kv(rest, {"k", "by"}, {"k", "by"}, params)) return error("QUERY_ARGS");
        i64 limit = 0;
        if (decode_int(params["k"], 1, MAX_TOP, limit) != Status::Ok) {
            return error("QUERY_ARGS");
        }
        string key = upper(params["by"]);
        for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key != "row" && key != "col") return error("QUERY_ARGS");
        vector<BlockView> found = top_blocks(engine.registry(), key, static_cast<int>(limit));
        ostringstream head;
        head << "TOP k=" << limit << " by=" << key << " count=" << found.size();
        vector<string> lines = {head.str()};
        for (const BlockView& view : found) {
            ostringstream line;
            line << "BLOCK id=" << view.id << " r=" << view.row << " c=" << view.col;
            lines.push_back(line.str());
        }
        lines.push_back("END count=" + to_string(found.size()));
        return lines;
    }
    return error("QUERY_MODE");
}
}
}

int main() {
    using namespace engine;
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize_line(raw);
        if (tokens.empty()) continue;
        bool stop = false;
        vector<string> lines = handle_tokens(tokens, engine, stop);
        for (const string& line : lines) cout << line << '\n';
        if (stop) break;
    }
    return 0;
}
