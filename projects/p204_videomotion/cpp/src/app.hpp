#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_TIME = 1000000;
const int MAX_SCORE = 10000;
const int MAX_ID = 1000000000;

class CommandError {
public:
    std::string code;
    explicit CommandError(const std::string &value);
};

struct Event {
    int ident;
    int start;
    int end;
    int score;
    int duration() const;
};

struct Change {
    int kind;
    int ident;
    Event previous;
    Event next;
};

class Store {
public:
    std::vector<Event> events;
    int count() const;
    Event *find(int ident);
    const Event *find(int ident) const;
    bool contains(int ident) const;
    bool add_event(const Event &event);
    bool replace_event(const Event &event);
    bool remove_event(int ident);
    std::vector<Event> all_events() const;
};

class History {
public:
    std::vector<Change> changes;
    int size() const;
    void record_add(const Event &event);
    void record_update(const Event &before, const Event &after);
    void record_delete(const Event &event);
    int undo(Store &store);
};

class Mutations {
public:
    Store &store;
    History &history;
    Mutations(Store &target, History &log);
    bool add(int ident, int start, int end, int score);
    bool update(int ident, int start, int end, int score);
    bool remove(int ident);
    int undo();
};

namespace parser {
std::vector<std::string> tokens(const std::string &line);
void require_count(const std::vector<std::string> &items, int expected);
int parse_int(const std::string &text, int low, int high);
Event parse_event_args(const std::vector<std::string> &items);
}

namespace query {
bool overlaps(const Event &event, int low, int high);
std::vector<Event> query_range(const Store &store, int low, int high);
int covering_span(const std::vector<Event> &events);
}

namespace ranking {
std::vector<Event> top_events(const Store &store, int limit);
int rank_position(const Store &store, int ident);
}

namespace analytics {
struct Summary {
    int count;
    int total_duration;
    int coverage;
    int mean_score;
    int median_score;
};
int median_score(const std::vector<int> &scores);
Summary summarize(const Store &store);
}

#endif
