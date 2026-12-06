#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <map>

const int MAX_CARS = 32;
const int MAX_HISTORY = 128;

struct Car {
    int cid;
    std::string name;
    int speed;
    int handling;
    int nitro;
    int fuel;
    int pos;
    int heat;
    bool busted;
    bool finished;
    int order;

    Car();
    Car(int id, const std::string &label, int spd, int hnd, int nos, int gas);
    Car clone() const;
    std::string status() const;
};

struct Snapshot {
    bool initialized;
    int track_len;
    int start_fuel;
    int heat_limit;
    int tick;
    int actions;
    int nitro_used;
    int finish_counter;
    std::vector<Car> cars;
};

struct Race {
    bool initialized;
    int track_len;
    int start_fuel;
    int heat_limit;
    int tick;
    int actions;
    int nitro_used;
    int finish_counter;
    std::vector<Car> cars;
    std::map<int, std::size_t> index;

    Race();
    void reset(int track, int fuel, int limit);
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    void reindex();
    Car *find(int cid);
    const Car *find(int cid) const;
    void add_car(const Car &car);
    bool full() const;
};

struct History {
    std::vector<Snapshot> stack;
    int size() const;
    void clear();
    void record(const Race &race);
    void discard();
    int undo(Race &race, int count);
};

struct Result {
    std::vector<std::string> lines;
    std::string err;
};

Result ok(const std::vector<std::string> &lines);
Result fail(const std::string &code);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int lo, int hi, int &out);
bool parse_name(const std::string &text);
bool parse_flag(const std::string &text, int &out);
bool parse_status(const std::string &text, std::string &out);

Result handle_init(Race &race, const std::vector<std::string> &parts);
Result handle_add(Race &race, const std::vector<std::string> &parts);
Result handle_move(Race &race, const std::vector<std::string> &parts);
Result handle_undo(Race &race, History &hist, const std::vector<std::string> &parts);

Result handle_rank(Race &race, const std::vector<std::string> &parts);
Result handle_query(Race &race, const std::vector<std::string> &parts);

int score_of(const Car &car);
int median_of(std::vector<int> values);
Result handle_stats(Race &race, const std::vector<std::string> &parts);
Result handle_eval(Race &race, const std::vector<std::string> &parts);

std::string describe_state(const Race &race, const History &hist);
Result dispatch(Race &race, History &hist, const std::vector<std::string> &parts);
int main();

#endif
