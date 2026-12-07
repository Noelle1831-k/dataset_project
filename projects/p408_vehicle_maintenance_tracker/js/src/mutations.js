"use strict";

const { Event, MILE_CAP } = require("./store");
const { recordAdd, recordService, recordDrive } = require("./history");

const COST_CAP = 1000000000000;

function dueStatus(vehicle) {
  const remaining = vehicle.nextDue - vehicle.odometer;
  if (remaining <= 0) {
    return "DUE";
  }
  if (remaining <= 500) {
    return "SOON";
  }
  return "OK";
}

function addVehicle(store, vid, interval, odometer) {
  if (store.find(vid) !== undefined) {
    return { err: "DUP" };
  }
  const vehicle = store.nextVehicle(vid, interval, odometer);
  store.insert(vehicle);
  recordAdd(store, vehicle);
  return { vehicle: vehicle };
}

function serviceVehicle(store, vid, mileage, cost, stype) {
  const vehicle = store.find(vid);
  if (vehicle === undefined) {
    return { err: "NOENT" };
  }
  if (mileage < vehicle.odometer) {
    return { err: "RANGE" };
  }
  if (vehicle.totalCost + cost > COST_CAP) {
    return { err: "RANGE" };
  }
  recordService(store, vehicle);
  const event = new Event(store.nextEventSeq(), mileage, cost, stype);
  vehicle.events.push(event);
  vehicle.odometer = mileage;
  vehicle.lastService = mileage;
  vehicle.nextDue = mileage + vehicle.interval;
  vehicle.totalCost += cost;
  vehicle.serviceCount += 1;
  return { vehicle: vehicle };
}

function driveVehicle(store, vid, miles) {
  const vehicle = store.find(vid);
  if (vehicle === undefined) {
    return { err: "NOENT" };
  }
  if (vehicle.odometer + miles > MILE_CAP) {
    return { err: "RANGE" };
  }
  recordDrive(store, vehicle);
  vehicle.odometer += miles;
  return { vehicle: vehicle };
}

module.exports = { dueStatus, addVehicle, serviceVehicle, driveVehicle };
