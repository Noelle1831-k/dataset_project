#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

namespace app {

struct Study {
    std::string sid;
    std::string modality;
    int age;
    std::string region;
    std::vector<std::string> lesions;
};

struct Lesion {
    std::string lid;
    std::string sid;
    int area;
    int contrast;
    int margin;
    int count;
    int sev_bp;
    int malignant;
    void recompute();
    Lesion snapshot() const;
};

struct Frame {
    std::string kind;
    std::string lid;
    Lesion snap;
};

struct Store {
    std::map<std::string, Study> studies;
    std::map<std::string, Lesion> lesions;
    std::vector<std::string> order;
    std::vector<Frame> undo;
    void reset();
    void add_study(const Study &study);
    void add_lesion(const Lesion &lesion);
    bool remove_lesion(const std::string &lid);
    std::vector<Lesion> lesions_of(const std::string &sid) const;
    std::vector<Lesion> all_lesions() const;
    bool has_study(const std::string &sid) const;
    bool has_lesion(const std::string &lid) const;
};

const char *const MODALITIES[4] = {"CT", "MRI", "XR", "US"};
const int AREA_MIN = 1;
const int AREA_MAX = 100000;
const int BP_MIN = 0;
const int BP_MAX = 10000;
const int COUNT_MIN = 1;
const int COUNT_MAX = 50;
const int AGE_MIN = 0;
const int AGE_MAX = 120;
const int MAX_BATCH = 64;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
int clamp_value(int value, int low, int high);
bool valid_modality(const std::string &tok);
bool valid_field(const std::string &tok);
std::string tier_of(int sev_bp);
int severity_bp(int area, int contrast, int margin, int count);
int is_malignant(int area, int contrast, int margin);

std::string cmd_study(Store &store, const std::vector<std::string> &args);
std::string cmd_lesion(Store &store, const std::vector<std::string> &args);
std::string cmd_measure(Store &store, const std::vector<std::string> &args);
std::string cmd_update(Store &store, const std::vector<std::string> &args);
std::string cmd_delete(Store &store, const std::vector<std::string> &args);

int undo_depth(const Store &store);
bool undo_last(Store &store);
std::string cmd_undo(Store &store, const std::vector<std::string> &args);
int rollback_to(Store &store, int mark_value);

std::vector<Lesion> ordered_lesions(const std::vector<Lesion> &lesions);
std::string cmd_query(Store &store, const std::vector<std::string> &args);
bool match_field(const Lesion &lesion, const std::string &field, int value);
std::vector<Lesion> scan(Store &store, const std::string &field, int value);
int region_count(const Store &store, const std::string &region);
bool parse_rank_args(const std::vector<std::string> &args, int &out);

std::vector<Lesion> rank_all(const std::vector<Lesion> &lesions);
std::vector<Lesion> top_k(const std::vector<Lesion> &lesions, int k);
std::string cmd_rank(Store &store, const std::vector<std::string> &args);
std::string worst_tier(const std::vector<Lesion> &lesions);
int average_area(const std::vector<Lesion> &lesions);

int mean_bp(const std::vector<Lesion> &lesions);
int median_bp(const std::vector<Lesion> &lesions);
int count_critical(const std::vector<Lesion> &lesions);
int count_malignant(const std::vector<Lesion> &lesions);
void extremes(const std::vector<Lesion> &lesions, int &high, int &low);
void top_region(const Store &store, std::string &out_region, int &out_count);
std::string cmd_stats(Store &store);
std::string cmd_report(Store &store, const std::vector<std::string> &args);

std::string dispatch(Store &store, const std::vector<std::string> &toks);
std::string run_batch(Store &store, int k, std::istream &in);
int run_loop(std::istream &in);

}  // namespace app

#endif
