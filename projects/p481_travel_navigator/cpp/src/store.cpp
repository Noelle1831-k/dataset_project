#include "app.hpp"

using namespace std;

Store::Store() : next_rid(1) {}

int Store::place_count() const {
  return static_cast<int>(places.size());
}

int Store::route_count() const {
  return static_cast<int>(routes.size());
}

bool Store::has_place(int pid) const {
  return places.find(pid) != places.end();
}

const Place *Store::get_place(int pid) const {
  map<int, Place>::const_iterator it = places.find(pid);
  if (it == places.end()) {
    return nullptr;
  }
  return &it->second;
}

Place *Store::get_place(int pid) {
  map<int, Place>::iterator it = places.find(pid);
  if (it == places.end()) {
    return nullptr;
  }
  return &it->second;
}

void Store::add_place(const Place &place) {
  places[place.pid] = place;
}

void Store::remove_place(int pid) {
  places.erase(pid);
}

Route Store::add_route(int src, int dst, int minutes, const string &mode) {
  Route route;
  route.rid = next_rid;
  route.src = src;
  route.dst = dst;
  route.minutes = minutes;
  route.mode = mode;
  routes[route.rid] = route;
  next_rid += 1;
  return route;
}

vector<Route> Store::incident_routes(int pid) const {
  vector<Route> found;
  for (map<int, Route>::const_iterator it = routes.begin(); it != routes.end(); it++) {
    const Route &route = it->second;
    if (route.src == pid || route.dst == pid) {
      found.push_back(route);
    }
  }
  return found;
}

int Store::degree(int pid) const {
  int total = 0;
  for (map<int, Route>::const_iterator it = routes.begin(); it != routes.end(); it++) {
    if (it->second.src == pid || it->second.dst == pid) {
      total += 1;
    }
  }
  return total;
}

int Store::landmark_count() const {
  int total = 0;
  for (map<int, Place>::const_iterator it = places.begin(); it != places.end(); it++) {
    if (it->second.landmark == 1) {
      total += 1;
    }
  }
  return total;
}

int Store::contact_count() const {
  int total = 0;
  for (map<int, Place>::const_iterator it = places.begin(); it != places.end(); it++) {
    if (it->second.contact > 0) {
      total += 1;
    }
  }
  return total;
}

bool Store::extra_place() const {
  return place_count() >= MAX_PLACES;
}

bool Store::extra_route() const {
  return route_count() >= MAX_ROUTES;
}
