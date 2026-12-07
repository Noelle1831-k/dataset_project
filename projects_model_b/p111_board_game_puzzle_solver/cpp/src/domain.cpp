#include "common.hpp"
using namespace std;
using namespace engine;

int engine::kind_multiplier(Kind kind) {
    if (kind == Kind::Bonus) {
        return 2;
    }
    if (kind == Kind::Trap) {
        return -1;
    }
    return 1;
}

string engine::kind_text(Kind kind) {
    if (kind == Kind::Bonus) {
        return "BONUS";
    }
    if (kind == Kind::Trap) {
        return "TRAP";
    }
    return "TILE";
}

string engine::status_text(Status status) {
    return status == Status::Played ? "PLAYED" : "STAGED";
}

int engine::status_code(Status status) {
    return status == Status::Played ? 1 : 0;
}

Kind engine::parse_kind_text(const string &text) {
    string upper = text;
    transform(upper.begin(), upper.end(), upper.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (upper == "TILE") {
        return Kind::Tile;
    }
    if (upper == "BONUS") {
        return Kind::Bonus;
    }
    if (upper == "TRAP") {
        return Kind::Trap;
    }
    throw InputError("BOUNDS");
}

i64 engine::points_for(const Piece &piece) {
    return static_cast<i64>(piece.value) * kind_multiplier(piece.kind);
}

Piece engine::make_piece(const string &id, int x, int y, int value, int cost,
                         Kind kind) {
    Piece piece;
    piece.id = id;
    piece.x = x;
    piece.y = y;
    piece.value = value;
    piece.cost = cost;
    piece.kind = kind;
    piece.status = Status::Staged;
    return piece;
}

void engine::check_invariants(const Piece &piece, int rows, int cols) {
    if (piece.x < 0 || piece.x >= rows || piece.y < 0 || piece.y >= cols ||
        piece.value < 1 || piece.value > 999 || piece.cost < 1 ||
        piece.cost > 200) {
        throw InputError("BOUNDS");
    }
}
