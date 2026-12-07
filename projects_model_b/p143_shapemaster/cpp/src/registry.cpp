#include "common.hpp"

namespace engine {
size_t Registry::count() const { return items.size(); }

const Shape* Registry::find(const std::string& ident) const {
  auto found = items.find(ident);
  return found == items.end() ? nullptr : &found->second;
}

void Registry::add(const Shape& shape) {
  if (items.count(shape.id) != 0) throw ProtocolError("DUP_ID");
  items.emplace(shape.id, shape);
  total_defined += 1;
}

void Registry::replace(const Shape& shape) {
  auto found = items.find(shape.id);
  if (found == items.end()) throw ProtocolError("NOT_FOUND");
  found->second = shape;
}

void Registry::remove(const std::string& ident) {
  auto found = items.find(ident);
  if (found == items.end()) throw ProtocolError("NOT_FOUND");
  items.erase(found);
  total_removed += 1;
}

std::vector<Shape> Registry::shapes() const {
  std::vector<Shape> result;
  result.reserve(items.size());
  for (const auto& entry : items) result.push_back(entry.second);
  std::sort(result.begin(), result.end(),
            [](const Shape& left, const Shape& right) { return left.id < right.id; });
  return result;
}

std::vector<Shape> Registry::snapshot() const { return shapes(); }

void Registry::restore(const std::vector<Shape>& snapshot) {
  items.clear();
  for (const Shape& shape : snapshot) items.emplace(shape.id, shape.clone());
}

int Registry::layer_max() const {
  int best = 0;
  for (const auto& entry : items) best = std::max(best, entry.second.layer);
  return best;
}
}  // namespace engine
