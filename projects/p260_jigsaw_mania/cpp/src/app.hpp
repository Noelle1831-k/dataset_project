#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace jigsaw {

const int ACTION_PLACE = 1;
const int ACTION_ROTATE = 2;
const int ACTION_HINT = 3;

struct Piece {
    int pid;
    int homeR;
    int homeC;
    int rot;
    int placed;
    int locked;
    Piece();
    Piece(int id, int r, int c);
    bool isCorrect() const;
    bool atHome(int rows, int cols) const;
};

struct Board {
    int rows;
    int cols;
    int total;
    std::vector<int> slots;
    std::vector<Piece> pieces;
    Board(int r, int c);
    int indexOf(int row, int col) const;
    Piece *getPiece(int pid);
    const Piece *getPiece(int pid) const;
    int slotOwner(int row, int col) const;
    bool isEmptySlot(int row, int col) const;
    int placedCount() const;
    int correctCount() const;
    int rotationSum() const;
    bool detach(int pid);
    bool attach(int pid, int row, int col);
};

struct HistoryEntry {
    int kind;
    int pid;
    int slot;
    int rot;
};

struct History {
    std::vector<HistoryEntry> entries;
    int totalRecords;
    std::string lastKind;
    History();
    void clear();
    std::size_t size() const;
    void recordPlace(int pid, int slot, int rot);
    void recordRotate(int pid, int oldRot);
    void recordHint(int pid);
    bool pop(HistoryEntry &out);
    int replay(Board &board, int count);
};

struct ParsedLine {
    std::string cmd;
    std::vector<std::string> args;
};

struct Stats {
    int placed;
    int correct;
    int empty;
    int rot;
};

bool tokenize(const std::string &line, ParsedLine &out);
bool isInt(const std::string &text);
int toInt(const std::string &text, bool &ok);
int parsePositive(const std::string &text, bool &ok);
int parseNonneg(const std::string &text, bool &ok);
int parseRotation(const std::string &text, bool &ok);
int parseDelta(const std::string &text, bool &ok);
bool expectCount(const std::vector<std::string> &args, std::size_t count);
int clampIndex(int value, int limit);

Board *createBoard(History &journal, int rows, int cols);
bool doPlace(Board &board, History &journal, int pid, int row, int col, int rot, std::string &code);
bool doRotate(Board &board, History &journal, int pid, int delta, std::string &code);
bool doHint(Board &board, History &journal, int pid, int &flag, std::string &code);
void reversePlace(Board &board, const HistoryEntry &entry);
void reverseRotate(Board &board, const HistoryEntry &entry);
void recomputeLock(Piece &piece);

bool querySlot(const Board &board, int row, int col, int &owner, std::string &code);
bool queryPiece(const Board &board, int pid, Piece &out, std::string &code);
int queryCorrect(const Board &board);
int queryEmpty(const Board &board);
bool queryRow(const Board &board, int row, int &filled, int &capacity, std::string &code);
bool queryCol(const Board &board, int col, int &filled, int &capacity, std::string &code);
std::vector<int> scanMisrotated(const Board &board);
int scanNeighbours(const Board &board, int row, int col);

std::vector<int> correctIds(const Board &board);
std::vector<int> rankDesc(const std::vector<int> &ids, int limit);
int bestId(const Board &board);
void rankKey(const Piece &piece, int homeIndex, int key[3]);
std::vector<int> orderedPieces(const Board &board);
std::vector<int> topKByRotation(const Board &board, int limit);

Stats summarize(const Board &board);
int efficiencyPermille(int correct, int placed);
int averageRotation(int rotTotal, int placed);
int medianRotation(const Board &board);
int outlierCount(const Board &board, int threshold);
std::vector<std::string> formatStats(const Board &board);
std::vector<std::string> renderBoard(const Board &board);

std::string intToString(int value);
std::string joinInts(const std::vector<int> &values, const std::string &sep);

}  // namespace jigsaw

#endif
