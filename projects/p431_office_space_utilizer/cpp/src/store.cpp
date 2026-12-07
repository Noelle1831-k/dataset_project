#include "app.hpp"

using namespace std;

namespace app {

int Room::bps() const {
  if (capacity <= 0) {
    return 0;
  }
  return (occupancy * 10000) / capacity;
}

int Room::idle() const {
  return capacity - occupancy;
}

int Store::size() const {
  return static_cast<int>(index.size());
}

bool Store::has(const string &id) const {
  return index.find(id) != index.end();
}

Room *Store::get(const string &id) {
  auto it = index.find(id);
  if (it == index.end()) {
    return nullptr;
  }
  return &it->second;
}

bool Store::full() const {
  return size() >= MAX_ROOMS;
}

bool Store::insert(const Room &room) {
  if (has(room.id)) {
    return false;
  }
  index[room.id] = room;
  return true;
}

bool Store::drop(const string &id) {
  auto it = index.find(id);
  if (it == index.end()) {
    return false;
  }
  index.erase(it);
  return true;
}

vector<Room> Store::rooms() const {
  vector<Room> out;
  out.reserve(index.size());
  for (const auto &pair : index) {
    out.push_back(pair.second);
  }
  return out;
}

Snapshot Store::snapshot(const string &id) const {
  Snapshot snap;
  auto it = index.find(id);
  if (it == index.end()) {
    return snap;
  }
  snap.id = it->second.id;
  snap.zone = it->second.zone;
  snap.capacity = it->second.capacity;
  snap.area = it->second.area;
  snap.occupancy = it->second.occupancy;
  return snap;
}

bool Store::restore(const Snapshot &snap) {
  Room room;
  room.id = snap.id;
  room.zone = snap.zone;
  room.capacity = snap.capacity;
  room.area = snap.area;
  room.occupancy = snap.occupancy;
  index[room.id] = room;
  return true;
}

}  // namespace app
