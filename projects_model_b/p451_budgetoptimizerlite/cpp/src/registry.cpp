#include "common.hpp"

namespace engine {

bool Registry::has(const std::string &ident) const {
  return by_id_.find(ident) != by_id_.end();
}

Envelope *Registry::get(const std::string &ident) {
  auto entry = by_id_.find(ident);
  if (entry == by_id_.end()) {
    return nullptr;
  }
  return &entry->second;
}

const Envelope *Registry::find(const std::string &ident) const {
  auto entry = by_id_.find(ident);
  if (entry == by_id_.end()) {
    return nullptr;
  }
  return &entry->second;
}

void Registry::add(const Envelope &env) {
  if (by_id_.find(env.ident) == by_id_.end()) {
    order_.push_back(env.ident);
  }
  by_id_[env.ident] = env;
}

bool Registry::drop(const std::string &ident) {
  auto entry = by_id_.find(ident);
  if (entry == by_id_.end()) {
    return false;
  }
  by_id_.erase(entry);
  order_.erase(std::remove(order_.begin(), order_.end(), ident), order_.end());
  return true;
}

std::size_t Registry::count() const {
  return order_.size();
}

std::vector<Envelope> Registry::items() const {
  std::vector<Envelope> out;
  out.reserve(order_.size());
  for (const std::string &ident : order_) {
    out.push_back(by_id_.at(ident));
  }
  return out;
}

void Registry::load(const std::vector<Envelope> &envelopes) {
  by_id_.clear();
  order_.clear();
  for (const Envelope &env : envelopes) {
    add(env);
  }
}

i64 Registry::totalLimit() const {
  i64 total = 0;
  for (const std::string &ident : order_) {
    total += by_id_.at(ident).limit;
  }
  return total;
}

i64 Registry::totalSpent() const {
  i64 total = 0;
  for (const std::string &ident : order_) {
    total += by_id_.at(ident).spent;
  }
  return total;
}

std::size_t Registry::countStatus(const std::string &status) const {
  std::size_t total = 0;
  for (const std::string &ident : order_) {
    if (statusOf(by_id_.at(ident)) == status) {
      total += 1;
    }
  }
  return total;
}

std::vector<i64> Registry::spentValues() const {
  std::vector<i64> out;
  for (const std::string &ident : order_) {
    out.push_back(by_id_.at(ident).spent);
  }
  return out;
}

}  // namespace engine
