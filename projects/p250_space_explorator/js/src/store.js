"use strict";

const MAX_BODIES = 256;
const MAX_HISTORY = 2048;

function createStore() {
  return { bodies: new Map(), history: [] };
}

function find(state, bodyId) {
  return state.bodies.get(bodyId);
}

function insert(state, body) {
  if (state.bodies.has(body.id)) {
    return false;
  }
  state.bodies.set(body.id, body);
  return true;
}

function remove(state, bodyId) {
  const body = state.bodies.get(bodyId);
  if (body === undefined) {
    return null;
  }
  state.bodies.delete(bodyId);
  return body;
}

function count(state) {
  return state.bodies.size;
}

function sortedIds(state) {
  return Array.from(state.bodies.keys()).sort();
}

function buildBody(bodyId, name, bodyType, dist, radius, moons) {
  return {
    id: bodyId,
    name: name,
    type: bodyType,
    dist: dist,
    radius: radius,
    moons: moons,
  };
}

function snapshot(body) {
  return {
    id: body.id,
    name: body.name,
    type: body.type,
    dist: body.dist,
    radius: body.radius,
    moons: body.moons,
  };
}

module.exports = {
  MAX_BODIES,
  MAX_HISTORY,
  createStore,
  find,
  insert,
  remove,
  count,
  sortedIds,
  buildBody,
  snapshot,
};
