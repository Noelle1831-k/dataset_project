#include "app.hpp"

std::string hire(State &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &id = args[0];
    const std::string &name = args[1];
    if (!validId(id) || !validText(name, 31)) {
        return "ERR SYNTAX";
    }
    int skill = 0;
    int rate = 0;
    if (!parseInteger(args[2], 0, 100, skill) || !parseInteger(args[3], 1, 100000, rate)) {
        return "ERR RANGE";
    }
    if (findInstructor(state, id) != nullptr) {
        return "ERR DUPLICATE";
    }
    if (static_cast<int>(state.instructors.size()) >= MAX_INSTRUCTORS) {
        return "ERR CAPACITY";
    }
    int cost = 100 + rate * 2;
    if (state.cash < cost) {
        return "ERR CASH";
    }
    pushHistory(state, "HIRE " + id);
    state.cash -= cost;
    addInstructor(state, id, name, skill, rate);
    return "OK HIRED " + id + " " + std::to_string(skill) + " cost=" + std::to_string(cost);
}

std::string openClass(State &state, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    const std::string &id = args[0];
    const std::string &title = args[1];
    const std::string &instructorId = args[2];
    if (!validId(id) || !validText(title, 47) || !validId(instructorId)) {
        return "ERR SYNTAX";
    }
    int price = 0;
    int capacity = 0;
    if (!parseInteger(args[3], 1, 100000, price) || !parseInteger(args[4], 1, 20, capacity)) {
        return "ERR RANGE";
    }
    if (findClass(state, id) != nullptr) {
        return "ERR DUPLICATE";
    }
    if (findInstructor(state, instructorId) == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (static_cast<int>(state.classes.size()) >= MAX_CLASSES) {
        return "ERR CAPACITY";
    }
    int cost = 50 + capacity * 10;
    if (state.cash < cost) {
        return "ERR CASH";
    }
    pushHistory(state, "OPEN " + id);
    state.cash -= cost;
    addClass(state, id, title, instructorId, price, capacity);
    return "OK OPENED " + id + " cap=" + std::to_string(capacity) + " cost=" + std::to_string(cost);
}

std::string book(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &id = args[0];
    const std::string &student = args[1];
    if (!validId(id) || !validText(student, 31)) {
        return "ERR SYNTAX";
    }
    ClassRecord *record = findClass(state, id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (bookedCount(*record) >= record->capacity) {
        return "ERR FULL";
    }
    for (const std::string &name : record->bookings) {
        if (name == student) {
            return "ERR ALREADY_BOOKED";
        }
    }
    pushHistory(state, "BOOK " + id);
    record->bookings.push_back(student);
    return "OK BOOKED " + id + " count=" + std::to_string(record->bookings.size());
}

std::string runClass(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1 || !validId(args[0])) {
        return "ERR SYNTAX";
    }
    ClassRecord *record = findClass(state, args[0]);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    int students = bookedCount(*record);
    if (students == 0) {
        return "ERR EMPTY";
    }
    Instructor *instructor = findInstructor(state, record->instructorId);
    if (instructor == nullptr) {
        return "ERR NOT_FOUND";
    }
    int gross = record->price * students;
    int payroll = instructor->rate * ((students + 4) / 5);
    int rawQuality = 60 + instructor->skill / 2 - students * 2 - record->price / 500;
    int quality = clampInt(rawQuality, 0, 100);
    pushHistory(state, "RUN " + record->id);
    int net = gross - payroll;
    state.cash += net;
    state.payroll += payroll;
    record->bookings.clear();
    record->sessions += 1;
    record->revenue += gross;
    record->students += students;
    record->qualitySum += quality;
    instructor->sessions += 1;
    instructor->revenue += gross;
    instructor->qualitySum += quality;
    return "OK RAN " + record->id + " n=" + std::to_string(students) + " gross=" +
           std::to_string(gross) + " payroll=" + std::to_string(payroll) + " net=" +
           std::to_string(net) + " quality=" + std::to_string(quality);
}
