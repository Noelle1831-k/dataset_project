"use strict";

const { KINDS } = require("./parser");

const MAX_CHAIN = 10000;

class Body {
  constructor(bid, name, kind, parent, orbit, radius, distance, discovered) {
    this.bid = bid;
    this.name = name;
    this.kind = kind;
    this.parent = parent;
    this.orbit = orbit;
    this.radius = radius;
    this.distance = distance;
    this.discovered = discovered;
  }

  clone() {
    return new Body(this.bid, this.name, this.kind, this.parent,
      this.orbit, this.radius, this.distance, this.discovered);
  }

  row() {
    return [this.bid, this.name, this.kind, this.parent, String(this.orbit),
      String(this.radius), String(this.distance), String(this.discovered)].join(" ");
  }

  rawField(field) {
    if (field === "orbit_days") {
      return this.orbit;
    }
    if (field === "radius_km") {
      return this.radius;
    }
    if (field === "distance_km") {
      return this.distance;
    }
    return this.discovered;
  }

  setField(field, value) {
    if (field === "name") {
      this.name = value;
    } else if (field === "kind") {
      this.kind = value;
    } else if (field === "parent") {
      this.parent = value;
    } else if (field === "orbit_days") {
      this.orbit = value;
    } else if (field === "radius_km") {
      this.radius = value;
    } else if (field === "distance_km") {
      this.distance = value;
    } else {
      this.discovered = value;
    }
  }
}

class Store {
  constructor() {
    this.bodies = new Map();
  }

  get(bid) {
    const body = this.bodies.get(bid);
    return body === undefined ? null : body;
  }

  has(bid) {
    return this.bodies.has(bid);
  }

  insert(body) {
    this.bodies.set(body.bid, body);
  }

  remove(bid) {
    this.bodies.delete(bid);
  }

  sortedBodies() {
    const list = Array.from(this.bodies.values());
    list.sort((left, right) => {
      if (left.bid < right.bid) {
        return -1;
      }
      if (left.bid > right.bid) {
        return 1;
      }
      return 0;
    });
    return list;
  }

  children(bid) {
    const found = [];
    for (const body of this.bodies.values()) {
      if (body.parent === bid) {
        found.push(body.bid);
      }
    }
    found.sort();
    return found;
  }

  hasChildren(bid) {
    return this.children(bid).length > 0;
  }

  chain(bid) {
    const path = [];
    let cursor = bid;
    let steps = 0;
    while (cursor !== "-" && steps < MAX_CHAIN) {
      path.push(cursor);
      const body = this.get(cursor);
      if (body === null) {
        return null;
      }
      cursor = body.parent;
      steps += 1;
    }
    path.push("-");
    return path;
  }

  depth(bid) {
    const path = this.chain(bid);
    if (path === null) {
      return 0;
    }
    return path.length - 1;
  }

  kindCounts() {
    const tally = {};
    for (const kind of KINDS) {
      tally[kind] = 0;
    }
    for (const body of this.bodies.values()) {
      if (tally[body.kind] === undefined) {
        tally[body.kind] = 1;
      } else {
        tally[body.kind] += 1;
      }
    }
    return tally;
  }
}

module.exports = { Body, Store, MAX_CHAIN };
