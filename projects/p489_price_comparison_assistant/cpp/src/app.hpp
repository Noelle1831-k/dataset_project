#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Offer {
    std::string oid;
    std::string product;
    std::string retailer;
    long long base;
    long long ship;
    long long coupon;
    long long stock;
    long long rating;
    Offer();
    Offer(const std::string &o, const std::string &p, const std::string &r,
           long long b, long long s, long long c, long long st, long long ra);
    long long discounted() const;
    long long total() const;
    bool buyable() const;
};

struct Record {
    std::string kind;
    std::string id;
    bool has_before;
    Offer before;
    Record();
};

struct Store {
    std::map<std::string, Offer> items;
    std::vector<std::string> order;
    std::size_t capacity;
    Store();
    std::size_t size() const;
    bool full() const;
    Offer *get(const std::string &oid);
    const Offer *find(const std::string &oid) const;
    bool put(const Offer &offer);
    bool remove(const std::string &oid, Offer *out);
    std::vector<Offer> all() const;
    std::vector<Offer> by_product(const std::string &product) const;
    std::vector<Offer> buyable_by_product(const std::string &product) const;
};

struct History {
    std::vector<Record> frames;
    std::size_t capacity;
    History();
    std::size_t depth() const;
    void record(const Record &rec);
    int revert_update(Store &store, const Record &rec);
    int revert_add(Store &store, const Record &rec);
    int revert_delete(Store &store, const Record &rec);
    int undo(Store &store, int count);
    std::string describe() const;
};

struct Filters {
    bool ok;
    std::string product;
    bool has_max;
    long long max_total;
    bool has_min;
    long long min_rating;
    bool has_retailer;
    std::string retailer;
    Filters();
};

std::vector<std::string> tokenize(const std::string &line);
bool is_ident(const std::string &text);
bool parse_int(const std::string &text, long long *out);
bool parse_range(const std::string &text, long long low, long long high, long long *out);

Offer snapshot_of(const Offer &offer);
Record make_record(const std::string &kind, const Offer &offer, bool has_before);
bool create_offer(Store &store, const std::vector<std::string> &args, Record *rec, std::string *err);
bool set_field(Store &store, const std::vector<std::string> &args, Record *rec, std::string *err);
bool replace_fields(Store &store, const std::vector<std::string> &args, Record *rec, std::string *err);
bool delete_offer(Store &store, const std::vector<std::string> &args, Record *rec, std::string *err);

Filters parse_filters(const std::vector<std::string> &args);
bool matches(const Offer &offer, const Filters &filters);
std::vector<Offer> collect(const Store &store, const Filters &filters);
std::string format_offer(const Offer &offer);
std::string format_ranked(int pos, const Offer &offer);

bool compare_offer(const Offer &a, const Offer &b);
std::vector<Offer> sort_offers(const std::vector<Offer> &rows);
std::vector<Offer> top_k(const std::vector<Offer> &rows, std::size_t k);
std::vector<std::string> rank_lines(const std::vector<Offer> &rows);
std::vector<std::string> listing_lines(const std::vector<Offer> &rows);
bool cheapest(const std::vector<Offer> &rows, Offer *out);

long long integer_mean(const std::vector<long long> &values);
long long integer_median(const std::vector<long long> &values);
long long mean_abs_deviation(const std::vector<long long> &values, long long mean);
long long outlier_count(const std::vector<long long> &values);
std::string top_retailer(const std::vector<Offer> &rows);
std::vector<std::string> report(const std::string &product,
                                const std::vector<Offer> &all_rows,
                                const std::vector<Offer> &buyable_rows);
long long savings(long long base_total, long long best_total);

struct Engine {
    Store store;
    History history;
    std::string dispatch(const std::string &line);
};

#endif
