"use strict";

const { buildRoll } = require("./domain");

function createRegistry() {
  const rolls = new Map();
  const order = [];
  let nextId = 1;

  function insert(values) {
    const record = buildRoll(nextId, values);
    rolls.set(record.id, record);
    order.push(record.id);
    nextId += 1;
    return record;
  }

  function get(id) {
    return rolls.get(id);
  }

  function remove(id) {
    if (!rolls.has(id)) {
      return undefined;
    }
    const record = rolls.get(id);
    rolls.delete(id);
    const index = order.indexOf(id);
    if (index >= 0) {
      order.splice(index, 1);
    }
    return record;
  }

  function size() {
    return order.length;
  }

  function last() {
    if (order.length === 0) {
      return undefined;
    }
    return rolls.get(order[order.length - 1]);
  }

  function allRolls() {
    return order.map((id) => rolls.get(id));
  }

  function sums() {
    return order.map((id) => rolls.get(id).sum);
  }

  function totals() {
    let count = 0;
    let scoreTotal = 0;
    for (const id of order) {
      count += 1;
      scoreTotal += rolls.get(id).score;
    }
    return { count, scoreTotal };
  }

  return { insert, get, remove, size, last, allRolls, sums, totals };
}

module.exports = { createRegistry };
