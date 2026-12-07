#include "common.hpp"

namespace engine {
namespace {
const std::vector<std::string> UPDATE_KEYS = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};
}

std::string Engine::define(const ArgMap& pairs) {
  Shape shape = dom::build_shape(pairs);
  registry.add(shape);
  const i64 revision = journal.record(registry, "DEFINE");
  return "OK DEFINE id=" + shape.id + " area=" + std::to_string(shape.area()) +
         " revision=" + std::to_string(revision);
}

std::string Engine::update(const ArgMap& pairs) {
  lex::ensure_keys(pairs, UPDATE_KEYS);
  const std::string ident = lex::read_id(pairs);
  const Shape* current = registry.find(ident);
  if (current == nullptr) throw ProtocolError("NOT_FOUND");
  Shape updated = dom::merge_shape(*current, pairs);
  registry.replace(updated);
  const i64 revision = journal.record(registry, "UPDATE");
  return "OK UPDATE id=" + updated.id + " area=" + std::to_string(updated.area()) +
         " revision=" + std::to_string(revision);
}

std::string Engine::remove(const ArgMap& pairs) {
  lex::ensure_keys(pairs, {"id"});
  const std::string ident = lex::read_id(pairs);
  registry.remove(ident);
  const i64 revision = journal.record(registry, "REMOVE");
  return "OK REMOVE id=" + ident + " revision=" + std::to_string(revision);
}

std::string Engine::rollback(const ArgMap& pairs) {
  lex::ensure_keys(pairs, {"steps"});
  const i64 steps = lex::read_int(pairs, "steps", std::nullopt, 1, 10000);
  const i64 revision = journal.rollback(registry, steps);
  return "OK ROLLBACK revision=" + std::to_string(revision) +
         " shapes=" + std::to_string(registry.count());
}
}  // namespace engine
