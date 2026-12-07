"use strict";

const { createMatch } = require("./domain");

function createRegistry() {
  const matches = new Map();
  let createdTotal = 0;
  let removedTotal = 0;

  function add(match) {
    if (matches.has(match.mid)) {
      return false;
    }
    matches.set(match.mid, match);
    createdTotal += 1;
    return true;
  }

  function get(mid) {
    return matches.get(mid);
  }

  function contains(mid) {
    return matches.has(mid);
  }

  function remove(mid) {
    if (!matches.has(mid)) {
      return false;
    }
    matches.delete(mid);
    removedTotal += 1;
    return true;
  }

  function size() {
    return matches.size;
  }

  function ordered() {
    return Array.from(matches.keys())
      .sort()
      .map((key) => matches.get(key));
  }

  function counterLine() {
    return `REGISTRY active=${matches.size} created=${createdTotal} removed=${removedTotal}`;
  }

  return { add, get, contains, remove, size, ordered, counterLine };
}

function buildMatch(validated) {
  return createMatch(
    validated.id, validated.home, validated.away,
    validated.venue, validated.weather, validated.seed,
  );
}

module.exports = { createRegistry, buildMatch };
