#include "common.hpp"

namespace engine {
i64 Shape::area() const {
  const i64 cell = w * h;
  if (kind == "TRI") return cell / 2;
  if (kind == "CIRCLE") return (3 * cell) / 4;
  if (kind == "POLY") return (4 * cell) / 5;
  return cell;
}

Shape Shape::clone() const { return Shape(*this); }

namespace dom {
const std::vector<std::string> KINDS = {"RECT", "CIRCLE", "TRI", "POLY"};
const std::vector<std::string> TINTS = {"RED", "BLUE", "GREEN", "GOLD", "GRAY"};
const std::vector<std::string> DEFINE_KEYS = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};
const std::vector<std::string> UPDATE_KEYS = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};
const i64 X_LIMIT = 10000;
const i64 SIZE_LIMIT = 10000;

namespace {
void check_geometry(const std::string& kind, i64 x, i64 y, i64 w, i64 h, int layer) {
  if (std::find(KINDS.begin(), KINDS.end(), kind) == KINDS.end()) {
    throw ProtocolError("BAD_ARG");
  }
  if (x < -X_LIMIT || x > X_LIMIT || y < -X_LIMIT || y > X_LIMIT) {
    throw ProtocolError("RANGE");
  }
  if (w < 1 || w > SIZE_LIMIT || h < 1 || h > SIZE_LIMIT) {
    throw ProtocolError("RANGE");
  }
  if (layer < 0 || layer > 9) throw ProtocolError("RANGE");
}
}  // namespace

Shape build_shape(const ArgMap& pairs) {
  lex::ensure_keys(pairs, DEFINE_KEYS);
  Shape shape;
  shape.id = lex::read_id(pairs);
  shape.kind = lex::read_enum(pairs, "kind", KINDS);
  shape.x = lex::read_int(pairs, "x", 0, -X_LIMIT, X_LIMIT);
  shape.y = lex::read_int(pairs, "y", 0, -X_LIMIT, X_LIMIT);
  shape.w = lex::read_int(pairs, "w", std::nullopt, 1, SIZE_LIMIT);
  shape.h = lex::read_int(pairs, "h", std::nullopt, 1, SIZE_LIMIT);
  shape.layer = static_cast<int>(lex::read_int(pairs, "layer", 0, 0, 9));
  shape.tint = lex::read_enum(pairs, "tint", TINTS, "GRAY");
  check_geometry(shape.kind, shape.x, shape.y, shape.w, shape.h, shape.layer);
  return shape;
}

Shape merge_shape(const Shape& shape, const ArgMap& pairs) {
  lex::ensure_keys(pairs, UPDATE_KEYS);
  if (pairs.empty()) throw ProtocolError("BAD_ARG");
  const std::string ident = lex::read_id(pairs);
  if (ident != shape.id) throw ProtocolError("BAD_ARG");
  Shape updated = shape;
  updated.kind = lex::read_enum(pairs, "kind", KINDS, shape.kind);
  updated.x = lex::read_int(pairs, "x", shape.x, -X_LIMIT, X_LIMIT);
  updated.y = lex::read_int(pairs, "y", shape.y, -X_LIMIT, X_LIMIT);
  updated.w = lex::read_int(pairs, "w", shape.w, 1, SIZE_LIMIT);
  updated.h = lex::read_int(pairs, "h", shape.h, 1, SIZE_LIMIT);
  updated.layer = static_cast<int>(lex::read_int(pairs, "layer", shape.layer, 0, 9));
  updated.tint = lex::read_enum(pairs, "tint", TINTS, shape.tint);
  check_geometry(updated.kind, updated.x, updated.y, updated.w, updated.h, updated.layer);
  return updated;
}
}  // namespace dom
}  // namespace engine
