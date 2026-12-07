#pragma once
#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 MAX_SAFE_INTEGER = 9007199254740991LL;
constexpr std::size_t MAX_LINE = 512;
constexpr std::size_t MAX_FIELDS = 12;

enum class Status { Ok, Syntax, BadArg, NotFound, Range, State, Empty, Unknown };

struct Note {
    i64 id = 0;
    std::string title;
    std::string lang;
    std::string topic;
    int score = 0;
    std::string status;
    std::string tag;
    int rev = 1;
};

struct Request {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Reply {
    bool ok = false;
    Status status = Status::BadArg;
    std::vector<std::string> lines;
};

std::string statusCode(Status status);
Reply successReply(std::vector<std::string> lines);
Reply failureReply(Status status);

bool parseLine(const std::string &line, Request &request, Status &status);
bool decodeInt(const std::string &raw, i64 &value);
bool checkKeys(const Request &request, const std::set<std::string> &allowed);
bool intField(const Request &request, const std::string &name, i64 minimum,
              i64 maximum, bool required, i64 fallback, i64 &value,
              Status &status);
bool textField(const Request &request, const std::string &name, bool required,
               const std::string &fallback, std::string &value,
               Status &status);

bool isText(const std::string &value, std::size_t limit = 32);
bool isLang(const std::string &value);
bool isStatus(const std::string &value);
bool canTransition(const std::string &oldStatus, const std::string &newStatus);
std::string noteLine(const Note &note);

struct RegistrySnapshot {
    std::map<i64, Note> notes;
    i64 nextId = 1;
    i64 created = 0;
    i64 updated = 0;
    i64 removed = 0;
};

class Registry {
public:
    Registry();
    i64 allocateId();
    void add(const Note &note);
    const Note *get(i64 id) const;
    void replace(const Note &note);
    bool remove(i64 id);
    std::vector<Note> allNotes() const;
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot &state);

private:
    std::map<i64, Note> notes_;
    i64 nextId_ = 1;
    i64 created_ = 0;
    i64 updated_ = 0;
    i64 removed_ = 0;
};

struct Replay {
    Status status = Status::Ok;
    int steps = 0;
    int history = 0;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 64);
    void record(const RegistrySnapshot &state);
    std::size_t available() const;
    Replay rollback(int steps, Registry &registry);

private:
    struct Frame {
        i64 sequence;
        RegistrySnapshot state;
    };
    std::vector<Frame> frames_;
    std::size_t limit_;
    i64 sequence_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Reply registerNote(const Request &request);
    Reply updateNote(const Request &request);
    Reply removeNote(const Request &request);
    Reply rollback(const Request &request);

private:
    Registry &registry_;
    Journal &journal_;
};

Reply applyFilter(const Registry &registry, const Request &request);
Reply leaderboard(const Registry &registry, const Request &request);
Reply buildReport(const Registry &registry, const Request &request);
}  // namespace engine
