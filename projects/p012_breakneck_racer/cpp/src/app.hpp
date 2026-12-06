#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

typedef long long ll;

struct Car {
    std::string cid;
    int speed;
    int accel;
    int handling;
    int mass;
    std::string owner;
};

struct Track {
    std::string tid;
    int length;
    int grip;
    int corners;
};

struct RaceCar {
    std::string cid;
    ll progress;
    int damage;
    bool finished;
};

struct Race {
    std::string rid;
    std::string track;
    std::vector<RaceCar> cars;
    int tick;
};

struct Store {
    int capacity;
    bool initialized;
    std::map<std::string, Car> cars;
    std::map<std::string, Track> tracks;
    std::map<std::string, Race> races;

    Store();
    void reset(int cap);
};

struct Snapshot {
    int capacity;
    std::map<std::string, Car> cars;
    std::map<std::string, Track> tracks;
    std::map<std::string, Race> races;
};

/* parser.cpp */
std::vector<std::string> tokens_split(const std::string &line);
bool ident_ok(const std::string &tok);
bool int_parse(const std::string &tok, ll &out);
bool uint_parse(const std::string &tok, ll low, ll high, ll &out);

/* store.cpp */
bool car_put(Store &store, const Car &car);
bool track_put(Store &store, const Track &track);
bool race_put(Store &store, const Race &race);
std::vector<Car> cars_sorted(const Store &store);
std::vector<Track> tracks_sorted(const Store &store);

/* mutations.cpp */
bool car_build(const std::vector<std::string> &tok, Car &out, std::string &err);
bool track_build(const std::vector<std::string> &tok, Track &out, std::string &err);
bool race_build(const Store &store, const std::vector<std::string> &tok,
                Race &out, std::string &err);
ll effective_speed(const Car &car, const Track &track, int damage);
int damage_gain(const Car &car, const Track &track, ll eff);
RaceCar *advance_race(const Store &store, Race &race, int steps);
RaceCar *leader_ptr(Race &race);

/* history.cpp */
Snapshot take_snapshot(const Store &store);
void apply_snapshot(Store &store, const Snapshot &snap);

class History {
public:
    History();
    void clear();
    void push(const Snapshot &snap);
    int depth() const;
    int undo(Store &store, int want);

private:
    std::vector<Snapshot> stack;
};

/* query.cpp */
std::string query_handle(const Store &store, const std::vector<std::string> &tok);

/* ranking.cpp */
std::vector<const RaceCar *> ranked_cars(const Race &race);
std::vector<const RaceCar *> top_k(const Race &race, int k);
const RaceCar *leader_of(const Race &race);

/* analytics.cpp */
std::string stats_line(const Race &race);

#endif
