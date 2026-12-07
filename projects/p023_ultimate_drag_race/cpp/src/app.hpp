#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

constexpr int MAX_CARS = 64;
constexpr int MAX_HISTORY = 64;
constexpr int BOOST_TICKS = 3;
constexpr int MAX_NITRO = 5;

struct Car {
    std::string id;
    int accel;
    int topSpeed;
    int nitro;
    int best;
    int wins;
    int races;
};

struct Race {
    int ia;
    int ib;
    std::string a;
    std::string b;
    int posA;
    int posB;
    int spdA;
    int spdB;
    int boostA;
    int boostB;
    int ticks;
    bool active;
    std::string winner;
    int time;
};

struct Snapshot {
    int trackLen;
    std::vector<Car> cars;
    bool hasRace;
    Race race;
    int racesDone;
    std::string label;
};

struct Engine {
    int trackLen;
    std::vector<Car> cars;
    bool hasRace;
    Race race;
    int racesDone;
    std::vector<Snapshot> history;
};

std::vector<std::string> splitTokens(const std::string &line);
bool isIntToken(const std::string &tok);
bool parseIntToken(const std::string &tok, long long &out);
bool parseRange(const std::string &tok, int lo, int hi, int &out);
bool isValidId(const std::string &tok);

Car makeCar(const std::string &cid, int accel, int topSpeed, int nitro);
Race makeRace(int ia, int ib, const std::string &cidA, const std::string &cidB);
Engine newEngine();
int findCar(const Engine &eng, const std::string &cid);
Car *getCar(Engine &eng, const std::string &cid);
Snapshot cloneState(const Engine &eng);
void restoreState(Engine &eng, const Snapshot &snap);

std::vector<std::string> doInit(Engine &eng, const std::vector<std::string> &args);
std::vector<std::string> doCar(Engine &eng, const std::vector<std::string> &args);
std::vector<std::string> doRace(Engine &eng, const std::vector<std::string> &args);
std::vector<std::string> doNitro(Engine &eng, const std::vector<std::string> &args);
void applyTick(Engine &eng, Race &race);
std::string resolveFinish(Engine &eng, Race &race);
std::vector<std::string> doStep(Engine &eng, const std::vector<std::string> &args);

bool pushSnapshot(Engine &eng, const std::string &label);
std::string dropSnapshot(Engine &eng);
std::string undoLast(Engine &eng);
int historyDepth(const Engine &eng);

std::string formatLane(const Engine &eng, const Race &race, int lane);
std::vector<std::string> doState(Engine &eng, const std::vector<std::string> &args);

bool orderLess(const Car &first, const Car &second);
std::vector<std::string> doRank(Engine &eng, const std::vector<std::string> &args);

std::vector<std::string> doStats(Engine &eng, const std::vector<std::string> &args);

std::vector<std::string> dispatch(Engine &eng, const std::vector<std::string> &tokens);
std::vector<std::string> run(const std::string &text);

#endif
