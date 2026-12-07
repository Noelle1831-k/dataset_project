"use strict";

const MAX_ROUTES = 200;

class Route {
  constructor(rid, origin, dest, distance, minutes, cost, traffic) {
    this.rid = rid;
    this.origin = origin;
    this.dest = dest;
    this.distance = distance;
    this.minutes = minutes;
    this.cost = cost;
    this.traffic = traffic;
  }

  copy() {
    return new Route(this.rid, this.origin, this.dest, this.distance,
      this.minutes, this.cost, this.traffic);
  }

  fieldValue(field) {
    if (field === "distance") {
      return this.distance;
    }
    if (field === "minutes") {
      return this.minutes;
    }
    if (field === "cost") {
      return this.cost;
    }
    return this.traffic;
  }

  setField(field, value) {
    if (field === "distance") {
      this.distance = value;
    } else if (field === "minutes") {
      this.minutes = value;
    } else if (field === "cost") {
      this.cost = value;
    } else {
      this.traffic = value;
    }
  }
}

class Store {
  constructor() {
    this.routes = new Map();
  }

  size() {
    return this.routes.size;
  }

  get(rid) {
    return this.routes.get(rid);
  }

  hasCapacity() {
    return this.routes.size < MAX_ROUTES;
  }

  insert(route) {
    this.routes.set(route.rid, route);
  }

  remove(rid) {
    this.routes.delete(rid);
  }

  sortedRoutes() {
    const ids = Array.from(this.routes.keys()).sort((a, b) => a - b);
    return ids.map((rid) => this.routes.get(rid));
  }

  cityCount() {
    const names = new Set();
    for (const route of this.routes.values()) {
      names.add(route.origin);
      names.add(route.dest);
    }
    return names.size;
  }
}

module.exports = { MAX_ROUTES, Route, Store };
