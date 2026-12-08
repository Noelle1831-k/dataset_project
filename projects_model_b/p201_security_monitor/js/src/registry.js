"use strict";

const { cloneFlow } = require("./domain");

function createRegistry() {
  const index = {};
  const order = [];
  let bytesSeen = 0;

  function get(id) {
    return Object.prototype.hasOwnProperty.call(index, id) ? index[id] : null;
  }

  function add(flow) {
    index[flow.id] = flow;
    order.push(flow.id);
    bytesSeen += flow.bytes;
    return flow;
  }

  function replace(flow) {
    const previous = index[flow.id];
    bytesSeen += flow.bytes - previous.bytes;
    index[flow.id] = flow;
    return flow;
  }

  function remove(id) {
    const flow = get(id);
    if (flow === null) {
      return false;
    }
    delete index[id];
    order.splice(order.indexOf(id), 1);
    bytesSeen -= flow.bytes;
    return true;
  }

  function ids() {
    return order.slice();
  }

  function allFlows() {
    return order.map((id) => index[id]);
  }

  function count() {
    return order.length;
  }

  function alerts() {
    return allFlows().reduce((total, flow) => total + flow.alert, 0);
  }

  function snapshot() {
    return allFlows().map((flow) => ({ id: flow.id, flow: cloneFlow(flow) }));
  }

  function restore(frames) {
    for (const key of Object.keys(index)) {
      delete index[key];
    }
    order.length = 0;
    bytesSeen = 0;
    for (const frame of frames) {
      index[frame.id] = cloneFlow(frame.flow);
      order.push(frame.id);
      bytesSeen += frame.flow.bytes;
    }
  }

  return { get, add, replace, remove, ids, allFlows, count, alerts, snapshot, restore,
    bytesSeen: () => bytesSeen };
}

function protoCounts(flows) {
  const counts = { icmp: 0, tcp: 0, udp: 0 };
  for (const flow of flows) {
    counts[flow.proto] += 1;
  }
  return counts;
}

module.exports = { createRegistry, protoCounts };
