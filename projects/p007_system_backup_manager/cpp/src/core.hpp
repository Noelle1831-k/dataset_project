#pragma once
#include <map>
#include <string>
#include <vector>

#include "algo.hpp"

namespace backup {

struct UndoRecord {
    std::string op;
    std::string vid;
    int sid;
};

class Engine {
public:
    Engine();
    std::string handle(const std::string &line);

private:
    std::map<int, Volume> volumes_;
    int next_vid_;
    std::vector<UndoRecord> history_;

    std::string alloc_vid();
    Volume *find(const std::string &vid);
    Volume *find_name(const std::string &name);
    std::vector<const Volume *> sorted_volumes() const;
    ll total_snaps() const;
    Snap capture(Volume &vol, const std::string &kind, ll items);
    void do_create(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_backup(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_snap(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_restore(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_undo(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_list(const std::vector<std::string> &t, std::vector<std::string> &out);
    void do_stats(const std::vector<std::string> &t, std::vector<std::string> &out);
};

std::string format_capture(const std::string &cmd, const std::string &vid, const Snap &snap);
} // namespace backup
