#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 Board::*member_for(const string& key) {
    if (key == "placed") {
        return &Board::placed;
    }
    if (key == "moves") {
        return &Board::moves;
    }
    if (key == "elapsed") {
        return &Board::elapsed;
    }
    if (key == "hints") {
        return &Board::hints;
    }
    return nullptr;
}

}  // namespace

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

std::vector<std::string> OperationEngine::register_board(const std::string& board_id,
                                                         i64 difficulty, i64 pieces) {
    if (registry_.get(board_id) != nullptr) {
        fail(Status::Duplicate);
    }
    Board board = make_board(board_id, difficulty, pieces);
    journal_.capture(registry_);
    if (!registry_.add(board)) {
        fail(Status::Duplicate);
    }
    return {"OK REGISTER id=" + board_id + " pieces=" + to_string(pieces) +
            " difficulty=" + to_string(difficulty)};
}

std::vector<std::string> OperationEngine::update(const std::string& board_id,
                                                 const std::vector<UpdateField>& fields) {
    Board* board = registry_.get(board_id);
    if (board == nullptr) {
        fail(Status::NotFound);
    }
    for (const UpdateField& field : fields) {
        if (field.key == "placed" && field.value > board->pieces) {
            fail(Status::Range);
        }
    }
    for (const UpdateField& field : fields) {
        i64 Board::*member = member_for(field.key);
        if (member == nullptr) {
            fail(Status::BadArg);
        }
        if (field.value < board->*member) {
            fail(Status::Range);
        }
    }
    const bool was_complete = board->complete();
    journal_.capture(registry_);
    for (const UpdateField& field : fields) {
        i64 Board::*member = member_for(field.key);
        board->*member = field.value;
    }
    vector<string> lines = {render_board(*board)};
    if (board->complete() && !was_complete) {
        lines.push_back("ALERT id=" + board_id + " code=COMPLETE");
    }
    return lines;
}

std::vector<std::string> OperationEngine::remove(const std::string& board_id) {
    if (registry_.get(board_id) == nullptr) {
        fail(Status::NotFound);
    }
    journal_.capture(registry_);
    registry_.remove(board_id);
    return {"OK REMOVE id=" + board_id};
}

std::vector<std::string> OperationEngine::rollback(i64 steps) {
    const i64 applied = journal_.rollback(registry_, steps);
    return {"OK ROLLBACK steps=" + to_string(applied)};
}

}  // namespace engine
