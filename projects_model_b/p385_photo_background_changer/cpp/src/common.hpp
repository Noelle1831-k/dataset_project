#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Range,
    Duplicate,
    NotFound,
    Empty,
    Version
};

constexpr i64 MAX_SIDE = 20000;
constexpr int MAX_PHOTOS = 200;
constexpr i64 MAX_STEPS = 100;

struct Photo {
    std::string photo_id;
    i64 width = 0;
    i64 height = 0;
    i64 subject_px = 0;
    std::string bg_style;
    std::string state;
    i64 score = 0;
    i64 mask_px = 0;
    i64 radius = 0;
    i64 tolerance = 0;
    i64 version = 1;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> pairs;
};

struct Registry {
    std::unordered_map<std::string, Photo> photos;
};

struct Journal {
    std::unordered_map<std::string, std::vector<Photo>> history;
};

struct OperationResult {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

Status lex_tokenize(const std::string &line, ParsedLine &parsed);
Status lex_decode_int(const std::string &text, i64 low, i64 high, i64 &value);
Status lex_decode_enum(const std::string &text,
                       const std::vector<std::string> &allowed,
                       std::string &value);
Status lex_check_keys(const std::map<std::string, std::string> &pairs,
                      const std::vector<std::string> &allowed);
Status lex_require_keys(const std::map<std::string, std::string> &pairs,
                        const std::vector<std::string> &required);
bool lex_identifier(const std::string &value);
bool lex_blank(const std::string &line);

i64 dom_bounded(i64 value, i64 low, i64 high);
i64 dom_coverage_bp(i64 pixels, i64 total_px);
i64 dom_total_px(const Photo &photo);
Photo dom_make_photo(const std::string &photo_id, i64 width, i64 height,
                     i64 subject_px, const std::string &bg_style);
i64 dom_score_for_mask(i64 mask_px, i64 subject_px);
i64 dom_score_after_refine(i64 score, i64 radius, i64 tolerance);

int reg_count(const Registry &registry);
Photo *reg_get(Registry &registry, const std::string &photo_id);
const Photo *reg_get(const Registry &registry, const std::string &photo_id);
bool reg_add(Registry &registry, const Photo &photo);
bool reg_replace(Registry &registry, const Photo &photo);
std::vector<Photo> reg_all(const Registry &registry);
std::map<std::string, i64> reg_style_counts(const Registry &registry);

void jrn_record(Journal &journal, const Photo &photo);
bool jrn_rewind(Journal &journal, const std::string &photo_id, i64 steps,
                Photo &snapshot);
std::size_t jrn_depth(const Journal &journal, const std::string &photo_id);

OperationResult ops_register(Registry &registry, Journal &journal,
                             const std::map<std::string, std::string> &pairs);
OperationResult ops_mask(Registry &registry, Journal &journal,
                         const std::map<std::string, std::string> &pairs);
OperationResult ops_replace(Registry &registry, Journal &journal,
                            const std::map<std::string, std::string> &pairs);
OperationResult ops_refine(Registry &registry, Journal &journal,
                           const std::map<std::string, std::string> &pairs);
OperationResult ops_rollback(Registry &registry, Journal &journal,
                             const std::map<std::string, std::string> &pairs);

Status srch_filter(const std::vector<Photo> &photos,
                   const std::map<std::string, std::string> &pairs,
                   std::size_t &match_count, std::vector<Photo> &rows);
std::string srch_row_line(const Photo &photo);

std::string met_summary_line(const std::vector<Photo> &photos);
std::string met_report_line(const Photo &photo);

}  // namespace engine

#endif
