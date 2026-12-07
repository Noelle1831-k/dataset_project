"use strict";

class City {
  constructor() {
    this.initialized = false;
    this.budget = 0;
    this.tick = 0;
    this.roads = [];
    this.signals = new Map();
    this.arrived = 0;
    this.moved = 0;
    this.delay = 0;
    this.peak = 0;
  }

  reset(budget) {
    this.initialized = true;
    this.budget = budget;
    this.tick = 0;
    this.roads = [];
    this.signals = new Map();
    this.arrived = 0;
    this.moved = 0;
    this.delay = 0;
    this.peak = 0;
  }

  roadIndex(roadId) {
    for (let index = 0; index < this.roads.length; index += 1) {
      if (this.roads[index].id === roadId) {
        return index;
      }
    }
    return -1;
  }

  road(roadId) {
    const index = this.roadIndex(roadId);
    if (index < 0) {
      return null;
    }
    return this.roads[index];
  }

  addRoad(road) {
    this.roads.push(road);
    return this.roads.length - 1;
  }

  dropRoad(index) {
    this.roads.splice(index, 1);
  }

  insertRoad(index, road) {
    this.roads.splice(index, 0, road);
  }

  setSignal(node, green, cycle) {
    this.signals.set(node, { green: green, cycle: cycle });
  }

  signal(node) {
    const entry = this.signals.get(node);
    return entry === undefined ? null : entry;
  }

  clearSignal(node) {
    this.signals.delete(node);
  }

  flushRoad() {
    return { id: "", src: "", dst: "", cap: 0, demand: 0, cost: 0,
      queue: 0, flow: 0, moved: 0 };
  }

  totalQueued() {
    let total = 0;
    for (const road of this.roads) {
      total += road.queue;
    }
    return total;
  }

  recordPeak() {
    const waiting = this.totalQueued();
    if (waiting > this.peak) {
      this.peak = waiting;
    }
    return waiting;
  }
}

module.exports = { City };
