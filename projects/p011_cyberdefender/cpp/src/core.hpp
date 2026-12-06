#ifndef CD_CORE_HPP
#define CD_CORE_HPP

#include <string>
#include <vector>

#include "algo.hpp"

struct Event {
    std::string eid;
    std::string src;
    int sev;
    int conf;
    int count;
    std::vector<std::string> tags;

    Event(const std::string &id, const std::string &source, int s, int c);

    void bump();

    Event clone() const;

    bool has_tag(const std::string &tag) const;
};

class Store {
public:
    Store();

    Event *get(const std::string &eid);

    void add(const Event &ev);

    bool remove(const std::string &eid);

    int total() const;

    std::vector<Event> all() const;

    bool snapshot();

    bool restore(int &restored_count);

    int apply(const std::string &mode, const std::string &src, int k);

private:
    std::vector<std::string> order_;
    std::vector<Event> events_;
    std::vector<std::vector<Event> > history_;
    int cap_;
    int limit_;

    std::vector<Event>::iterator find_event(const std::string &eid);
};

std::string fmt_double(double x);

int parse_int(const std::string &tok, bool &ok);

bool is_id(const std::string &tok);

bool is_tag(const std::string &tok);

std::vector<std::string> tokenize(const std::string &line);

std::string execute(Store &store, const std::string &line);

#endif
