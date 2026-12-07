#include "app.hpp"
#include <algorithm>

std::string classLine(const ClassRecord &record) {
    int average = 0;
    if (record.sessions > 0) {
        average = record.qualitySum / record.sessions;
    }
    return "CLASS " + record.id + " " + record.title + " " + record.instructorId +
           " price=" + std::to_string(record.price) + " cap=" + std::to_string(record.capacity) +
           " booked=" + std::to_string(bookedCount(record)) + " sessions=" +
           std::to_string(record.sessions) + " revenue=" + std::to_string(record.revenue) +
           " avg=" + std::to_string(average);
}

std::string instructorLine(const Instructor &record) {
    int average = 0;
    if (record.sessions > 0) {
        average = record.qualitySum / record.sessions;
    }
    return "INSTRUCTOR " + record.id + " " + record.name + " skill=" +
           std::to_string(record.skill) + " rate=" + std::to_string(record.rate) +
           " sessions=" + std::to_string(record.sessions) + " revenue=" +
           std::to_string(record.revenue) + " avg=" + std::to_string(average);
}

std::vector<std::string> listClasses(State &state, const std::string &mode) {
    if (mode != "ALL" && mode != "AVAILABLE" && mode != "FULL") {
        return {"ERR SYNTAX"};
    }
    std::vector<ClassRecord *> rows;
    for (ClassRecord &record : state.classes) {
        rows.push_back(&record);
    }
    std::sort(rows.begin(), rows.end(), [](ClassRecord *left, ClassRecord *right) {
        return left->id < right->id;
    });
    std::vector<std::string> lines;
    int count = 0;
    for (ClassRecord *record : rows) {
        int used = bookedCount(*record);
        if (mode == "AVAILABLE" && used >= record->capacity) {
            continue;
        }
        if (mode == "FULL" && used < record->capacity) {
            continue;
        }
        lines.push_back(classLine(*record));
        count += 1;
    }
    std::vector<std::string> result;
    result.push_back("LIST CLASSES " + mode + " count=" + std::to_string(count));
    result.insert(result.end(), lines.begin(), lines.end());
    return result;
}

std::vector<std::string> listInstructors(State &state, const std::string &mode) {
    if (mode != "ALL" && mode != "IDLE" && mode != "ACTIVE") {
        return {"ERR SYNTAX"};
    }
    std::vector<Instructor *> rows;
    for (Instructor &record : state.instructors) {
        rows.push_back(&record);
    }
    std::sort(rows.begin(), rows.end(), [](Instructor *left, Instructor *right) {
        return left->id < right->id;
    });
    std::vector<std::string> lines;
    int count = 0;
    for (Instructor *record : rows) {
        if (mode == "IDLE" && record->sessions != 0) {
            continue;
        }
        if (mode == "ACTIVE" && record->sessions == 0) {
            continue;
        }
        lines.push_back(instructorLine(*record));
        count += 1;
    }
    std::vector<std::string> result;
    result.push_back("LIST INSTRUCTORS " + mode + " count=" + std::to_string(count));
    result.insert(result.end(), lines.begin(), lines.end());
    return result;
}

std::vector<std::string> handleQuery(State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (args[0] == "STATS" && args.size() == 1) {
        return statsLines(state);
    }
    if (args[0] == "SHOW" && args.size() == 3) {
        if (args[1] == "CLASS") {
            ClassRecord *record = findClass(state, args[2]);
            if (record == nullptr) {
                return {"ERR NOT_FOUND"};
            }
            return {classLine(*record)};
        }
        if (args[1] == "INSTRUCTOR") {
            Instructor *record = findInstructor(state, args[2]);
            if (record == nullptr) {
                return {"ERR NOT_FOUND"};
            }
            return {instructorLine(*record)};
        }
        return {"ERR SYNTAX"};
    }
    if (args[0] == "LIST" && (args.size() == 2 || args.size() == 3)) {
        std::string mode = args.size() == 2 ? "ALL" : args[2];
        if (args[1] == "CLASSES") {
            return listClasses(state, mode);
        }
        if (args[1] == "INSTRUCTORS") {
            return listInstructors(state, mode);
        }
        return {"ERR SYNTAX"};
    }
    if (args[0] == "TOP" && args.size() == 3) {
        int count = 0;
        if (!parseInteger(args[2], 1, 20, count)) {
            return {"ERR RANGE"};
        }
        if (args[1] == "CLASSES") {
            return topClasses(state, count);
        }
        if (args[1] == "INSTRUCTORS") {
            return topInstructors(state, count);
        }
        return {"ERR SYNTAX"};
    }
    return {"ERR SYNTAX"};
}
