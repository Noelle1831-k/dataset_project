"use strict";

const domain = require("./domain");

function createRegistry() {
  const vendors = Object.create(null);
  const state = {
    seq: 0,
    totalSpend: 0,
    statusCounts: { ACTIVE: 0, PROBATION: 0, SUSPENDED: 0 },
    added: 0,
    removed: 0,
  };

  function nextSeq() {
    state.seq += 1;
    return state.seq;
  }

  function has(vid) {
    return Object.prototype.hasOwnProperty.call(vendors, vid);
  }

  function get(vid) {
    if (!has(vid)) return undefined;
    return vendors[vid];
  }

  function insert(vendor) {
    vendors[vendor.vid] = vendor;
    state.totalSpend += vendor.spend;
    state.statusCounts[vendor.status] += 1;
    state.added += 1;
  }

  function drop(vid) {
    const vendor = get(vid);
    if (vendor === undefined) return undefined;
    delete vendors[vid];
    state.totalSpend -= vendor.spend;
    state.statusCounts[vendor.status] -= 1;
    state.removed += 1;
    return vendor;
  }

  function restatus(vendor, newStatus) {
    if (vendor.status === newStatus) return;
    state.statusCounts[vendor.status] -= 1;
    state.statusCounts[newStatus] += 1;
    vendor.status = newStatus;
  }

  function respend(vendor, newSpend) {
    state.totalSpend += newSpend - vendor.spend;
    vendor.spend = newSpend;
  }

  function count() {
    return Object.keys(vendors).length;
  }

  function ordered() {
    const rows = [];
    const keys = Object.keys(vendors);
    for (let index = 0; index < keys.length; index += 1) rows.push(vendors[keys[index]]);
    rows.sort(function (left, right) {
      if (left.vid < right.vid) return -1;
      if (left.vid > right.vid) return 1;
      return 0;
    });
    return rows;
  }

  function snapshot() {
    const rows = ordered();
    const out = [];
    for (let index = 0; index < rows.length; index += 1) out.push(rows[index].copy());
    return out;
  }

  function restore(snapshotRows) {
    const keys = Object.keys(vendors);
    for (let index = 0; index < keys.length; index += 1) delete vendors[keys[index]];
    state.totalSpend = 0;
    state.statusCounts = { ACTIVE: 0, PROBATION: 0, SUSPENDED: 0 };
    for (let index = 0; index < snapshotRows.length; index += 1) {
      const clone = snapshotRows[index].copy();
      vendors[clone.vid] = clone;
      state.totalSpend += clone.spend;
      state.statusCounts[clone.status] += 1;
    }
  }

  function spendTotal() {
    return state.totalSpend;
  }

  function statusCount(status) {
    return state.statusCounts[status];
  }

  function statusSummary() {
    const keys = Object.keys(state.statusCounts);
    keys.sort(function (left, right) {
      return domain.statusRank(left) - domain.statusRank(right);
    });
    const out = [];
    for (let index = 0; index < keys.length; index += 1) {
      out.push([keys[index], state.statusCounts[keys[index]]]);
    }
    return out;
  }

  return {
    state, has, get, insert, drop, restatus, respend, count, ordered,
    snapshot, restore, spendTotal, statusCount, statusSummary, nextSeq,
  };
}

module.exports = { createRegistry };
