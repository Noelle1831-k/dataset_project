#include "app.hpp"

#include <iostream>

namespace jigsaw {

class Engine {
public:
    Engine();
    ~Engine();
    bool runLine(const std::string &line);
    void emit(const std::vector<std::string> &lines);
    void fail(const std::string &code);
    bool ready() const;
    void cmdInit(const std::vector<std::string> &args);
    void cmdPlace(const std::vector<std::string> &args);
    void cmdRotate(const std::vector<std::string> &args);
    void cmdHint(const std::vector<std::string> &args);
    void cmdUndo(const std::vector<std::string> &args);
    void cmdState(const std::vector<std::string> &args);
    void cmdStats(const std::vector<std::string> &args);
    void cmdQuery(const std::vector<std::string> &args);
    void queryScalar(const std::vector<std::string> &rest, int kind, const std::string &label);
    void querySlot(const std::vector<std::string> &rest);
    void queryPiece(const std::vector<std::string> &rest);
    void queryRow(const std::vector<std::string> &rest);
    void queryCol(const std::vector<std::string> &rest);
    void queryMisrot(const std::vector<std::string> &rest);
    void queryNeigh(const std::vector<std::string> &rest);
    void queryOrder(const std::vector<std::string> &rest);
    void queryTop(const std::vector<std::string> &rest);

private:
    Board *board;
    History journal;
    int errors;
    int commands;
};

Engine::Engine() {
    board = NULL;
    errors = 0;
    commands = 0;
}

Engine::~Engine() {
    delete board;
    board = NULL;
}

bool Engine::ready() const {
    return board != NULL;
}

void Engine::emit(const std::vector<std::string> &lines) {
    for (std::size_t i = 0; i < lines.size(); ++i) {
        std::cout << lines[i] << "\n";
    }
}

void Engine::fail(const std::string &code) {
    errors += 1;
    std::cout << "ERR " << code << "\n";
}

bool Engine::runLine(const std::string &line) {
    ParsedLine parsed;
    if (!tokenize(line, parsed)) {
        return true;
    }
    commands += 1;
    if (parsed.cmd == "QUIT") {
        return false;
    }
    if (parsed.cmd == "INIT") {
        cmdInit(parsed.args);
    } else if (parsed.cmd == "PLACE") {
        cmdPlace(parsed.args);
    } else if (parsed.cmd == "ROTATE") {
        cmdRotate(parsed.args);
    } else if (parsed.cmd == "HINT") {
        cmdHint(parsed.args);
    } else if (parsed.cmd == "UNDO") {
        cmdUndo(parsed.args);
    } else if (parsed.cmd == "STATE") {
        cmdState(parsed.args);
    } else if (parsed.cmd == "QUERY") {
        cmdQuery(parsed.args);
    } else if (parsed.cmd == "STATS") {
        cmdStats(parsed.args);
    } else {
        fail("BADCMD");
    }
    return true;
}

void Engine::cmdInit(const std::vector<std::string> &args) {
    if (!expectCount(args, 2)) {
        fail("ARGS");
        return;
    }
    bool okRows = false;
    bool okCols = false;
    int rows = parsePositive(args[0], okRows);
    int cols = parsePositive(args[1], okCols);
    if (!okRows || !okCols) {
        fail("ARGS");
        return;
    }
    if (rows > 40 || cols > 40) {
        fail("RANGE");
        return;
    }
    delete board;
    board = createBoard(journal, rows, cols);
    emit({"OK INIT " + intToString(rows * cols)});
}

void Engine::cmdPlace(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!expectCount(args, 4)) {
        fail("ARGS");
        return;
    }
    bool okPid = false;
    bool okRow = false;
    bool okCol = false;
    bool okRot = false;
    int pid = parsePositive(args[0], okPid);
    int row = toInt(args[1], okRow);
    int col = toInt(args[2], okCol);
    if (!okPid || !okRow || !okCol || !isInt(args[3])) {
        fail("ARGS");
        return;
    }
    int rot = parseRotation(args[3], okRot);
    if (!okRot) {
        fail("ROT");
        return;
    }
    std::string code = "";
    if (!doPlace(*board, journal, pid, row, col, rot, code)) {
        fail(code);
        return;
    }
    emit({"OK PLACE " + intToString(pid) + " " + intToString(row) + " " +
          intToString(col) + " " + intToString(rot)});
}

