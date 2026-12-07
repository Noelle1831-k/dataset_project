#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static const vector<string> REGISTER_KEYS = {"id", "row", "col", "edges"};
static const vector<string> PLACE_KEYS = {"id", "rot"};
static const vector<string> ROTATE_KEYS = {"id", "steps"};
static const vector<string> REMOVE_KEYS = {"id"};
static const vector<string> ROLLBACK_KEYS = {"k"};

static OperationResult failure(Status status) {
    OperationResult result;
    result.status = status;
    return result;
}

static OperationResult statusResult(const Piece &piece, const string &kind) {
    OperationResult result;
    result.kind = kind;
    result.id = piece.id;
    result.rot = piece.rot;
    result.fit = piece.fit;
    result.grade = gradeOf(piece.fit);
    return result;
}

Operations::Operations(Registry &repo, Journal &journal) : repo_(repo), journal_(journal) {}

OperationResult Operations::registerPiece(const Command &cmd) {
    if (strayKey(cmd, REGISTER_KEYS)) {
        return failure(Status::BadArg);
    }
    i64 id = 0;
    i64 row = 0;
    i64 col = 0;
    Status status = argInt(cmd, "id", 1, 9999, id);
    if (status == Status::Ok) {
        status = argInt(cmd, "row", 0, 49, row);
    }
    if (status == Status::Ok) {
        status = argInt(cmd, "col", 0, 49, col);
    }
    Piece edges;
    if (status == Status::Ok) {
        status = argEdges(cmd, "edges", edges);
    }
    if (status != Status::Ok) {
        return failure(status);
    }
    const Piece piece = buildPiece(id, row, col, edges);
    status = repo_.add(piece);
    if (status != Status::Ok) {
        return failure(status);
    }
    OperationResult result;
    result.kind = "REGISTER";
    result.id = id;
    result.row = row;
    result.col = col;
    return result;
}

OperationResult Operations::place(const Command &cmd) {
    if (strayKey(cmd, PLACE_KEYS)) {
        return failure(Status::BadArg);
    }
    i64 id = 0;
    i64 rot = 0;
    Status status = argInt(cmd, "id", 1, 9999, id);
    if (status == Status::Ok) {
        status = argIntDefault(cmd, "rot", 0, 3, 0, rot);
    }
    if (status != Status::Ok) {
        return failure(status);
    }
    Piece *piece = repo_.get(id);
    if (piece == nullptr) {
        return failure(Status::UnknownId);
    }
    if (piece->placed) {
        return failure(Status::AlreadyPlaced);
    }
    journal_.record(piece->id, *piece);
    piece->rot = rot;
    repo_.mark(*piece, true);
    piece->fit = evaluateFit(*piece, repo_);
    return statusResult(*piece, "PLACE");
}

OperationResult Operations::rotate(const Command &cmd) {
    if (strayKey(cmd, ROTATE_KEYS)) {
        return failure(Status::BadArg);
    }
    i64 id = 0;
    i64 steps = 0;
    Status status = argInt(cmd, "id", 1, 9999, id);
    if (status == Status::Ok) {
        status = argInt(cmd, "steps", 1, 3, steps);
    }
    if (status != Status::Ok) {
        return failure(status);
    }
    Piece *piece = repo_.get(id);
    if (piece == nullptr) {
        return failure(Status::UnknownId);
    }
    if (!piece->placed) {
        return failure(Status::NotPlaced);
    }
    journal_.record(piece->id, *piece);
    piece->rot = (piece->rot + steps) % 4;
    piece->fit = evaluateFit(*piece, repo_);
    return statusResult(*piece, "ROTATE");
}

OperationResult Operations::remove(const Command &cmd) {
    if (strayKey(cmd, REMOVE_KEYS)) {
        return failure(Status::BadArg);
    }
    i64 id = 0;
    Status status = argInt(cmd, "id", 1, 9999, id);
    if (status != Status::Ok) {
        return failure(status);
    }
    Piece *piece = repo_.get(id);
    if (piece == nullptr) {
        return failure(Status::UnknownId);
    }
    if (!piece->placed) {
        return failure(Status::NotPlaced);
    }
    journal_.record(piece->id, *piece);
    repo_.mark(*piece, false);
    piece->fit = 0;
    OperationResult result;
    result.kind = "REMOVE";
    result.id = id;
    return result;
}

OperationResult Operations::rollback(const Command &cmd) {
    if (strayKey(cmd, ROLLBACK_KEYS)) {
        return failure(Status::BadArg);
    }
    i64 count = 0;
    Status status = argInt(cmd, "k", 1, 256, count);
    if (status != Status::Ok) {
        return failure(status);
    }
    if (journal_.size() == 0) {
        return failure(Status::NoHistory);
    }
    const i64 applied = journal_.undo(repo_, count);
    OperationResult result;
    result.kind = "ROLLBACK";
    result.applied = applied;
    result.remaining = journal_.size();
    return result;
}

} // namespace engine
