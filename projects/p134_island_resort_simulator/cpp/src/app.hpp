#ifndef APP_HPP
#define APP_HPP
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

struct Facility {
    long long fid;
    std::string kind;
    int size;
    int appeal;
    int capacity;
    int upkeep;
    long long income;
};

struct Guest {
    long long gid;
    int party;
    std::string pref;
    int nights;
    int stayed;
    bool active;
    long long spent;
    long long happy_sum;
};

struct State {
    bool initialized;
    long long capital;
    int day;
    std::vector<Facility> facilities;
    std::vector<Guest> guests;
    long long revenue_total;
    long long upkeep_total;
    long long happy_total;
    long long stayed_total;
};

struct Metrics {
    long long cost;
    long long upkeep;
    long long capacity;
    long long appeal;
};

struct Snapshot {
    long long capital;
    int day;
    std::vector<Facility> facilities;
    std::vector<Guest> guests;
    long long revenue_total;
    long long upkeep_total;
    long long happy_total;
    long long stayed_total;
};

State make_state(long long capital);
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long lo, long long hi, long long &value);
bool parse_type(const std::string &tok, std::string &value);
bool parse_pref(const std::string &tok, std::string &value);
bool command_of(const std::string &tok, std::string &value);
bool arity(const std::vector<std::string> &tokens, std::size_t count);
int find_facility(const State &state, long long fid);
int find_guest(const State &state, long long gid);
long long total_capacity(const State &state);
long long total_appeal(const State &state);
long long total_upkeep(const State &state);
int active_count(const State &state);
long long occupied_party(const State &state);
bool type_exists(const State &state, const std::string &kind);
Metrics metrics_for(const std::string &kind, int size);
long long satisfaction(const State &state, const Guest &guest, long long cap, long long appeal, long long occupied);
void distribute(State &state, const Guest &guest, long long amount);
long long average(long long total, long long count);
long long fac_score(const Facility &facility);
void cmd_build(State &state, const std::vector<std::string> &tokens);
void cmd_guest(State &state, const std::vector<std::string> &tokens);
void cmd_step(State &state, const std::vector<std::string> &tokens);
void history_reset();
void history_push(const State &state);
bool history_undo(State &state, int count);
void cmd_undo(State &state, const std::vector<std::string> &tokens);
void report_facility(const State &state, long long fid);
void report_guest(const State &state, long long gid);
void report_stats(const State &state);
void cmd_report(State &state, const std::vector<std::string> &tokens);
void cmd_rank(const State &state, const std::vector<std::string> &tokens);
#endif