void Engine::cmdRotate(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!expectCount(args, 2)) {
        fail("ARGS");
        return;
    }
    bool okPid = false;
    int pid = parsePositive(args[0], okPid);
    if (!okPid || !isInt(args[1])) {
        fail("ARGS");
        return;
    }
    bool okDelta = false;
    int delta = parseDelta(args[1], okDelta);
    if (!okDelta) {
        fail("ROT");
        return;
    }
    std::string code = "";
    if (!doRotate(*board, journal, pid, delta, code)) {
        fail(code);
        return;
    }
    int next = (board->getPiece(pid)->rot);
    emit({"OK ROTATE " + intToString(pid) + " " + intToString(next)});
}

void Engine::cmdHint(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!expectCount(args, 1)) {
        fail("ARGS");
        return;
    }
    bool okPid = false;
    int pid = parsePositive(args[0], okPid);
    if (!okPid) {
        fail("ARGS");
        return;
    }
    int flag = 0;
    std::string code = "";
    if (!doHint(*board, journal, pid, flag, code)) {
        fail(code);
        return;
    }
    emit({"OK HINT " + intToString(pid) + " " + intToString(flag)});
}

void Engine::cmdUndo(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!expectCount(args, 1)) {
        fail("ARGS");
        return;
    }
    bool okCount = false;
    int count = parsePositive(args[0], okCount);
    if (!okCount) {
        fail(isInt(args[0]) ? "RANGE" : "ARGS");
        return;
    }
    int reverted = journal.replay(*board, count);
    emit({"OK UNDO " + intToString(reverted)});
}

void Engine::cmdState(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!args.empty()) {
        fail("ARGS");
        return;
    }
    emit(renderBoard(*board));
}

void Engine::cmdStats(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (!args.empty()) {
        fail("ARGS");
        return;
    }
    emit(formatStats(*board));
}

void Engine::cmdQuery(const std::vector<std::string> &args) {
    if (!ready()) {
        fail("NOINIT");
        return;
    }
    if (args.empty()) {
        fail("ARGS");
        return;
    }
    std::vector<std::string> rest;
    for (std::size_t i = 1; i < args.size(); ++i) {
        rest.push_back(args[i]);
    }
    std::string kind = args[0];
    for (std::size_t i = 0; i < kind.size(); ++i) {
        if (kind[i] >= 'a' && kind[i] <= 'z') {
            kind[i] = static_cast<char>(kind[i] - 32);
        }
    }
    if (kind == "SLOT") {
        querySlot(rest);
    } else if (kind == "PIECE") {
        queryPiece(rest);
    } else if (kind == "CORRECT") {
        queryScalar(rest, 1, "CORRECT");
    } else if (kind == "EMPTY") {
        queryScalar(rest, 2, "EMPTY");
    } else if (kind == "ROW") {
        queryRow(rest);
    } else if (kind == "COL") {
        queryCol(rest);
    } else if (kind == "MISROT") {
        queryMisrot(rest);
    } else if (kind == "NEIGH") {
        queryNeigh(rest);
    } else if (kind == "ORDER") {
        queryOrder(rest);
    } else if (kind == "TOP") {
        queryTop(rest);
    } else {
        fail("BADCMD");
    }
}

void Engine::queryScalar(const std::vector<std::string> &rest, int kind, const std::string &label) {
    if (!rest.empty()) {
        fail("ARGS");
        return;
    }
    int value = 0;
    if (kind == 1) {
        value = ::jigsaw::queryCorrect(*board);
    } else {
        value = ::jigsaw::queryEmpty(*board);
    }
    emit({"OK QUERY " + label + " " + intToString(value)});
}

void Engine::querySlot(const std::vector<std::string> &rest) {
    if (rest.size() != 2) {
        fail("ARGS");
        return;
    }
    bool okRow = false;
    bool okCol = false;
    int row = toInt(rest[0], okRow);
    int col = toInt(rest[1], okCol);
    if (!okRow || !okCol) {
        fail("ARGS");
        return;
    }
    int owner = 0;
    std::string code = "";
    if (!::jigsaw::querySlot(*board, row, col, owner, code)) {
        fail(code);
        return;
    }
    std::string token = (owner == 0) ? "." : intToString(owner);
    emit({"OK QUERY SLOT " + intToString(row) + " " + intToString(col) + " " + token});
}

