"use strict";

const { DomainError } = require("./domain");
const { cloneProvince } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(province) {
    if (items.has(province.pid)) {
      throw new DomainError("EXISTS");
    }
    items.set(province.pid, province);
  }

  function getOrFail(pid) {
    const province = items.get(pid);
    if (province === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return province;
  }

  function ordered() {
    return Array.from(items.values()).sort((a, b) => a.pid - b.pid);
  }

  function capture() {
    return ordered().map(cloneProvince);
  }

  function restore(snapshot) {
    items.clear();
    for (const province of snapshot) {
      items.set(province.pid, cloneProvince(province));
    }
  }

  function ownerRollup() {
    const rows = [[0, 0], [0, 0], [0, 0]];
    for (const province of ordered()) {
      rows[province.owner][0] += 1;
      rows[province.owner][1] += province.garrison;
    }
    return rows;
  }

  function totals() {
    let garrison = 0;
    let resource = 0;
    let tech = 0;
    for (const province of ordered()) {
      garrison += province.garrison;
      resource += province.resource;
      tech += province.tech;
    }
    return { garrison, resource, tech };
  }

  return { add, getOrFail, ordered, capture, restore,
    ownerRollup, totals, has: (pid) => items.has(pid),
    size: () => items.size };
}

module.exports = { createRegistry };
