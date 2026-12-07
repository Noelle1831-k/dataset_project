"use strict";

const history = require("./history");
const store = require("./store");

function addNode(state, nodeId, name, cost, power, prereq) {
  if (store.findNode(state, nodeId) !== undefined) {
    return "DUP";
  }
  if (prereq !== 0 && store.findNode(state, prereq) === undefined) {
    return "PREREQ";
  }
  const node = {
    id: nodeId,
    name: name,
    cost: cost,
    power: power,
    prereq: prereq,
    learned: false,
    order: state.nextOrder,
  };
  state.nextOrder += 1;
  state.nodes.set(nodeId, node);
  history.push(state, { kind: "ADD", id: nodeId });
  return null;
}

function updateNode(state, nodeId, cost, power) {
  const node = store.findNode(state, nodeId);
  if (node === undefined) {
    return "ID";
  }
  if (node.learned) {
    return "STATE";
  }
  history.push(state, {
    kind: "UPDATE",
    id: nodeId,
    cost: node.cost,
    power: node.power,
  });
  node.cost = cost;
  node.power = power;
  return null;
}

function removeNode(state, nodeId) {
  const node = store.findNode(state, nodeId);
  if (node === undefined) {
    return "ID";
  }
  if (node.learned) {
    return "STATE";
  }
  for (const other of state.nodes.values()) {
    if (other.prereq === nodeId) {
      return "DEPEND";
    }
  }
  history.push(state, {
    kind: "REMOVE",
    id: nodeId,
    node: store.nodeRecord(node),
  });
  state.nodes.delete(nodeId);
  return null;
}

function learnNode(state, nodeId) {
  const node = store.findNode(state, nodeId);
  if (node === undefined) {
    return "ID";
  }
  if (node.learned) {
    return "STATE";
  }
  if (node.prereq !== 0) {
    const parent = store.findNode(state, node.prereq);
    if (parent === undefined || !parent.learned) {
      return "PREREQ";
    }
  }
  if (node.cost > store.remainingPoints(state)) {
    return "POINTS";
  }
  history.push(state, { kind: "LEARN", id: nodeId });
  node.learned = true;
  return null;
}

function readyNodes(state) {
  const result = [];
  for (const node of state.nodes.values()) {
    if (node.learned) {
      continue;
    }
    if (node.prereq === 0) {
      result.push(node);
      continue;
    }
    const parent = store.findNode(state, node.prereq);
    if (parent !== undefined && parent.learned) {
      result.push(node);
    }
  }
  return result;
}

module.exports = { addNode, updateNode, removeNode, learnNode, readyNodes };
