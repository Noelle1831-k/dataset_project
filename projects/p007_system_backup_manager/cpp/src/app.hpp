#pragma once

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const long long MAX_SIZE = 1000000000LL;
const long long MAX_ITEMS = 2000000000LL;
const int MAX_NAME = 24;
const int MIN_LIMIT = 1;
const int MAX_LIMIT = 50;
const int HISTORY_CAP = 64;
const long long MOD_CHECKSUM = 1000003LL;

extern const char *ERR_ARGS;
extern const char *ERR_RANGE;
extern const char *ERR_DUP;
extern const char *ERR_NOTFOUND;
extern const char *ERR_KIND;
extern const char *ERR_STATE;
extern const char *ERR_SNAP;
extern const char *ERR_CMD;

struct Snapshot {
    int sid;
    std::string kind;
    long long items;
    long long logical;
    long long stored;
    int parent;
    std::string origin;

    Snapshot();
    Snapshot(int sid, const std::string &kind, long long items, long long logical,
             long long stored, int parent, const std::string &origin);
    long long savings() const;
    std::string label() const;
};

struct Volume {
    std::string vid;
    std::string name;
    long long size;
    int comp;
    std::vector<Snapshot> snaps;

    Volume();
    Volume(const std::string &vid, const std::string &name, long long size, int comp);
    int ratio() const;
    bool has_full() const;
    std::pair<long long, long long> totals() const;
    long long savings() const;
    void truncate(int sid);
};

struct Vault {
    std::vector<Volume> volumes;
    int next_vid;

    Vault();
    std::string alloc_vid();
    Volume *find(const std::string &vid);
    const Volume *find(const std::string &vid) const;
    Volume *find_name(const std::string &name);
    bool remove(const std::string &vid);
    int count_snaps() const;
};

struct HistoryEntry {
    std::string op;
    std::string vid;
    int sid;
    std::string kind;
    long long items;

    HistoryEntry();
    HistoryEntry(const std::string &op, const std::string &vid, int sid);
};

struct History {
    std::vector<HistoryEntry> records;

    History();
    void record(const HistoryEntry &entry);
    bool pop(HistoryEntry &out);
    int depth() const;
    bool empty() const;
};

std::vector<std::string> split_tokens(const std::string &line);
std::string command_of(const std::vector<std::string> &tokens);
bool valid_int(const std::string &text, long long &out);
bool numeric_id(const std::string &token, char prefix, int &out);
bool clamp_limit(long long limit, int &out);
bool valid_name(const std::string &name);
bool in_size_range(long long size);

long long stored_bytes(long long logical, int ratio);
long long savings_of(long long logical, long long stored);
long long compression_gain(long long size, int ratio);
long long restore_cost(const std::vector<Snapshot> &snaps, int sid);
long long checksum(long long cost, long long logical);
std::pair<long long, long long> vault_totals(const std::vector<Volume *> &vols);
std::string volume_line(const Volume &vol, const Volume *best);

int volume_sort_key(const Volume &vol);
std::vector<Volume *> sorted_volumes(Vault &vault);
Volume *rank_best(std::vector<Volume *> &vols);
std::vector<Snapshot> select_recent(const Volume &vol, int limit);

Snapshot capture(Volume &vol, const std::string &kind, long long items, bool explicit_capture);
std::vector<std::string> create_volume(Vault &vault, History &history,
                                       const std::vector<std::string> &tokens);
std::vector<std::string> take_backup(Vault &vault, History &history,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> explicit_snap(Vault &vault, History &history,
                                       const std::vector<std::string> &tokens);

std::vector<std::string> undo_last(Vault &vault, History &history);
std::vector<std::string> list_snapshots(Vault &vault,
                                        const std::vector<std::string> &tokens);
std::vector<std::string> restore_simulation(Vault &vault,
                                            const std::vector<std::string> &tokens);
std::vector<std::string> stats_report(Vault &vault,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> dispatch_command(Vault &vault, History &history,
                                          const std::vector<std::string> &tokens);
