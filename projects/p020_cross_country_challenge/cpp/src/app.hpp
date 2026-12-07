#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const int MAX_VEHICLES = 64;
const int MAX_HISTORY = 1024;
const int MAX_LINE = 4096;

struct Vehicle {
    std::string id;
    int speed;
    int fuel;
    int grip;
    int progress;
    int damage;
    int ticks;
    int finished;
    int finish_time;

    Vehicle();
    Vehicle(const std::string &vehicle_id, int vehicle_speed,
            int vehicle_fuel, int vehicle_grip);
};

struct Race {
    bool initialized;
    int track_len;
    int clock;
    std::vector<Vehicle> vehicles;

    Race();
    void initialize(int length);
    bool add(const Vehicle &vehicle);
    Vehicle *get(const std::string &vehicle_id);
    const Vehicle *get(const std::string &vehicle_id) const;
};

class History {
public:
    History();
    bool push(const Race &race);
    std::string undo(const std::vector<std::string> &args, Race &race);
    std::size_t depth() const;

private:
    std::vector<Race> snapshots;
};

bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens);
bool parseInteger(const std::string &token, long long &value);
bool parseRange(const std::string &token, long long minimum,
                long long maximum, long long &value);
bool validId(const std::string &token);
int terrainCode(int progress);
int terrainBp(int progress);

std::string addVehicle(Race &race, History &history,
                       const std::vector<std::string> &args);
std::string stepVehicle(Race &race, History &history,
                        const std::vector<std::string> &args);
std::string queryVehicle(const Race &race,
                         const std::vector<std::string> &args);

std::vector<Vehicle> rankVehicles(const Race &race, int limit);
std::string formatRank(const Race &race,
                       const std::vector<std::string> &args);
std::string formatStats(const Race &race);

#endif
