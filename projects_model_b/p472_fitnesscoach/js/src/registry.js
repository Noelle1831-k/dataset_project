"use strict";
const domain = require("./domain");

function createRegistry() {
  return { exercises: {}, clients: {} };
}

function cloneRegistry(registry) {
  const copy = createRegistry();
  for (const [id, exercise] of Object.entries(registry.exercises)) {
    copy.exercises[id] = { ...exercise };
  }
  for (const [id, client] of Object.entries(registry.clients)) {
    copy.clients[id] = domain.cloneClient(client);
  }
  return copy;
}

function usableExercises(registry, client) {
  return Object.values(registry.exercises).filter((exercise) => domain.compatible(client, exercise));
}

function exerciseCount(registry) {
  return Object.keys(registry.exercises).length;
}

function clientCount(registry) {
  return Object.keys(registry.clients).length;
}

function totalVolume(registry) {
  return Object.values(registry.clients).reduce((total, client) => total + client.total, 0);
}

function replaceState(registry, snapshot) {
  registry.exercises = snapshot.exercises;
  registry.clients = snapshot.clients;
}

module.exports = {
  createRegistry, cloneRegistry, usableExercises,
  exerciseCount, clientCount, totalVolume, replaceState,
};
