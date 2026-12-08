"use strict";

const { CommandError } = require("./domain.js");

function createRegistry() {
  const rivals = Object.create(null);

  function add(rival) {
    if (Object.prototype.hasOwnProperty.call(rivals, rival.id)) {
      throw new CommandError("DUPLICATE");
    }
    rivals[rival.id] = rival;
  }

  function find(rivalId) {
    const rival = rivals[rivalId];
    if (rival === undefined) throw new CommandError("NOT_FOUND");
    return rival;
  }

  function remove(rivalId) {
    find(rivalId);
    delete rivals[rivalId];
  }

  function snapshot() {
    const copy = Object.create(null);
    for (const rivalId of Object.keys(rivals)) copy[rivalId] = { ...rivals[rivalId] };
    return copy;
  }

  function restore(image) {
    for (const rivalId of Object.keys(rivals)) delete rivals[rivalId];
    for (const rivalId of Object.keys(image)) rivals[rivalId] = { ...image[rivalId] };
  }

  function size() {
    return Object.keys(rivals).length;
  }

  function runTotal() {
    let total = 0;
    for (const rival of Object.values(rivals)) total += rival.runs;
    return total;
  }

  function scoreTotal() {
    let total = 0;
    for (const rival of Object.values(rivals)) total += rival.total;
    return total;
  }

  return { rivals, add, find, remove, snapshot, restore, size, runTotal, scoreTotal };
}

module.exports = { createRegistry };
