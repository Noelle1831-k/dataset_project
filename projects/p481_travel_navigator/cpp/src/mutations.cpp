#include "app.hpp"

using namespace std;

string add_place(Store &store, int pid, const string &name, const string &category) {
  if (store.has_place(pid)) {
    return "ERR DUP_ID";
  }
  if (store.extra_place()) {
    return "ERR CAPACITY";
  }
  Place place;
  place.pid = pid;
  place.name = name;
  place.category = category;
  place.landmark = 0;
  place.contact = 0;
  store.add_place(place);
  UndoEntry entry;
  entry.kind = "addplace";
  entry.pid = pid;
  entry.value = 0;
  record(store, entry);
  return "OK ADDPLACE " + to_string(pid);
}

string add_route(Store &store, int src, int dst, int minutes, const string &mode) {
  if (!store.has_place(src) || !store.has_place(dst)) {
    return "ERR NO_PLACE";
  }
  if (store.extra_route()) {
    return "ERR CAPACITY";
  }
  Route route = store.add_route(src, dst, minutes, mode);
  UndoEntry entry;
  entry.kind = "addroute";
  entry.pid = 0;
  entry.value = route.rid;
  record(store, entry);
  return "OK ADDROUTE " + to_string(src) + " " + to_string(dst) + " " + to_string(minutes);
}

string del_place(Store &store, int pid) {
  const Place *place = store.get_place(pid);
  if (place == nullptr) {
    return "ERR NO_PLACE";
  }
  Place snapshot = *place;
  vector<Route> removed = store.incident_routes(pid);
  for (size_t i = 0; i < removed.size(); i += 1) {
    store.routes.erase(removed[i].rid);
  }
  store.remove_place(pid);
  UndoEntry entry;
  entry.kind = "delplace";
  entry.pid = pid;
  entry.value = static_cast<int>(removed.size());
  entry.place = snapshot;
  entry.routes = removed;
  record(store, entry);
  return "OK DELPLACE " + to_string(pid) + " " + to_string(removed.size());
}

string mark(Store &store, int pid, int flag) {
  Place *place = store.get_place(pid);
  if (place == nullptr) {
    return "ERR NO_PLACE";
  }
  int old = place->landmark;
  place->landmark = flag;
  UndoEntry entry;
  entry.kind = "mark";
  entry.pid = pid;
  entry.value = old;
  record(store, entry);
  return "OK MARK " + to_string(pid) + " " + to_string(flag);
}

string contact(Store &store, int pid, int phone) {
  Place *place = store.get_place(pid);
  if (place == nullptr) {
    return "ERR NO_PLACE";
  }
  int old = place->contact;
  place->contact = phone;
  UndoEntry entry;
  entry.kind = "contact";
  entry.pid = pid;
  entry.value = old;
  record(store, entry);
  return "OK CONTACT " + to_string(pid) + " " + to_string(phone);
}
