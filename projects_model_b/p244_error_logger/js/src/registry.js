"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  const projects = new Map();
  const order = [];
  let tick = 0;

  function has(errorId) {
    return items.has(errorId);
  }

  function add(record) {
    if (items.has(record.id)) return false;
    items.set(record.id, record);
    if (!projects.has(record.project)) projects.set(record.project, []);
    projects.get(record.project).push(record.id);
    order.push(record.id);
    return true;
  }

  function get(errorId) {
    return items.get(errorId);
  }

  function all() {
    return order.map((key) => items.get(key));
  }

  function count() {
    return order.length;
  }

  function projectCount(project) {
    const bucket = projects.get(project);
    return bucket ? bucket.length : 0;
  }

  function projectTotal() {
    return projects.size;
  }

  function bumpTick() {
    tick += 1;
    return tick;
  }

  function getTick() {
    return tick;
  }

  function snapshot() {
    return { tick, records: all().map(domain.recordToData) };
  }

  function restore(data) {
    items.clear();
    projects.clear();
    order.length = 0;
    tick = Number(data.tick);
    for (const row of data.records) {
      const record = domain.recordFromData(row);
      items.set(record.id, record);
      if (!projects.has(record.project)) projects.set(record.project, []);
      projects.get(record.project).push(record.id);
      order.push(record.id);
    }
  }

  return {
    has, add, get, all, count, projectCount, projectTotal,
    bumpTick, getTick, snapshot, restore,
  };
}

module.exports = { createRegistry };
