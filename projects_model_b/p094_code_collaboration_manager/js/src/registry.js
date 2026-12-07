"use strict";

const { STATUS_OPEN, STATUS_REVIEW, STATUS_MERGED } = require("./domain");

function byIdentifier(left, right) {
  if (left.eid < right.eid) {
    return -1;
  }
  if (left.eid > right.eid) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = new Map();

  function add(workspace) {
    if (items.has(workspace.eid)) {
      throw new Error("duplicate:" + workspace.eid);
    }
    items.set(workspace.eid, workspace);
    return workspace;
  }

  function has(eid) {
    return items.has(eid);
  }

  function get(eid) {
    if (!items.has(eid)) {
      throw new Error("missing:" + eid);
    }
    return items.get(eid);
  }

  function put(workspace) {
    items.set(workspace.eid, workspace);
    return workspace;
  }

  function remove(eid) {
    items.delete(eid);
  }

  function allSorted() {
    return Array.from(items.values()).sort(byIdentifier);
  }

  function count() {
    return items.size;
  }

  function totalLines() {
    let total = 0;
    for (const workspace of items.values()) {
      total += workspace.lines;
    }
    return total;
  }

  function statusCounts() {
    const buckets = { [STATUS_OPEN]: 0, [STATUS_REVIEW]: 0, [STATUS_MERGED]: 0 };
    for (const workspace of items.values()) {
      if (workspace.status in buckets) {
        buckets[workspace.status] += 1;
      }
    }
    return buckets;
  }

  return { add, has, get, put, remove, allSorted, count, totalLines, statusCounts };
}

module.exports = { createRegistry };
