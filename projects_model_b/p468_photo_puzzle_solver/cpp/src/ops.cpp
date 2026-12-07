#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> syntaxError() { return {"ERR SYNTAX"}; }
vector<string> argError() { return {"ERR ARG"}; }

vector<string> registerPiece(Registry &registry, Journal &journal, const Args &args) {
    if (!hasExactKeys(args, {"id", "slot", "rot", "cat"})) return syntaxError();
    string id = args.fields.at("id");
    string cat = args.fields.at("cat");
    bool slotOk = false;
    bool rotOk = false;
    int slot = parseInt(args.fields.at("slot"), 1, 999, slotOk);
    int rot = parseInt(args.fields.at("rot"), 0, 3, rotOk);
    if (!validName(id) || !validName(cat) || !slotOk || !rotOk) return argError();
    if (registry.find(id) != nullptr) return {"ERR DUP"};
    journal.record(registry);
    registry.add(makePiece(id, cat, slot, rot));
    return {"OK REGISTER id=" + id + " pieces=" + to_string(registry.size())};
}

vector<string> placePiece(Registry &registry, Journal &journal, const Args &args) {
    if (!hasExactKeys(args, {"id", "slot", "rot"})) return syntaxError();
    string id = args.fields.at("id");
    bool slotOk = false;
    bool rotOk = false;
    int slot = parseInt(args.fields.at("slot"), 1, 999, slotOk);
    int rot = parseInt(args.fields.at("rot"), 0, 3, rotOk);
    if (!validName(id) || !slotOk || !rotOk) return argError();
    Piece *piece = registry.find(id);
    if (piece == nullptr) return {"ERR NOT_FOUND"};
    Piece *other = registry.occupant(slot);
    if (other != nullptr && other->id != id) return {"ERR OCCUPIED"};
    journal.record(registry);
    registry.place(*piece, slot, rot);
    return {"OK PLACE id=" + id + " slot=" + to_string(slot) + " rot=" + to_string(rot) +
            " state=" + pieceState(*piece) + " fit=" + to_string(pieceFit(*piece))};
}

vector<string> rotatePiece(Registry &registry, Journal &journal, const Args &args) {
    if (!hasExactKeys(args, {"id", "by"})) return syntaxError();
    string id = args.fields.at("id");
    bool turnsOk = false;
    int turns = parseInt(args.fields.at("by"), 1, 3, turnsOk);
    if (!validName(id) || !turnsOk) return argError();
    Piece *piece = registry.find(id);
    if (piece == nullptr) return {"ERR NOT_FOUND"};
    journal.record(registry);
    piece->rot = (piece->rot + turns) % 4;
    piece->turns += 1;
    return {"OK ROTATE id=" + id + " rot=" + to_string(piece->rot) + " turns=" + to_string(piece->turns) +
            " fit=" + to_string(pieceFit(*piece))};
}

vector<string> hintPiece(Registry &registry, Journal &journal, const Args &args) {
    if (!hasExactKeys(args, {"id"})) return syntaxError();
    string id = args.fields.at("id");
    if (!validName(id)) return argError();
    Piece *piece = registry.find(id);
    if (piece == nullptr) return {"ERR NOT_FOUND"};
    if (pieceState(*piece) == "solved") return {"ERR SOLVED"};
    journal.record(registry);
    piece->hints += 1;
    return {"OK HINT id=" + id + " slot=" + to_string(piece->targetSlot) + " rot=" +
            to_string(piece->targetRot) + " hints=" + to_string(piece->hints)};
}

vector<string> rollbackPieces(Registry &registry, Journal &journal, const Args &args) {
    if (!hasExactKeys(args, {"n"})) return syntaxError();
    bool countOk = false;
    int count = parseInt(args.fields.at("n"), 1, 100, countOk);
    if (!countOk) return argError();
    if (!journal.canRollback(count)) return {"ERR RANGE"};
    int remain = journal.rollback(registry, count);
    return {"OK ROLLBACK n=" + to_string(count) + " depth=" + to_string(remain) +
            " pieces=" + to_string(registry.size())};
}
}

OpsResult engine::handleMutation(Registry &registry, Journal &journal, const string &cmd, const Args &args) {
    OpsResult result;
    result.handled = true;
    if (cmd == "REGISTER") result.lines = registerPiece(registry, journal, args);
    else if (cmd == "PLACE") result.lines = placePiece(registry, journal, args);
    else if (cmd == "ROTATE") result.lines = rotatePiece(registry, journal, args);
    else if (cmd == "HINT") result.lines = hintPiece(registry, journal, args);
    else if (cmd == "ROLLBACK") result.lines = rollbackPieces(registry, journal, args);
    else result.handled = false;
    return result;
}
