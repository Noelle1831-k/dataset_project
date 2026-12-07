#ifndef SAFEGUARD_APP_HPP
#define SAFEGUARD_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace sg {

const int MAX_DEVICES = 256;
const int HISTORY_LIMIT = 64;

struct Device {
    std::string id;
    int trust;
    int risk;
    int status;
    int scans;
    int last_sev;
};

struct State {
    std::vector<Device> devices;
};

struct Outcome {
    bool ok;
    std::string line;
};

struct History {
    std::vector<State> snapshots;
    int depth() const;
    bool has_undo() const;
    void push(const State& saved);
    int undo(State& state);
};

namespace parser {
std::vector<std::string> tokenize(const std::string& line);
bool is_id(const std::string& value);
bool parse_ranged(const std::string& text, int low, int high, int& value,
                  bool allow_negative = false);
}

namespace store {
State new_state();
int status_for(int risk, int trust);
void refresh_status(Device& device);
Device make_device(const std::string& id, int trust);
Device* find_device(State& state, const std::string& id);
const Device* find_device(const State& state, const std::string& id);
int device_count(const State& state);
State snapshot(const State& state);
void restore(State& state, const State& saved);
std::string format_device(const Device& device);
}

namespace mutations {
Outcome create_device(State& state, const std::string& id, int trust);
Outcome scan_device(State& state, const std::string& id, int severity, int duration);
Outcome patch_trust(State& state, const std::string& id, int delta);
}

namespace query {
std::vector<Device*> at_risk(State& state, int minimum_risk);
std::vector<Device*> all_devices(State& state);
int count_status(const State& state, int status);
}

namespace ranking {
int compare_devices(const Device& left, const Device& right);
void sort_devices(std::vector<Device*>& devices);
std::vector<Device*> top_devices(std::vector<Device*> devices, int limit);
}

namespace analytics {
std::string stats_line(const State& state);
}

bool execute(State& state, History& history, const std::vector<std::string>& tokens,
             std::vector<std::string>& output, bool& quit);
int run();

}

#endif
