"use strict";

const { ProtocolError } = require("./lexer");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const segments = {};
  let nextSeq = 0;

  function allocateSeq() {
    const value = nextSeq;
    nextSeq += 1;
    return value;
  }

  function add(segment) {
    if (Object.prototype.hasOwnProperty.call(segments, segment.sid)) {
      throw new ProtocolError("DUPLICATE");
    }
    segments[segment.sid] = segment;
  }

  function get(sid) {
    if (!Object.prototype.hasOwnProperty.call(segments, sid)) {
      throw new ProtocolError("NOT_FOUND");
    }
    return segments[sid];
  }

  function drop(sid) {
    if (!Object.prototype.hasOwnProperty.call(segments, sid)) {
      throw new ProtocolError("NOT_FOUND");
    }
    delete segments[sid];
  }

  function restore(segment) {
    segments[segment.sid] = segment;
  }

  function values() {
    return Object.keys(segments).sort(compareText).map((key) => segments[key]);
  }

  function count() {
    return Object.keys(segments).length;
  }

  function totalVolume() {
    let total = 0;
    for (const segment of values()) {
      total += segment.volumeVph;
    }
    return total;
  }

  function totalCapacity() {
    let total = 0;
    for (const segment of values()) {
      total += segment.capacityVph;
    }
    return total;
  }

  function openCount() {
    let total = 0;
    for (const segment of values()) {
      if (segment.status === 0) {
        total += 1;
      }
    }
    return total;
  }

  return {
    segments, allocateSeq, add, get, drop, restore, values,
    count, totalVolume, totalCapacity, openCount,
  };
}

module.exports = { createRegistry, compareText };
