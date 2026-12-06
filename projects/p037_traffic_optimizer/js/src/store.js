"use strict";

const MAX_ROADS = 4096;
const MIN_NODE = 1;
const MAX_NODE = 1000;

function makeRoad(roadId, src, dst, distance, speed, congestion, accidents) {
  return {
    roadId: roadId,
    src: src,
    dst: dst,
    distance: distance,
    speed: speed,
    congestion: congestion,
    accidents: accidents,
    active: true,
  };
}

class Store {
  constructor() {
    this.roads = [];
    this.byId = new Map();
  }

  find(roadId) {
    const road = this.byId.get(roadId);
    if (road !== undefined && road.active) {
      return road;
    }
    return null;
  }

  findAny(roadId) {
    for (let i = this.roads.length - 1; i >= 0; i -= 1) {
      if (this.roads[i].roadId === roadId) {
        return this.roads[i];
      }
    }
    return null;
  }

  add(road) {
    this.roads.push(road);
    this.byId.set(road.roadId, road);
    return road;
  }

  deactivate(road) {
    road.active = false;
    if (this.byId.get(road.roadId) === road) {
      this.byId.delete(road.roadId);
    }
  }

  activate(road) {
    road.active = true;
    this.byId.set(road.roadId, road);
  }

  activeRoads() {
    const result = [];
    for (let i = 0; i < this.roads.length; i += 1) {
      if (this.roads[i].active) {
        result.push(this.roads[i]);
      }
    }
    return result;
  }

  outgoing(node) {
    const result = [];
    for (let i = 0; i < this.roads.length; i += 1) {
      const road = this.roads[i];
      if (road.active && road.src === node) {
        result.push(road);
      }
    }
    return result;
  }

  activeCount() {
    let count = 0;
    for (let i = 0; i < this.roads.length; i += 1) {
      if (this.roads[i].active) {
        count += 1;
      }
    }
    return count;
  }
}

module.exports = { MAX_ROADS, MIN_NODE, MAX_NODE, makeRoad, Store };
