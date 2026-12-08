"use strict";

// Insertion-ordered indexed repository with aggregate counters.

const { DomainError } = require("./domain");

function createRegistry() {
  const vehicles = new Map();
  const order = [];

  function count() {
    return vehicles.size;
  }

  function get(vehicleId) {
    return vehicles.get(vehicleId);
  }

  function add(vehicle) {
    if (vehicles.has(vehicle.id)) {
      throw new DomainError("EXISTS");
    }
    if (vehicles.size >= 64) {
      throw new DomainError("CAPACITY");
    }
    vehicles.set(vehicle.id, vehicle);
    order.push(vehicle.id);
  }

  function remove(vehicleId) {
    if (!vehicles.has(vehicleId)) {
      return false;
    }
    vehicles.delete(vehicleId);
    const index = order.indexOf(vehicleId);
    if (index >= 0) {
      order.splice(index, 1);
    }
    return true;
  }

  function replace(vehicle) {
    vehicles.set(vehicle.id, vehicle);
  }

  function values() {
    return order.map((vehicleId) => vehicles.get(vehicleId));
  }

  function counter() {
    let serviceTotal = 0;
    let costTotal = 0;
    for (const vehicle of values()) {
      serviceTotal += vehicle.services;
      costTotal += vehicle.cost;
    }
    return { vehicles: count(), services: serviceTotal, cost: costTotal };
  }

  return { count, get, add, remove, replace, values, counter };
}

module.exports = { createRegistry };
