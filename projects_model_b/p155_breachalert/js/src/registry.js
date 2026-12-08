"use strict";
// Indexed finding repository with counter and snapshot support.

const domain = require("./domain");

function createRegistry() {
  const items = Object.create(null);
  let nextSeq = 1;
  let alertCount = 0;

  function get(ident) {
    return items[ident];
  }

  function add(finding) {
    if (items[finding.ident] !== undefined) return false;
    finding.seq = nextSeq;
    nextSeq += 1;
    items[finding.ident] = finding;
    if (finding.alert === 1) alertCount += 1;
    return true;
  }

  function replace(finding, oldAlert) {
    items[finding.ident] = finding;
    alertCount += finding.alert - (oldAlert ? 1 : 0);
    if (alertCount < 0) alertCount = 0;
  }

  function remove(ident) {
    const finding = items[ident];
    if (finding === undefined) return undefined;
    delete items[ident];
    if (finding.alert === 1) alertCount -= 1;
    return finding;
  }

  function sortedItems() {
    return Object.keys(items).sort().map(function resolve(ident) {
      return items[ident];
    });
  }

  function statusCounts() {
    const counts = {};
    domain.STATUSES.forEach(function init(status) { counts[status] = 0; });
    Object.keys(items).forEach(function count(ident) {
      const status = items[ident].status;
      counts[status] = (counts[status] || 0) + 1;
    });
    return counts;
  }

  function snapshot() {
    const saved = Object.create(null);
    Object.keys(items).forEach(function capture(ident) {
      saved[ident] = domain.copyFinding(items[ident]);
    });
    return { nextSeq, alertCount, items: saved };
  }

  function restore(state) {
    nextSeq = state.nextSeq;
    alertCount = state.alertCount;
    Object.keys(items).forEach(function drop(ident) { delete items[ident]; });
    Object.keys(state.items).forEach(function load(ident) {
      items[ident] = domain.copyFinding(state.items[ident]);
    });
  }

  function allScores() {
    return Object.keys(items).map(function score(ident) {
      return items[ident].score;
    });
  }

  return {
    get, add, replace, remove, sortedItems, statusCounts,
    snapshot, restore, allScores,
    size: function size() { return Object.keys(items).length; },
    getAlertCount: function getAlertCount() { return alertCount; },
  };
}

module.exports = { createRegistry };
