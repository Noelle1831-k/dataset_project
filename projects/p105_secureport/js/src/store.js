"use strict";

const parser = require("./parser");

function newPort(id, port, proto, action, score) {
  return {
    id: id,
    port: port,
    proto: proto,
    action: action,
    score: score,
    hits: 0,
    accepted: 0,
    denied: 0,
    bytes: 0,
  };
}

function newStore() {
  return { ports: [], capacity: parser.MAX_PORTS };
}

function findById(store, id) {
  for (let index = 0; index < store.ports.length; index += 1) {
    if (store.ports[index].id === id) {
      return store.ports[index];
    }
  }
  return null;
}

function findByBinding(store, port, proto) {
  for (let index = 0; index < store.ports.length; index += 1) {
    const item = store.ports[index];
    if (item.port === port && item.proto === proto) {
      return item;
    }
  }
  return null;
}

function indexOf(store, id) {
  for (let index = 0; index < store.ports.length; index += 1) {
    if (store.ports[index].id === id) {
      return index;
    }
  }
  return -1;
}

function countPorts(store) {
  return store.ports.length;
}

function isFull(store) {
  return store.ports.length >= store.capacity;
}

function insertPort(store, item) {
  store.ports.push(item);
  return item;
}

function removePort(store, id) {
  const index = indexOf(store, id);
  if (index < 0) {
    return null;
  }
  const removed = store.ports[index];
  store.ports.splice(index, 1);
  return removed;
}

function replacePort(store, id, snapshot) {
  const index = indexOf(store, id);
  if (index < 0) {
    return null;
  }
  const restored = Object.assign({}, snapshot);
  restored.id = id;
  store.ports[index] = restored;
  return restored;
}

function copyPort(item) {
  return Object.assign({}, item);
}

function allPorts(store) {
  return store.ports;
}

module.exports = {
  newPort, newStore, findById, findByBinding, indexOf, countPorts,
  isFull, insertPort, removePort, replacePort, copyPort, allPorts,
};
