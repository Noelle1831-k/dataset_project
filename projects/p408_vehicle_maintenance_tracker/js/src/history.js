"use strict";

const KIND_ADD = "ADD";
const KIND_SERVICE = "SERVICE";
const KIND_DRIVE = "DRIVE";

class Action {
  constructor(kind, vid) {
    this.kind = kind;
    this.vid = vid;
    this.odometer = 0;
    this.lastService = 0;
    this.nextDue = 0;
    this.totalCost = 0;
    this.eventCount = 0;
  }
}

function snapshot(kind, vehicle) {
  const action = new Action(kind, vehicle.vid);
  action.odometer = vehicle.odometer;
  action.lastService = vehicle.lastService;
  action.nextDue = vehicle.nextDue;
  action.totalCost = vehicle.totalCost;
  action.eventCount = vehicle.serviceCount;
  return action;
}

function recordAdd(store, vehicle) {
  store.actions.push(new Action(KIND_ADD, vehicle.vid));
}

function recordService(store, vehicle) {
  store.actions.push(snapshot(KIND_SERVICE, vehicle));
}

function recordDrive(store, vehicle) {
  store.actions.push(snapshot(KIND_DRIVE, vehicle));
}

function undo(store) {
  if (store.actions.length === 0) {
    return null;
  }
  const action = store.actions.pop();
  if (action.kind === KIND_ADD) {
    store.remove(action.vid);
    return action.kind;
  }
  const vehicle = store.find(action.vid);
  if (vehicle === undefined) {
    return null;
  }
  vehicle.odometer = action.odometer;
  vehicle.lastService = action.lastService;
  vehicle.nextDue = action.nextDue;
  vehicle.totalCost = action.totalCost;
  vehicle.serviceCount = action.eventCount;
  if (action.kind === KIND_SERVICE && vehicle.events.length > 0) {
    vehicle.events.pop();
  }
  return action.kind;
}

module.exports = { Action, snapshot, recordAdd, recordService, recordDrive,
  undo, KIND_ADD, KIND_SERVICE, KIND_DRIVE };
