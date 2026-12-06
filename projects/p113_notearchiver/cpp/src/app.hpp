#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

const int MAX_NOTES = 512;
const int MAX_TAGS = 4;
const int MAX_HISTORY = 32;
const int MAX_ID = 1000000000;
const int MAX_SCORE = 100;
const int NAME_LIMIT = 20;

struct Note {
    int id;
    std::string notebook;
    int score;
    std::vector<std::string> tags;
    bool archived;
};

struct State {
    std::vector<Note> notes;
};

struct History {
    std::vector<State> snapshots;
};

struct App {
    State state;
    History history;
};

struct Stats {
    int total;
    int archived;
    int active;
    int average;
    int maximum;
    int tags;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseUint(const std::string &text, int &value);
bool parseId(const std::string &text, int &value);
bool validName(const std::string &text);
bool scoreInRange(int value);

void initApp(App &app);
Note *findNote(State &state, int noteId);
bool hasTag(const Note &note, const std::string &tag);
Note makeNote(int noteId, const std::string &notebook, int score, const std::string &tag);
std::vector<Note *> notesInNotebook(State &state, const std::string &notebook);

void pushHistory(App &app);
std::string undoLast(App &app);

std::string mutateAdd(App &app, int noteId, const std::string &notebook, int score,
                      const std::string &tag);
std::string mutateArchive(App &app, int noteId);
std::string mutateRestore(App &app, int noteId);
std::string mutateTag(App &app, int noteId, const std::string &tag);

bool noteMatches(const Note &note, const std::string &tag, int minimum);
std::vector<Note *> searchArchived(State &state, const std::string &tag, int minimum);
int countArchived(State &state, const std::string &notebook);
int countActive(State &state, const std::string &notebook);

bool comesBefore(const Note *left, const Note *right);
void rankMatches(std::vector<Note *> &notes);

Stats computeStats(State &state, const std::string &notebook);
std::string formatStats(const Stats &stats);

void dispatch(const std::vector<std::string> &tokens, App &app);

#endif
