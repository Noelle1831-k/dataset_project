#ifndef TASKARRANGER_APP_HPP
#define TASKARRANGER_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

constexpr int kDayMinutes = 1440;
constexpr int kMaxId = 16;
constexpr int kMaxTitle = 24;
constexpr int kMaxPriority = 5;
constexpr int kMaxDuration = 480;
constexpr int kSlotStep = 5;

const std::vector<std::string> &categories();

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool valid_id(const std::string &text);
bool valid_title(const std::string &text);
bool valid_category(const std::string &text);
bool valid_priority(int value);
bool valid_duration(int value);
bool valid_start(int value);
bool valid_span(int start, int duration);

struct Task {
    std::string task_id;
    std::string title;
    std::string category;
    int priority = 0;
    int duration = 0;
    int start = -1;

    std::string render() const;
};

struct Store {
    std::vector<Task> items;

    Task *find(const std::string &task_id);
    const Task *find(const std::string &task_id) const;
    void add(const Task &task);
    void remove(const std::string &task_id);
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &state);
    bool overlaps(int start, int duration, const std::string &skip_id) const;
};

struct History {
    std::vector<std::vector<Task>> frames;

    void record(const std::vector<Task> &state);
    bool undo(Store &store);
    std::size_t depth() const;
};

std::string do_add(Store &store, const std::vector<std::string> &args);
std::string do_update(Store &store, const std::vector<std::string> &args);
std::string do_delete(Store &store, const std::vector<std::string> &args);
std::string do_schedule(Store &store, const std::vector<std::string> &args);

std::vector<std::string> render_list(Store &store, const std::vector<std::string> &args);
std::vector<std::string> render_top(Store &store, const std::vector<std::string> &args);
std::vector<std::string> render_stats(const Store &store);

#endif
