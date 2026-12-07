#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

extern const char *CATEGORY_NAMES[5];

struct Experience {
    std::string eid;
    std::string name;
    std::string cat;
    std::string loc;
    long long dur;
    long long cost;
    int seats;
    int rating;
    int reviews;
    int booked;
    bool active;
    Experience();
    Experience(const std::string &id, const std::string &nm,
               const std::string &category, const std::string &place,
               long long duration, long long price, int avail, int score);
    Experience clone() const;
    std::string line() const;
};

struct Booking {
    std::string bid;
    std::string eid;
    int qty;
    long long cost;
    bool active;
    Booking();
    Booking(const std::string &id, const std::string &exp, int count, long long price);
    Booking clone() const;
};

struct UndoRec {
    std::string kind;
    std::string eid;
    std::string bid;
    std::string cat;
    Experience snap;
    Booking bsnap;
    int old_rating;
    int old_reviews;
    int old_weight;
    UndoRec();
};

struct Store {
    std::vector<Experience> exps;
    std::vector<Booking> books;
    int next_book;
    int prefs[5];
    Store();
    Experience *find(const std::string &eid);
    Booking *find_booking(const std::string &bid);
    int free_exp_slot() const;
    bool put(const Experience &exp);
};

struct History {
    std::vector<UndoRec> items;
    void push(const UndoRec &rec);
    bool pop(UndoRec &out);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long lo, long long hi, long long &out);
bool valid_token(const std::string &tok);
bool valid_category(const std::string &tok);
bool valid_field(const std::string &tok);
int category_index(const std::string &tok);

std::vector<std::string> cmd_add(Store &store, History &hist,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmd_update(Store &store, History &hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_delete(Store &store, History &hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_book(Store &store, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_cancel(Store &store, History &hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_review(Store &store, History &hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_pref(Store &store, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_find(Store &store, History &,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_recommend(Store &store, History &,
                                       const std::vector<std::string> &tokens);
std::vector<std::string> cmd_stats(Store &store, History &,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmd_undo(Store &store, History &hist);

#endif
