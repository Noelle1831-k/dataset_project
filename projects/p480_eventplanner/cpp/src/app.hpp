#ifndef EVENTPLANNER_APP_HPP
#define EVENTPLANNER_APP_HPP

#include <string>
#include <vector>
#include <utility>

struct Vendor {
    int vid;
    std::string category;
    std::string name;
    int price;
    int capacity;
    int rating;
    std::string tags;
};

struct Event {
    int eid;
    std::string etype;
    int guests;
    int budget;
    int date;
    std::vector<std::string> reqs;
};

struct Store {
    std::vector<Vendor> vendors;
    std::vector<Event> events;
};

struct History {
    std::vector<Store> stack;
    int limit;
};

struct Plan {
    std::vector<std::pair<std::string, const Vendor *> > assigned;
    std::vector<std::string> missed;
    long long remaining;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int low, int high, int &out);
bool parse_category(const std::string &tok, std::string &out);
bool parse_name(const std::string &tok, std::string &out);
bool parse_tags(const std::string &tok, std::string &out);
bool parse_requirements(const std::string &tok, std::vector<std::string> &out);
bool parse_event_type(const std::string &tok, std::string &out);

Store new_store();
Vendor *find_vendor(Store &store, int vid);
Event *find_event(Store &store, int eid);
bool add_vendor(Store &store, const Vendor &vendor);
bool add_event(Store &store, const Event &event);
int vendor_count(const Store &store);

std::vector<std::string> cmd_event(Store &store, History &hist,
                                   const std::vector<std::string> &toks);
std::vector<std::string> cmd_vendor(Store &store, History &hist,
                                    const std::vector<std::string> &toks);
std::vector<std::string> cmd_update(Store &store, History &hist,
                                    const std::vector<std::string> &toks);
std::vector<std::string> cmd_remove(Store &store, History &hist,
                                    const std::vector<std::string> &toks);

void hist_push(History &hist, const Store &store);
History new_history();
bool hist_undo(History &hist, Store &store);
std::vector<std::string> cmd_undo(Store &store, History &hist);

std::vector<std::string> cmd_query(Store &store,
                                   const std::vector<std::string> &toks);

long long vendor_score(const Vendor &vendor, const Event &event);
bool eligible(const Vendor &vendor, const Event &event);
bool better(const Vendor &candidate, const Vendor &current, const Event &event);
Plan plan_event(Store &store, const Event &event);
std::vector<std::string> cmd_plan(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> cmd_recommend(Store &store,
                                       const std::vector<std::string> &toks);

long long median_price(std::vector<int> prices);
std::vector<std::string> cmd_stats(Store &store,
                                   const std::vector<std::string> &toks);

#endif
