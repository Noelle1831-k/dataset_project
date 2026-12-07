#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

using ll = long long;

struct Car {
    std::string id;
    ll top;
    ll accel;
    ll handling;
    ll races;
    ll best;
    ll wear;
    ll time;
};

struct Track {
    std::string id;
    ll length;
    ll corners;
    ll runs;
};

struct Race {
    std::string id;
    ll seq;
    std::string car;
    std::string track;
    ll time;
    ll score;
    ll shifts;
    ll wear;
    ll distance;
    std::vector<ll> gears;
};

struct Snapshot {
    std::vector<Car> cars;
    std::vector<Track> tracks;
    std::vector<Race> races;
    ll nextRace;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    Snapshot snap;
};

struct Engine {
    std::vector<Car> cars;
    std::vector<Track> tracks;
    std::vector<Race> races;
    ll nextRace;
    std::vector<HistoryEntry> history;
};

namespace parser {

struct CliError {
    std::string code;
};

std::vector<std::string> splitLine(const std::string &line);
bool isAsciiId(const std::string &token);
std::string requireId(const std::string &token, const std::string &code);
bool parseRawInt(const std::string &token, ll &out);
ll parseIntStrict(const std::string &token, ll low, ll high, const std::string &code);
std::vector<ll> parseGears(const std::vector<std::string> &tokens);

}  // namespace parser

namespace store {

extern const ll MAX_CARS;
extern const ll MAX_TRACKS;
extern const ll MAX_RACES;

Engine newEngine();
int findCarIndex(const Engine &engine, const std::string &id);
int findTrackIndex(const Engine &engine, const std::string &id);
Snapshot snapshot(const Engine &engine);
void restore(Engine &engine, const Snapshot &snap);
Car &addCar(Engine &engine, const std::string &id, ll top, ll accel, ll handling);
Track &addTrack(Engine &engine, const std::string &id, ll length, ll corners);
Race &addRace(Engine &engine, const Race &record);

}  // namespace store

namespace history {

extern const int MAX_HISTORY;

void record(Engine &engine, const std::string &kind, const std::string &id);
int depth(const Engine &engine);
bool undo(Engine &engine, std::string &kindOut, std::string &idOut);
std::vector<std::string> undoCommand(Engine &engine, const std::vector<std::string> &tokens);

}  // namespace history

namespace mutations {

struct Metrics {
    ll time;
    ll score;
    ll shifts;
    ll wear;
    ll maxGear;
};

void arity(const std::vector<std::string> &tokens, size_t low, size_t high);
std::vector<ll> splitSegments(ll length, ll count);
bool isCurve(ll index, ll corners);
Metrics simulate(const Car &car, const Track &track, const std::vector<ll> &gears);
std::vector<std::string> carCommand(Engine &engine, const std::vector<std::string> &tokens);
std::vector<std::string> trackCommand(Engine &engine, const std::vector<std::string> &tokens);
std::vector<std::string> runCommand(Engine &engine, const std::vector<std::string> &tokens);

}  // namespace mutations

namespace query {

bool compareOrder(const Race &a, const Race &b);
std::vector<const Race *> collect(const Engine &engine, const std::string &trackId, ll minScore);
std::string formatRow(const Race &race);
std::vector<std::string> listCommand(Engine &engine, const std::vector<std::string> &tokens);

}  // namespace query

namespace ranking {

bool compareRank(const Race &a, const Race &b);
std::vector<std::string> topCommand(Engine &engine, const std::vector<std::string> &tokens);

}  // namespace ranking

namespace analytics {

ll median(const std::vector<ll> &values);
std::vector<std::string> statsCommand(Engine &engine, const std::vector<std::string> &tokens);
std::vector<std::string> stateCommand(Engine &engine, const std::vector<std::string> &tokens);

}  // namespace analytics
