#include "app.hpp"
#include <algorithm>

namespace {
bool classOrder(ClassRecord *left, ClassRecord *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions;
    }
    return left->id < right->id;
}

bool instructorOrder(Instructor *left, Instructor *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions;
    }
    return left->id < right->id;
}
}

std::vector<std::string> topClasses(State &state, int limit) {
    std::vector<ClassRecord *> rows;
    for (ClassRecord &record : state.classes) {
        rows.push_back(&record);
    }
    std::sort(rows.begin(), rows.end(), classOrder);
    int chosen = limit < static_cast<int>(rows.size()) ? limit : static_cast<int>(rows.size());
    std::vector<std::string> lines;
    lines.push_back("TOP CLASSES count=" + std::to_string(chosen));
    for (int index = 0; index < chosen; ++index) {
        ClassRecord *record = rows[index];
        lines.push_back("CLASS_RANK " + std::to_string(index + 1) + " " + record->id +
                        " revenue=" + std::to_string(record->revenue) + " sessions=" +
                        std::to_string(record->sessions) + " booked=" +
                        std::to_string(bookedCount(*record)));
    }
    return lines;
}

std::vector<std::string> topInstructors(State &state, int limit) {
    std::vector<Instructor *> rows;
    for (Instructor &record : state.instructors) {
        rows.push_back(&record);
    }
    std::sort(rows.begin(), rows.end(), instructorOrder);
    int chosen = limit < static_cast<int>(rows.size()) ? limit : static_cast<int>(rows.size());
    std::vector<std::string> lines;
    lines.push_back("TOP INSTRUCTORS count=" + std::to_string(chosen));
    for (int index = 0; index < chosen; ++index) {
        Instructor *record = rows[index];
        lines.push_back("INSTRUCTOR_RANK " + std::to_string(index + 1) + " " + record->id +
                        " revenue=" + std::to_string(record->revenue) + " sessions=" +
                        std::to_string(record->sessions) + " skill=" +
                        std::to_string(record->skill));
    }
    return lines;
}
