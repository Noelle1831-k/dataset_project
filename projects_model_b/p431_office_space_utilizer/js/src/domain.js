"use strict";

const MIN_SEATS = 1;
const MAX_SEATS = 1000;
const MAX_OCCUPIED = 1000;
const BASIS_POINTS = 10000;
const OVER_UTIL = 9000;
const UNDER_UTIL = 4000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createWorkspace(wid, zone, seats, occupied) {
  if (!Number.isInteger(seats) || seats < MIN_SEATS || seats > MAX_SEATS) {
    throw new DomainError("BAD_INT");
  }
  if (!Number.isInteger(occupied) || occupied < 0 || occupied > seats || occupied > MAX_OCCUPIED) {
    throw new DomainError("BAD_INT");
  }
  return Object.freeze({ wid, zone, seats, occupied });
}

function checkedSeats(value) {
  if (!Number.isInteger(value) || value < MIN_SEATS || value > MAX_SEATS) {
    throw new DomainError("BAD_INT");
  }
  return value;
}

function checkedOccupied(value, seats) {
  if (!Number.isInteger(value) || value < 0 || value > seats || value > MAX_OCCUPIED) {
    throw new DomainError("BAD_INT");
  }
  return value;
}

function utilizationBps(workspace) {
  return Math.floor((workspace.occupied * BASIS_POINTS) / workspace.seats);
}

function renderWorkspace(workspace) {
  return `WS id=${workspace.wid} zone=${workspace.zone} seats=${workspace.seats} ` +
    `occupied=${workspace.occupied} utilization_bps=${utilizationBps(workspace)}`;
}

module.exports = {
  MIN_SEATS, MAX_SEATS, MAX_OCCUPIED, BASIS_POINTS, OVER_UTIL, UNDER_UTIL,
  DomainError, createWorkspace, checkedSeats, checkedOccupied, utilizationBps, renderWorkspace
};
