#pragma once
#include <cstddef>
#include <string>
#include <vector>

const int MAX_INSTRUCTORS = 64;
const int MAX_CLASSES = 64;

struct Instructor {
    std::string id;
    std::string name;
    int skill = 0;
    int rate = 0;
    int sessions = 0;
    int revenue = 0;
    int qualitySum = 0;
};

struct ClassRecord {
    std::string id;
    std::string title;
    std::string instructorId;
    int price = 0;
    int capacity = 0;
    std::vector<std::string> bookings;
    int sessions = 0;
    int revenue = 0;
    int students = 0;
    int qualitySum = 0;
};

struct State {
    int cash = 0;
    int payroll = 0;
    std::vector<Instructor> instructors;
    std::vector<ClassRecord> classes;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int low, int high, int &out);
bool validId(const std::string &token);
bool validText(const std::string &token, size_t limit);
int clampInt(int value, int low, int high);

State newState(int cash);
Instructor *findInstructor(State &state, const std::string &id);
ClassRecord *findClass(State &state, const std::string &id);
Instructor &addInstructor(State &state, const std::string &id, const std::string &name, int skill, int rate);
ClassRecord &addClass(State &state, const std::string &id, const std::string &title,
                      const std::string &instructorId, int price, int capacity);
int bookedCount(const ClassRecord &record);

std::string hire(State &state, const std::vector<std::string> &args);
std::string openClass(State &state, const std::vector<std::string> &args);
std::string book(State &state, const std::vector<std::string> &args);
std::string runClass(State &state, const std::vector<std::string> &args);

void clearHistory();
void pushHistory(const State &state, const std::string &label);
bool undo(State &state, std::string &message);

std::string classLine(const ClassRecord &record);
std::string instructorLine(const Instructor &record);
std::vector<std::string> listClasses(State &state, const std::string &mode);
std::vector<std::string> listInstructors(State &state, const std::string &mode);
std::vector<std::string> handleQuery(State &state, const std::vector<std::string> &args);

std::vector<std::string> topClasses(State &state, int limit);
std::vector<std::string> topInstructors(State &state, int limit);

int medianValue(std::vector<int> values);
std::vector<std::string> statsLines(State &state);
