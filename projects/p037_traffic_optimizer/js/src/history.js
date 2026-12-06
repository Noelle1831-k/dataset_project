"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  recordAdd(road) {
    this.entries.push({ action: "ADD", road: road });
  }

  recordUpdate(road, congestion, accidents) {
    this.entries.push({
      action: "UPDATE",
      road: road,
      congestion: congestion,
      accidents: accidents,
    });
  }

  recordDelete(road) {
    this.entries.push({ action: "DEL", road: road });
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const record = this.entries.pop();
    const road = record.road;
    if (record.action === "ADD") {
      if (road.active) {
        store.deactivate(road);
      }
    } else if (record.action === "UPDATE") {
      road.congestion = record.congestion;
      road.accidents = record.accidents;
      if (!road.active) {
        store.activate(road);
      }
    } else if (record.action === "DEL") {
      if (!road.active) {
        store.activate(road);
      }
    }
    return record.action;
  }

  size() {
    return this.entries.length;
  }
}

module.exports = { History };
