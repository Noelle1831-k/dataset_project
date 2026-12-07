#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const char *DIRS[4] = {"U", "R", "D", "L"};
}

namespace engine {
const int DX[4] = {0, 1, 0, -1};
const int DY[4] = {-1, 0, 1, 0};
}

std::string engine::status_code(Status st) {
    switch (st) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::BadType: return "BAD_TYPE";
        case Status::Missing: return "MISSING_ARG";
        case Status::Range: return "RANGE";
        case Status::BadCell: return "BAD_CELL";
        case Status::BadId: return "BAD_ID";
        case Status::DupId: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Occupied: return "OCCUPIED";
        case Status::Full: return "FULL";
        case Status::NoLevel: return "NO_LEVEL";
        case Status::StateErr: return "STATE";
        case Status::Empty: return "EMPTY";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
    }
    return "BAD_ARG";
}

std::string engine::run_name(Run phase) {
    if (phase == Run::Complete) {
        return "COMPLETE";
    }
    if (phase == Run::Stuck) {
        return "STUCK";
    }
    return "RUNNING";
}

int engine::dir_index(const string &raw) {
    for (int idx = 0; idx < 4; ++idx) {
        if (raw == DIRS[idx]) {
            return idx;
        }
    }
    return -1;
}

string engine::dir_name(int index) {
    int slot = ((index % 4) + 4) % 4;
    return DIRS[slot];
}

int engine::rotate_index(int index, int steps) {
    return (index + steps) % 4;
}

bool engine::valid_cell(int size, int x, int y) {
    return x >= 0 && x < size && y >= 0 && y < size;
}

int engine::manhattan(int ax, int ay, int bx, int by) {
    return abs(ax - bx) + abs(ay - by);
}