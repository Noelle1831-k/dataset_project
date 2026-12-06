"use strict";

const MAX_PLACES = 1024;
const MAX_ROUTES = 8192;
const HISTORY_CAP = 256;

function makePlace(pid, name, category) {
  return { pid, name, category, landmark: 0, contact: 0 };
}

function clonePlace(place) {
  return {
    pid: place.pid,
    name: place.name,
    category: place.category,
    landmark: place.landmark,
    contact: place.contact,
  };
}

function makeRoute(rid, src, dst, minutes, mode) {
  return { rid, src, dst, minutes, mode };
}

function cloneRoute(route) {
  return makeRoute(route.rid, route.src, route.dst, route.minutes, route.mode);
}

class Store {
  constructor() {
    this.places = new Map();
    this.routes = new Map();
    this.nextRid = 1;
    this.history = [];
  }

  placeCount() {
    return this.places.size;
  }

  routeCount() {
    return this.routes.size;
  }

  hasPlace(pid) {
    return this.places.has(pid);
  }

  getPlace(pid) {
    return this.places.get(pid);
  }

  addPlace(place) {
    this.places.set(place.pid, place);
  }

  removePlace(pid) {
    this.places.delete(pid);
  }

  addRoute(src, dst, minutes, mode) {
    const route = makeRoute(this.nextRid, src, dst, minutes, mode);
    this.routes.set(route.rid, route);
    this.nextRid += 1;
    return route;
  }

  incidentRoutes(pid) {
    const found = [];
    const rids = Array.from(this.routes.keys()).sort((a, b) => a - b);
    for (const rid of rids) {
      const route = this.routes.get(rid);
      if (route.src === pid || route.dst === pid) {
        found.push(route);
      }
    }
    return found;
  }

  degree(pid) {
    let total = 0;
    for (const route of this.routes.values()) {
      if (route.src === pid || route.dst === pid) {
        total += 1;
      }
    }
    return total;
  }

  landmarkCount() {
    let total = 0;
    for (const place of this.places.values()) {
      if (place.landmark === 1) {
        total += 1;
      }
    }
    return total;
  }

  contactCount() {
    let total = 0;
    for (const place of this.places.values()) {
      if (place.contact > 0) {
        total += 1;
      }
    }
    return total;
  }

  extraPlace() {
    return this.places.size >= MAX_PLACES;
  }

  extraRoute() {
    return this.routes.size >= MAX_ROUTES;
  }
}

module.exports = {
  MAX_PLACES,
  MAX_ROUTES,
  HISTORY_CAP,
  makePlace,
  clonePlace,
  makeRoute,
  cloneRoute,
  Store,
};
