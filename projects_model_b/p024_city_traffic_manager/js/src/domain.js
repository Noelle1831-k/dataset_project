"use strict";

const KINDS = ["road", "signal", "transit"];
const ZONES = ["north", "south", "east", "west"];
const LEVELS = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];
const MODES = ["balanced", "priority"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isMember(value, choices) {
  return choices.includes(value);
}

function congestionLevel(util) {
  if (util <= 6000) return "LOW";
  if (util <= 8500) return "MEDIUM";
  if (util <= 10000) return "HIGH";
  return "CRITICAL";
}

function utilization(asset) {
  return Math.floor((asset.flow * 10000) / asset.capacity);
}

function alertCutoff(mode) {
  return mode === "balanced" ? 8500 : 7000;
}

function buildAsset(ident, kind, zone, flow, capacity) {
  if (!isMember(kind, KINDS) || !isMember(zone, ZONES)) throw new DomainError("ARG");
  if (flow < 0 || flow > 1000000 || capacity < 1 || capacity > 1000000) {
    throw new DomainError("ARG");
  }
  return { ident, kind, zone, flow, capacity };
}

function reviseAsset(asset, flow, capacity, zone) {
  if (flow !== undefined && (flow < 0 || flow > 1000000)) throw new DomainError("ARG");
  if (capacity !== undefined && (capacity < 1 || capacity > 1000000)) {
    throw new DomainError("ARG");
  }
  if (zone !== undefined && !isMember(zone, ZONES)) throw new DomainError("ARG");
  if (flow !== undefined) asset.flow = flow;
  if (capacity !== undefined) asset.capacity = capacity;
  if (zone !== undefined) asset.zone = zone;
  return asset;
}

function cloneAsset(asset) {
  return { ...asset };
}

module.exports = {
  KINDS, ZONES, LEVELS, MODES, DomainError, isMember, congestionLevel,
  utilization, alertCutoff, buildAsset, reviseAsset, cloneAsset,
};
