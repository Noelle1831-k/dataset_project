#ifndef NOTEHUB_APP_HPP
#define NOTEHUB_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const int MAX_TITLE = 64;
const int MAX_LINES = 1000000;
const int STORE_CAPACITY = 1000;

extern const std::vector<std::string> LANGS;

struct Note {
    std::string id;
    std::string title;
    std::string lang;
    std::string topic;
    int score;
    int lines;
    std::string render() const;
};

struct Store {
    std::map<std::string, Note> notes;
    int capacity;
    Store();
    bool has(const std::string &ident) const;
    Note *get(const std::string &ident);
    const Note *get(const std::string &ident) const;
    int count() const;
    std::string add(const Note &note);
    bool remove(const std::string &ident, Note &out);
    std::vector<Note> ordered() const;
    std::map<std::string, int> languageCounts() const;
};

struct HistoryRecord {
    std::string kind;
    std::string id;
    int oldScore;
    int oldLines;
    Note snapshot;
    std::vector<std::pair<std::string, int> > changes;
    HistoryRecord();
};

class History {
public:
    explicit History(std::size_t limit = 20000);
    void remember(const HistoryRecord &record);
    bool empty() const;
    std::string undo(Store &store);
    std::size_t size() const;

private:
    std::vector<HistoryRecord> records;
    std::size_t limit;
};

struct Outcome {
    std::string message;
    bool hasRecord;
    HistoryRecord record;
    Outcome();
};

bool isToken(const std::string &text);
bool parseInteger(const std::string &text, int low, int high, int &value);
bool parseLang(const std::string &text, bool wildcard, std::string &value);
std::vector<std::string> splitLine(const std::string &line);
std::string commandName(const std::vector<std::string> &parts);

Outcome addNote(Store &store, const std::vector<std::string> &parts);
Outcome updateNote(Store &store, const std::vector<std::string> &parts);
Outcome deleteNote(Store &store, const std::vector<std::string> &parts);
Outcome batchUpdate(Store &store, const std::vector<std::string> &parts);

struct QuerySpec {
    std::string lang;
    std::string topic;
    int low;
    int high;
};

bool validateQuery(const std::vector<std::string> &parts,
                   QuerySpec &spec, std::string &error);
std::vector<Note> selectNotes(const Store &store, const std::string &lang,
                              const std::string &topic, int low, int high);
std::string renderQuery(const Store &store,
                        const std::vector<std::string> &parts);
bool noteIdLess(const Note &left, const Note &right);

struct TopSpec {
    int limit;
    std::string lang;
};

bool validateTop(const std::vector<std::string> &parts,
                 TopSpec &spec, std::string &error);
std::vector<Note> rankNotes(const std::vector<Note> &notes, int limit);
std::string renderTop(const Store &store,
                      const std::vector<std::string> &parts);

int scoreMedian(std::vector<Note> notes);
std::string summarize(const Store &store);

std::string executeCommand(Store &store, History &history,
                           const std::vector<std::string> &parts);

#endif
