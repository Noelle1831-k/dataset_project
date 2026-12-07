#include "app.hpp"

using namespace std;

namespace app {

string add_room(Store &store, History &journal, const vector<string> &parts) {
  Room room;
  string err = parse_room_args(parts, room);
  if (!err.empty()) {
    return err;
  }
  if (store.full()) {
    return ERR_FULL;
  }
  if (store.has(room.id)) {
    return ERR_DUP;
  }
  store.insert(room);
  journal.push("add", store.snapshot(room.id), 0);
  return "OK ADD " + room.id;
}

string set_occupancy(Store &store, History &journal, const vector<string> &parts) {
  string id;
  int occupants = 0;
  string err = parse_occ_args(parts, id, occupants);
  if (!err.empty()) {
    return err;
  }
  Room *room = store.get(id);
  if (room == nullptr) {
    return ERR_NOTFOUND;
  }
  if (occupants > room->capacity) {
    return ERR_CAP;
  }
  int previous = room->occupancy;
  if (previous != occupants) {
    journal.push("occ", store.snapshot(id), previous);
    room->occupancy = occupants;
  }
  return "OK OCC " + id + " " + to_string(occupants);
}

string delete_room(Store &store, History &journal, const vector<string> &parts) {
  string id;
  string err = parse_id_args(parts, 2, id);
  if (!err.empty()) {
    return err;
  }
  Room *room = store.get(id);
  if (room == nullptr) {
    return ERR_NOTFOUND;
  }
  journal.push("del", store.snapshot(id), room->occupancy);
  store.drop(id);
  return "OK DEL " + id;
}

}  // namespace app
