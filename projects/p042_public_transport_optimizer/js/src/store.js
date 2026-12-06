"use strict";

// Entity containers for stops and directed routes plus indexing helpers.

const parser = require("./parser");

class Store {
  constructor() {
    this.stops = Object.create(null);
    this.routes = Object.create(null);
  }

  stopCount() {
    return Object.keys(this.stops).length;
  }

  routeCount() {
    return Object.keys(this.routes).length;
  }

  hasStop(stopId) {
    return Object.prototype.hasOwnProperty.call(this.stops, stopId);
  }

  hasRoute(routeId) {
    return Object.prototype.hasOwnProperty.call(this.routes, routeId);
  }

  getRoute(routeId) {
    return this.hasRoute(routeId) ? this.routes[routeId] : null;
  }

  getZone(stopId) {
    return this.hasStop(stopId) ? this.stops[stopId] : undefined;
  }

  addStop(stopId, zone) {
    if (this.stopCount() >= parser.MAX_STOPS) {
      return false;
    }
    this.stops[stopId] = zone;
    return true;
  }

  removeStop(stopId) {
    if (!this.hasStop(stopId)) {
      return undefined;
    }
    const zone = this.stops[stopId];
    delete this.stops[stopId];
    return zone;
  }

  addRoute(route) {
    if (!this.hasRoute(route.id) && this.routeCount() >= parser.MAX_ROUTES) {
      return false;
    }
    this.routes[route.id] = route;
    return true;
  }

  removeRoute(routeId) {
    if (!this.hasRoute(routeId)) {
      return null;
    }
    const route = this.routes[routeId];
    delete this.routes[routeId];
    return route;
  }

  stopIds() {
    return Object.keys(this.stops);
  }

  routeIds() {
    return Object.keys(this.routes);
  }

  routesFrom(stopId) {
    const selected = [];
    for (const routeId of this.routeIds()) {
      const route = this.routes[routeId];
      if (route.from === stopId) {
        selected.push(route);
      }
    }
    return selected;
  }

  outDegree(stopId) {
    let count = 0;
    for (const routeId of this.routeIds()) {
      if (this.routes[routeId].from === stopId) {
        count += 1;
      }
    }
    return count;
  }

  inDegree(stopId) {
    let count = 0;
    for (const routeId of this.routeIds()) {
      if (this.routes[routeId].to === stopId) {
        count += 1;
      }
    }
    return count;
  }

  zoneCount() {
    const seen = Object.create(null);
    for (const stopId of this.stopIds()) {
      seen[this.stops[stopId]] = true;
    }
    return Object.keys(seen).length;
  }
}

module.exports = { Store };
