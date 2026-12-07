#pragma once

#include <cstddef>
#include <string>
#include <vector>

const int CAPACITY = 4096;
const int STATUS_COUNT = 4;

struct Threat {
    std::string id;
    int severity;
    int confidence;
    std::string source;
    int status;

    Threat() : severity(1), confidence(0), status(0) {
    }
};

struct Action {
    std::string kind;
    Threat snapshot;
};

Threat make_threat(const std::string &id, int severity, int confidence,
                   const std::string &source, int status);

struct Store {
    std::vector<Threat> items;

    Store();
    int count() const;
    bool full() const;
    Threat *find(const std::string &id);
    int index_of(const std::string &id) const;
    bool insert(const Threat &record);
    bool remove(const std::string &id, Threat &removed);
    bool replace(const std::string &id, const Threat &record);
    std::vector<std::string> all_ids() const;
    void clear();
};

struct History {
    std::vector<Action> actions;

    History();
    void record(const std::string &kind, const Threat &snapshot);
    bool empty() const;
    std::size_t size() const;
    const Action *peek() const;
    std::string undo(Store &store);
    void clear();
};

namespace Parser {
std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &text);
bool parse_int(const std::string &text, int &value, int minimum, int maximum);
int parse_status(const std::string &text);
std::string status_name(int code);
bool exact_args(const std::vector<std::string> &tokens, std::size_t count);
int parse_sign(const std::string &text);
}

namespace Mutations {
std::string add(Store &store, History &history,
                const std::vector<std::string> &args);
std::string update(Store &store, History &history,
                   const std::vector<std::string> &args);
std::string triage(Store &store, History &history,
                   const std::vector<std::string> &args);
std::string remove(Store &store, History &history,
                   const std::vector<std::string> &args);
std::string undo(Store &store, History &history,
                 const std::vector<std::string> &args);
std::string dispatch(Store &store, History &history,
                     const std::string &command,
                     const std::vector<std::string> &args, bool &handled);
}

namespace Query {
bool matches(const Threat &record, int status_code, int minimum_severity);
std::vector<std::string> list_threats(Store &store,
                                      const std::vector<std::string> &args);
std::vector<Threat *> scan_for_status(Store &store, int wanted);
Threat *first_above(Store &store, int threshold);
}

namespace Ranking {
bool rank_key(const Threat &left, const Threat &right);
std::vector<Threat *> qualified(Store &store, int minimum_confidence);
std::vector<std::string> rank(Store &store,
                              const std::vector<std::string> &args);
Threat *best(Store &store);
}

namespace Analytics {
int mean_floor(int total, int count);
int median_confidence(const std::vector<int> &values);
std::vector<std::string> stats(Store &store,
                               const std::vector<std::string> &args);
}
