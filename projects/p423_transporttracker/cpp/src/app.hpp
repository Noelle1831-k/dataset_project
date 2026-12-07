#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <set>

const int MAX_VEHICLES = 200;
const int HISTORY_LIMIT = 32;
extern const char *MODE_NAMES[3];

struct Vehicle {
    std::string id;
    std::string mode;
    std::string line;
    int capacity;
    int x;
    int y;
    int fare;
};

struct HistoryEntry {
    std::string action;
    Vehicle vehicle;
};

class Store {
public:
    int count() const;
    bool is_full() const;
    bool contains(const std::string &identifier) const;
    Vehicle *get(const std::string &identifier);
    bool add(const Vehicle &vehicle);
    bool replace(const Vehicle &vehicle);
    bool remove(const std::string &identifier, Vehicle &out);
    std::vector<Vehicle> all_items() const;
    std::vector<Vehicle> sorted_items() const;

private:
    std::vector<Vehicle> items_;
};

class History {
public:
    History();
    int depth() const;
    bool record(const std::string &action, const Vehicle *vehicle);
    std::string undo(Store &store);

private:
    std::vector<HistoryEntry> entries_;
    int limit_;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int upper, int &value);
bool valid_id(const std::string &token);
bool valid_line(const std::string &token);
bool valid_mode(const std::string &token, bool allow_any = false);
bool valid_range(int value, int low, int high);

std::string add_vehicle(Store &store, History &history, const std::vector<std::string> &args);
std::string update_vehicle(Store &store, History &history, const std::vector<std::string> &args);
std::string delete_vehicle(Store &store, History &history, const std::vector<std::string> &args);

int squared_distance(const Vehicle &vehicle, int xpos, int ypos);
int manhattan_distance(int x1, int y1, int x2, int y2);
int integer_sqrt(int value);
bool matches_mode(const Vehicle &vehicle, const std::string &mode);
std::vector<Vehicle> filter_mode(Store &store, const std::string &mode);
int count_lines(Store &store);

std::string rank_command(Store &store, const std::vector<std::string> &args);
std::string trip_command(Store &store, const std::vector<std::string> &args);
std::string stats_command(Store &store);

#endif