void Engine::queryPiece(const std::vector<std::string> &rest) {
    if (rest.size() != 1) {
        fail("ARGS");
        return;
    }
    bool okPid = false;
    int pid = parsePositive(rest[0], okPid);
    if (!okPid) {
        fail("ARGS");
        return;
    }
    Piece piece;
    std::string code = "";
    if (!::jigsaw::queryPiece(*board, pid, piece, code)) {
        fail(code);
        return;
    }
    std::string body = "OK QUERY PIECE ";
    body += intToString(piece.pid) + " " + intToString(piece.homeR) + " ";
    body += intToString(piece.homeC) + " " + intToString(piece.rot) + " ";
    body += intToString(piece.placed);
    emit({body});
}

void Engine::queryRow(const std::vector<std::string> &rest) {
    if (rest.size() != 1) {
        fail("ARGS");
        return;
    }
    bool okRow = false;
    int row = toInt(rest[0], okRow);
    if (!okRow) {
        fail("ARGS");
        return;
    }
    int filled = 0;
    int capacity = 0;
    std::string code = "";
    if (!::jigsaw::queryRow(*board, row, filled, capacity, code)) {
        fail(code);
        return;
    }
    std::string body = "OK QUERY ROW " + intToString(row) + " ";
    body += intToString(filled) + "/" + intToString(capacity);
    emit({body});
}

void Engine::queryCol(const std::vector<std::string> &rest) {
    if (rest.size() != 1) {
        fail("ARGS");
        return;
    }
    bool okCol = false;
    int col = toInt(rest[0], okCol);
    if (!okCol) {
        fail("ARGS");
        return;
    }
    int filled = 0;
    int capacity = 0;
    std::string code = "";
    if (!::jigsaw::queryCol(*board, col, filled, capacity, code)) {
        fail(code);
        return;
    }
    std::string body = "OK QUERY COL " + intToString(col) + " ";
    body += intToString(filled) + "/" + intToString(capacity);
    emit({body});
}

void Engine::queryMisrot(const std::vector<std::string> &rest) {
    if (!rest.empty()) {
        fail("ARGS");
        return;
    }
    std::vector<int> found = scanMisrotated(*board);
    if (found.empty()) {
        emit({"OK QUERY MISROT 0"});
        return;
    }
    emit({"OK QUERY MISROT " + intToString(static_cast<int>(found.size())) +
          " " + joinInts(found, " ")});
}

void Engine::queryNeigh(const std::vector<std::string> &rest) {
    if (rest.size() != 2) {
        fail("ARGS");
        return;
    }
    bool okRow = false;
    bool okCol = false;
    int row = toInt(rest[0], okRow);
    int col = toInt(rest[1], okCol);
    if (!okRow || !okCol) {
        fail("ARGS");
        return;
    }
    if (board->indexOf(row, col) < 0) {
        fail("RANGE");
        return;
    }
    int occupied = scanNeighbours(*board, row, col);
    emit({"OK QUERY NEIGH " + intToString(occupied)});
}

void Engine::queryOrder(const std::vector<std::string> &rest) {
    if (!rest.empty()) {
        fail("ARGS");
        return;
    }
    std::vector<int> ordered = orderedPieces(*board);
    emit({"OK QUERY ORDER " + joinInts(ordered, " ")});
}

void Engine::queryTop(const std::vector<std::string> &rest) {
    if (rest.size() != 1) {
        fail("ARGS");
        return;
    }
    bool okLimit = false;
    int limit = parseNonneg(rest[0], okLimit);
    if (!okLimit) {
        fail("ARGS");
        return;
    }
    std::vector<int> kept = topKByRotation(*board, limit);
    if (kept.empty()) {
        emit({"OK QUERY TOP -"});
        return;
    }
    emit({"OK QUERY TOP " + joinInts(kept, " ")});
}

}  // namespace jigsaw

int main() {
    jigsaw::Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!engine.runLine(line)) {
            break;
        }
    }
    return 0;
}
