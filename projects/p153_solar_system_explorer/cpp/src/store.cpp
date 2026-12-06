#include "app.hpp"

Body::Body() : orbit(0), radius(0), distance(0), discovered(0) {}

Body::Body(const string &bid, const string &name, const string &kind, const string &parent,
           ll orbit, ll radius, ll distance, ll discovered)
    : bid(bid), name(name), kind(kind), parent(parent),
      orbit(orbit), radius(radius), distance(distance), discovered(discovered) {}

string Body::row() const {
  return bid + " " + name + " " + kind + " " + parent + " " +
         to_string(orbit) + " " + to_string(radius) + " " +
         to_string(distance) + " " + to_string(discovered);
}

ll Body::rawField(const string &field) const {
  if (field == "orbit_days") {
    return orbit;
  }
  if (field == "radius_km") {
    return radius;
  }
  if (field == "distance_km") {
    return distance;
  }
  return discovered;
}

void Body::setField(const string &field, const string &text) {
  if (field == "name") {
    name = text;
  } else if (field == "kind") {
    kind = text;
  } else {
    parent = text;
  }
}

void Body::setField(const string &field, ll value) {
  if (field == "orbit_days") {
    orbit = value;
  } else if (field == "radius_km") {
    radius = value;
  } else if (field == "distance_km") {
    distance = value;
  } else {
    discovered = value;
  }
}

int Store::find(const string &bid) const {
  for (size_t i = 0; i < bodies.size(); i += 1) {
    if (bodies[i].bid == bid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

bool Store::has(const string &bid) const {
  return find(bid) >= 0;
}

Body *Store::get(const string &bid) {
  int index = find(bid);
  if (index < 0) {
    return nullptr;
  }
  return &bodies[static_cast<size_t>(index)];
}

void Store::insert(const Body &body) {
  bodies.push_back(body);
}

void Store::remove(const string &bid) {
  int index = find(bid);
  if (index < 0) {
    return;
  }
  bodies.erase(bodies.begin() + index);
}

vector<Body> Store::sortedBodies() const {
  vector<Body> copy = bodies;
  sort(copy.begin(), copy.end(), [](const Body &left, const Body &right) {
    return left.bid < right.bid;
  });
  return copy;
}

vector<string> Store::children(const string &bid) const {
  vector<string> found;
  for (size_t i = 0; i < bodies.size(); i += 1) {
    if (bodies[i].parent == bid) {
      found.push_back(bodies[i].bid);
    }
  }
  sort(found.begin(), found.end());
  return found;
}

bool Store::hasChildren(const string &bid) const {
  return !children(bid).empty();
}

vector<string> Store::chain(const string &bid) const {
  vector<string> path;
  string cursor = bid;
  int steps = 0;
  while (cursor != "-" && steps < MAX_CHAIN) {
    path.push_back(cursor);
    int index = find(cursor);
    if (index < 0) {
      return vector<string>();
    }
    cursor = bodies[static_cast<size_t>(index)].parent;
    steps += 1;
  }
  path.push_back("-");
  return path;
}

int Store::depth(const string &bid) const {
  vector<string> path = chain(bid);
  if (path.empty()) {
    return 0;
  }
  return static_cast<int>(path.size()) - 1;
}
