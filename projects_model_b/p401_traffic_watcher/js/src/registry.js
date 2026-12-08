// Indexed repository and aggregate status counters.
const { protocolError } = require("./lexer");
const { STATUSES } = require("./domain");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = new Map();

  function add(segment) {
    if (items.has(segment.id)) {
      throw protocolError("DUP");
    }
    items.set(segment.id, segment);
  }

  function get(segmentId) {
    return items.get(segmentId);
  }

  function remove(segmentId) {
    if (!items.has(segmentId)) {
      throw protocolError("NOT_FOUND");
    }
    const segment = items.get(segmentId);
    items.delete(segmentId);
    return segment;
  }

  function restore(segment) {
    items.set(segment.id, segment);
  }

  function allSegments() {
    return Array.from(items.values()).sort((left, right) =>
      compareIds(left.id, right.id));
  }

  function count() {
    return items.size;
  }

  function statusCounts() {
    const counts = {};
    for (const status of STATUSES) {
      counts[status] = 0;
    }
    for (const segment of items.values()) {
      counts[segment.status] += 1;
    }
    return counts;
  }

  return {
    add,
    get,
    remove,
    restore,
    allSegments,
    count,
    statusCounts,
    isEmpty: () => items.size === 0,
  };
}

module.exports = { createRegistry, compareIds };
