#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Exercise {
    int id;
    int note;
    int interval;
    int difficulty;
    int attempts;
    int correct;
};

struct Store {
    std::vector<Exercise> items;
};

struct HistoryEntry {
    int kind;
    int id;
    int note;
    int interval;
    int difficulty;
    int attempts;
    int correct;
};

int parseInteger(const std::string &token, long long &value);
bool inIntegerRange(long long value, long long low, long long high);
bool splitCommand(const std::string &line, std::string &command, std::vector<std::string> &args);
bool parseIntegers(const std::vector<std::string> &tokens, std::vector<long long> &values);

bool storeAdd(Store &store, const Exercise &item);
Exercise *storeGet(Store &store, int id);
bool storeRemove(Store &store, int id);
int storeSize(const Store &store);

std::string addExercise(Store &store, std::vector<HistoryEntry> &history,
                        int id, int note, int interval, int difficulty);
std::string answerExercise(Store &store, std::vector<HistoryEntry> &history,
                           int id, int pitch);
std::string updateExercise(Store &store, std::vector<HistoryEntry> &history,
                           int id, int note, int interval, int difficulty);
std::string deleteExercise(Store &store, std::vector<HistoryEntry> &history, int id);

void historyRecordAdd(std::vector<HistoryEntry> &history, int id);
void historyRecordAnswer(std::vector<HistoryEntry> &history, const Exercise &item);
void historyRecordUpdate(std::vector<HistoryEntry> &history, const Exercise &item);
void historyRecordDelete(std::vector<HistoryEntry> &history, const Exercise &item);
bool historyUndo(Store &store, std::vector<HistoryEntry> &history);

int targetPitch(int note, int interval);
bool isCorrectAnswer(const Exercise &item, int pitch);
Exercise *findExercise(Store &store, int id);
std::vector<Exercise *> queryMatching(Store &store, int low, int high);
int countMatching(Store &store, int low, int high);

int accuracyBp(const Exercise &item);
std::vector<Exercise *> rankingTop(Store &store, int low, int high, int limit);

std::string formatRankRow(const Exercise &item);
std::string statsLine(const Store &store);

#endif
