#include "common.hpp"

using namespace std;

namespace engine {

Registry::Registry() = default;

bool Registry::has(const string& ident) const {
  return rows_.find(ident) != rows_.end();
}

Entity* Registry::get(const string& ident) {
  auto slot = rows_.find(ident);
  return slot == rows_.end() ? nullptr : &slot->second;
}

void Registry::add(const Entity& entity) {
  rows_[entity.ident] = entity;
  order_.push_back(entity.ident);
  ++registered_;
}

size_t Registry::size() const {
  return order_.size();
}

vector<Entity*> Registry::entities() {
  vector<Entity*> out;
  out.reserve(order_.size());
  for (const string& ident : order_) {
    out.push_back(&rows_.at(ident));
  }
  return out;
}

vector<EntityRow> Registry::snapshot() const {
  vector<EntityRow> out;
  out.reserve(order_.size());
  for (const string& ident : order_) {
    const Entity& entity = rows_.at(ident);
    out.push_back(EntityRow{entity.ident, entity.channel, entity.status,
                            entity.severity, entity.confidence, entity.nbytes});
  }
  return out;
}

void Registry::restore(const vector<EntityRow>& rows) {
  rows_.clear();
  order_.clear();
  for (const EntityRow& row : rows) {
    Entity entity;
    entity.ident = row.ident;
    entity.channel = row.channel;
    entity.status = row.status;
    entity.severity = row.severity;
    entity.confidence = row.confidence;
    entity.nbytes = row.nbytes;
    rows_[entity.ident] = entity;
    order_.push_back(entity.ident);
  }
}

void Registry::note_update() {
  ++updates_;
}

void Registry::note_auto_block() {
  ++auto_blocks_;
}

i64 Registry::registered_count() const {
  return registered_;
}

i64 Registry::update_count() const {
  return updates_;
}

i64 Registry::auto_block_count() const {
  return auto_blocks_;
}

}  // namespace engine
