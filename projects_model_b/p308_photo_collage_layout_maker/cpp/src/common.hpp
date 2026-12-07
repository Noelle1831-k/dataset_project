#pragma once

#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using FieldMap = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Exists,
    Full,
    Range,
    Syntax
};

const char* status_code(Status status);

class ProtocolError {
public:
    Status status;
    explicit ProtocolError(Status value) : status(value) {}
};

struct IntPair {
    i64 first;
    i64 second;
};

struct Command {
    bool blank;
    std::string name;
    FieldMap fields;
};

Command parse_line(const std::string& line);
i64 parse_int(const std::string& raw, i64 low, i64 high);
std::string parse_ident(const std::string& raw);
IntPair parse_pair(const std::string& raw, i64 low, i64 high);
void require_exact(const FieldMap& fields, const std::vector<std::string>& required,
                   const std::vector<std::string>& optional = {});

struct Template {
    std::string id;
    std::string name;
    i64 canvas_w = 0;
    i64 canvas_h = 0;
    i64 capacity = 0;
};

struct Photo {
    std::string id;
    std::string template_id;
    i64 slot = 0;
    i64 x = 0;
    i64 y = 0;
    i64 w = 0;
    i64 h = 0;
    i64 border = 0;
    std::string effect = "none";
};

i64 photo_area(const Photo& photo);
i64 canvas_area(const Template& layout);
std::string frame_text(const Photo& photo);
bool valid_effect(const std::string& effect);
void check_frame(i64 x, i64 y, i64 w, i64 h, i64 canvas_w, i64 canvas_h);
Template make_template(const FieldMap& fields);
Photo make_photo(const FieldMap& fields, const Template& layout);
Photo adjusted_photo(const Photo& source, const FieldMap& fields);
Photo styled_photo(const Photo& source, const FieldMap& fields);

struct Registry {
    std::unordered_map<std::string, Template> templates;
    std::unordered_map<std::string, Photo> photos;

    bool has_template(const std::string& id) const;
    bool has_photo(const std::string& id) const;
    Template get_template(const std::string& id) const;
    Photo get_photo(const std::string& id) const;
    bool slot_used(const std::string& template_id, i64 slot) const;
    void add_template(const Template& layout);
    void add_photo(const Photo& photo);
    void replace_photo(const Photo& photo);
    std::vector<Photo> photos_for(const std::string& template_id) const;
    std::vector<Photo> all_photos() const;
};

struct Journal {
    std::vector<Registry> snapshots;
    void record(const Registry& registry);
    i64 remaining() const;
    std::pair<Registry, i64> rollback(const Registry& registry, i64 steps);
};

struct OperationEngine {
    Registry registry;
    Journal journal;

    std::vector<std::string> apply(const std::string& command, const FieldMap& fields);
    std::vector<std::string> create_layout(const FieldMap& fields);
    std::vector<std::string> place_photo(const FieldMap& fields);
    std::vector<std::string> adjust_photo(const FieldMap& fields);
    std::vector<std::string> style_photo(const FieldMap& fields);
    std::vector<std::string> rollback_state(const FieldMap& fields);
};

struct FilterRule {
    bool has_template = false;
    std::string template_id;
    bool has_effect = false;
    std::string effect;
    i64 min_w = 0;
    i64 max_w = 10000;
    i64 min_area = 0;
    i64 max_area = 100000000;
    std::string sort_mode = "area";
    i64 limit = 20;
};

FilterRule parse_filter(const FieldMap& fields);
std::vector<Photo> select_layers(const std::vector<Photo>& photos, const FieldMap& fields);
std::string render_photo(const Photo& photo);

struct Metrics {
    i64 count = 0;
    i64 area = 0;
    i64 coverage_bp = 0;
    i64 mean_area = 0;
    i64 median_area = 0;
    i64 p90_area = 0;
    i64 outliers = 0;
    i64 border_sum = 0;
};

Metrics compute_metrics(const Template& layout, const std::vector<Photo>& photos);
std::string render_report(const Template& layout, const std::vector<Photo>& photos);

Registry make_registry();
Journal make_journal();
std::vector<std::string> apply_command(OperationEngine& engine,
                                       const std::string& command,
                                       const FieldMap& fields);

}  // namespace engine

#endif
