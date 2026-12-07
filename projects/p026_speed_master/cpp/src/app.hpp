#ifndef SPEED_MASTER_APP_HPP
#define SPEED_MASTER_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace sm {

const int ID_MAX_LEN = 16;
const int MAX_CARS = 64;
const int MAX_TRACKS = 32;
const int MAX_LAPS = 1024;
const int MAX_ACTIONS = 4096;
const int TOP_LIMIT = 5;
const long long INT_LIMIT = 100000000;

struct Car {
    std::string cid;
    long long top;
    long long accel;
    long long grip;
    long long boosts;
    long long laps;
    long long bestMs;

    Car()
        : cid(""), top(0), accel(0), grip(0), boosts(0), laps(0), bestMs(-1) {}
    Car(const std::string &id, long long t, long long a, long long g, long long b)
        : cid(id), top(t), accel(a), grip(g), boosts(b), laps(0), bestMs(-1) {}
};

struct Track {
    std::string tid;
    long long lengthM;
    long long corners;

    Track() : tid(""), lengthM(0), corners(0) {}
    Track(const std::string &id, long long len, long long c)
        : tid(id), lengthM(len), corners(c) {}
};

struct Lap {
    std::string cid;
    std::string tid;
    long long ms;
    bool boosted;
    long long seq;

    Lap() : cid(""), tid(""), ms(0), boosted(false), seq(0) {}
    Lap(const std::string &car, const std::string &track, long long value, bool flag)
        : cid(car), tid(track), ms(value), boosted(flag), seq(0) {}
};

struct Action {
    std::string kind;
    std::string cid;
    std::string tid;
    long long prevBest;
    bool boosted;

    Action()
        : kind(""), cid(""), tid(""), prevBest(-1), boosted(false) {}
    Action(const std::string &k, const std::string &car, const std::string &track)
        : kind(k), cid(car), tid(track), prevBest(-1), boosted(false) {}
    Action(const std::string &k, const std::string &car, const std::string &track,
           long long best, bool flag)
        : kind(k), cid(car), tid(track), prevBest(best), boosted(flag) {}
};

struct Store {
    std::vector<Car> cars;
    std::vector<Track> tracks;
    std::vector<Lap> laps;
    long long seq;

    Store() : seq(0) {}

    Car *findCar(const std::string &cid);
    Track *findTrack(const std::string &tid);
    int carIndex(const std::string &cid) const;
    std::string addCar(const Car &car);
    std::string addTrack(const Track &track);
    std::string addLap(const Lap &lap);
    bool dropCar(const std::string &cid);
    bool dropTrack(const std::string &tid);
    bool popLap(Lap &out);
    std::vector<Lap> lapsForVehicle(const std::string &cid) const;
};

struct UndoStack {
    std::vector<Action> actions;

    void record(const Action &action);
    std::size_t depth() const;
    std::vector<std::string> rewind(Store &store);
    std::vector<std::string> rewindLap(Store &store, const Action &action);
};

bool tokenize(const std::string &line, std::vector<std::string> &tokens);
std::string commandName(const std::vector<std::string> &tokens);
bool isIdChar(char ch);
bool isValidId(const std::string &text);
bool parseIntStrict(const std::string &text, long long &out);
bool inRange(long long value, long long low, long long high);
bool parseIntArg(const std::vector<std::string> &tokens, std::size_t index,
                 long long low, long long high, long long &out, std::string &err);
bool parseIdArg(const std::vector<std::string> &tokens, std::size_t index,
                std::string &out, std::string &err);

long long lapTimeMs(const Track &track, const Car &car, bool boosted);
std::vector<std::string> cmdCar(Store &store, UndoStack &stack,
                                const std::vector<std::string> &tokens);
std::vector<std::string> cmdTrack(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmdRun(Store &store, UndoStack &stack,
                                const std::vector<std::string> &tokens);
std::vector<std::string> cmdUndo(Store &store, UndoStack &stack,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmdQuery(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmdBest(Store &store, UndoStack &stack,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmdStats(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens);

std::vector<std::pair<long long, std::string> > trackEntries(const Store &store,
                                                             const std::string &tid);
std::vector<Lap> lapsInRange(const Store &store, long long lowMs, long long highMs);
std::size_t countLapsFor(const Store &store, const std::string &cid);

std::vector<std::pair<long long, std::string> >
rankEntries(const std::vector<std::pair<long long, std::string> > &entries);
std::vector<std::pair<int, std::pair<long long, std::string> > >
topK(const std::vector<std::pair<long long, std::string> > &ranked, int limit);

std::vector<long long> sortTimes(const std::vector<long long> &times);
long long medianMs(const std::vector<long long> &ordered);
std::string dash(long long value);

std::vector<std::string> dispatch(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens);
int serve();

}  // namespace sm

#endif
