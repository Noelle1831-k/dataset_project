#include "app.hpp"

State newState(int cash) {
    State state;
    state.cash = cash;
    state.payroll = 0;
    return state;
}

Instructor *findInstructor(State &state, const std::string &id) {
    for (Instructor &item : state.instructors) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

ClassRecord *findClass(State &state, const std::string &id) {
    for (ClassRecord &item : state.classes) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

Instructor &addInstructor(State &state, const std::string &id, const std::string &name, int skill, int rate) {
    Instructor item;
    item.id = id;
    item.name = name;
    item.skill = skill;
    item.rate = rate;
    state.instructors.push_back(item);
    return state.instructors.back();
}

ClassRecord &addClass(State &state, const std::string &id, const std::string &title,
                      const std::string &instructorId, int price, int capacity) {
    ClassRecord item;
    item.id = id;
    item.title = title;
    item.instructorId = instructorId;
    item.price = price;
    item.capacity = capacity;
    state.classes.push_back(item);
    return state.classes.back();
}

int bookedCount(const ClassRecord &record) {
    return static_cast<int>(record.bookings.size());
}
