"use strict";

const FLAG_INBOUND = 1;
const FLAG_AUTHFAIL = 2;
const FLAG_EXTERNAL = 4;
const FLAG_BULK = 8;

const BAND_LOW = "LOW";
const BAND_MEDIUM = "MEDIUM";
const BAND_HIGH = "HIGH";
const BAND_CRITICAL = "CRITICAL";

function makeFlow(flowId, src, dst, port, nbytes, flags) {
  return {
    id: flowId,
    src: src,
    dst: dst,
    port: port,
    bytes: nbytes,
    flags: flags,
  };
}

function volumeComponent(nbytes) {
  let volume = Math.floor(nbytes / 4096);
  if (volume > 40) {
    volume = 40;
  }
  return volume;
}

function riskScore(flow) {
  let score = volumeComponent(flow.bytes);
  const flags = flow.flags;
  if (flags & FLAG_AUTHFAIL) {
    score += 30;
  }
  if (flags & FLAG_EXTERNAL) {
    score += 20;
  }
  if (flags & FLAG_BULK) {
    score += 10;
  }
  if (flow.port <= 1023) {
    score += 10;
  }
  if (flags & FLAG_INBOUND) {
    score += 5;
  }
  if (score > 100) {
    score = 100;
  }
  return score;
}

function riskBand(score) {
  if (score >= 70) {
    return BAND_CRITICAL;
  }
  if (score >= 45) {
    return BAND_HIGH;
  }
  if (score >= 20) {
    return BAND_MEDIUM;
  }
  return BAND_LOW;
}

class Store {
  constructor() {
    this.flows = new Map();
    this.order = 0;
  }

  clear() {
    this.flows = new Map();
    this.order = 0;
  }

  count() {
    return this.flows.size;
  }

  has(flowId) {
    return this.flows.has(flowId);
  }

  get(flowId) {
    return this.flows.get(flowId);
  }

  insert(flow) {
    this.flows.set(flow.id, flow);
    this.order += 1;
    return flow;
  }

  remove(flowId) {
    const flow = this.flows.get(flowId);
    if (flow === undefined) {
      return null;
    }
    this.flows.delete(flowId);
    return flow;
  }

  allFlows() {
    return Array.from(this.flows.values());
  }

  idList() {
    const ids = Array.from(this.flows.keys());
    ids.sort((left, right) => left - right);
    return ids;
  }
}

module.exports = {
  FLAG_INBOUND,
  FLAG_AUTHFAIL,
  FLAG_EXTERNAL,
  FLAG_BULK,
  BAND_LOW,
  BAND_MEDIUM,
  BAND_HIGH,
  BAND_CRITICAL,
  makeFlow,
  volumeComponent,
  riskScore,
  riskBand,
  Store,
};
