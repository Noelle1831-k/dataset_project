#include "common.hpp"

namespace engine {
namespace srch {
namespace {
const std::vector<std::string> FILTER_KEYS = {
    "kind", "layer", "tint", "min_area", "max_area", "min_w", "max_w", "sort", "limit"};
const std::vector<std::string> SORTS = {"id", "area", "layer"};
const i64 MAX_AREA = 100000000;

struct Criteria {
  std::optional<std::string> kind;
  std::optional<std::string> tint;
  std::optional<i64> layer;
  std::optional<i64> min_area;
  std::optional<i64> max_area;
  std::optional<i64> min_w;
  std::optional<i64> max_w;
  std::string order = "id";
  std::optional<size_t> limit;
};

Criteria parse_criteria(const ArgMap& pairs) {
  lex::ensure_keys(pairs, FILTER_KEYS);
  Criteria criteria;
  if (pairs.count("kind") != 0) criteria.kind = lex::read_enum(pairs, "kind", dom::KINDS);
  if (pairs.count("tint") != 0) criteria.tint = lex::read_enum(pairs, "tint", dom::TINTS);
  if (pairs.count("layer") != 0) criteria.layer = lex::read_int(pairs, "layer", 0, 0, 9);
  if (pairs.count("min_area") != 0) {
    criteria.min_area = lex::read_int(pairs, "min_area", 0, 0, MAX_AREA);
  }
  if (pairs.count("max_area") != 0) {
    criteria.max_area = lex::read_int(pairs, "max_area", 0, 0, MAX_AREA);
  }
  if (pairs.count("min_w") != 0) criteria.min_w = lex::read_int(pairs, "min_w", 0, 1, 10000);
  if (pairs.count("max_w") != 0) criteria.max_w = lex::read_int(pairs, "max_w", 0, 1, 10000);
  criteria.order = lex::read_enum(pairs, "sort", SORTS, "id");
  if (pairs.count("limit") != 0) {
    criteria.limit = static_cast<size_t>(lex::read_int(pairs, "limit", 0, 1, 1000));
  }
  if (criteria.min_area && criteria.max_area && *criteria.min_area > *criteria.max_area) {
    throw ProtocolError("RANGE");
  }
  if (criteria.min_w && criteria.max_w && *criteria.min_w > *criteria.max_w) {
    throw ProtocolError("RANGE");
  }
  return criteria;
}

bool matches(const Shape& shape, const Criteria& criteria) {
  const i64 area = shape.area();
  if (criteria.kind && shape.kind != *criteria.kind) return false;
  if (criteria.tint && shape.tint != *criteria.tint) return false;
  if (criteria.layer && shape.layer != *criteria.layer) return false;
  if (criteria.min_area && area < *criteria.min_area) return false;
  if (criteria.max_area && area > *criteria.max_area) return false;
  if (criteria.min_w && shape.w < *criteria.min_w) return false;
  if (criteria.max_w && shape.w > *criteria.max_w) return false;
  return true;
}
}  // namespace

std::string render_filter(const std::vector<Shape>& shapes, const ArgMap& pairs) {
  Criteria criteria = parse_criteria(pairs);
  std::vector<Shape> chosen;
  for (const Shape& shape : shapes) {
    if (matches(shape, criteria)) chosen.push_back(shape);
  }
  if (criteria.order == "area") {
    std::sort(chosen.begin(), chosen.end(), [](const Shape& left, const Shape& right) {
      if (left.area() != right.area()) return left.area() > right.area();
      return left.id < right.id;
    });
  } else if (criteria.order == "layer") {
    std::sort(chosen.begin(), chosen.end(), [](const Shape& left, const Shape& right) {
      if (left.layer != right.layer) return left.layer > right.layer;
      return left.id < right.id;
    });
  } else {
    std::sort(chosen.begin(), chosen.end(),
              [](const Shape& left, const Shape& right) { return left.id < right.id; });
  }
  if (criteria.limit && chosen.size() > *criteria.limit) chosen.resize(*criteria.limit);
  std::string ids;
  for (size_t index = 0; index < chosen.size(); ++index) {
    if (index != 0) ids += ",";
    ids += chosen[index].id;
  }
  if (ids.empty()) ids = "-";
  return "OK FILTER count=" + std::to_string(chosen.size()) + " ids=" + ids;
}
}  // namespace srch
}  // namespace engine
