"use strict";

const MILE_CAP = 2000000000;

class Event {
  constructor(seq, mileage, cost, stype) {
    this.seq = seq;
    this.mileage = mileage;
    this.cost = cost;
    this.stype = stype;
  }
}

class Vehicle {
  constructor(vid, interval, odometer) {
    this.vid = vid;
    this.interval = interval;
    this.odometer = odometer;
    this.lastService = 0;
    this.nextDue = interval;
    this.totalCost = 0;
    this.serviceCount = 0;
    this.events = [];
  }
}

class Store {
  constructor() {
    this.vehicles = new Map();
    this.actions = [];
    this.nextSeq = 1;
  }

  find(vid) {
    return this.vehicles.get(vid);
  }

  nextVehicle(vid, interval, odometer) {
    return new Vehicle(vid, interval, odometer);
  }

  insert(vehicle) {
    this.vehicles.set(vehicle.vid, vehicle);
  }

  remove(vid) {
    return this.vehicles.delete(vid);
  }

  allVehicles() {
    const rows = [];
    for (const vehicle of this.vehicles.values()) {
      rows.push(vehicle);
    }
    return rows;
  }

  nextEventSeq() {
    const seq = this.nextSeq;
    this.nextSeq += 1;
    return seq;
  }

  vehicleCount() {
    return this.vehicles.size;
  }
}

module.exports = { MILE_CAP, Event, Vehicle, Store };
