"use strict";

const { MAX_NODES } = require("./store");

function comparePaths(left, right) {
  const bound = Math.min(left.length, right.length);
  for (let index = 0; index < bound; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] < right[index] ? -1 : 1;
    }
  }
  if (left.length === right.length) {
    return 0;
  }
  return left.length < right.length ? -1 : 1;
}

function reverseReach(store, origin) {
  const visited = new Set([origin]);
  const queue = [origin];
  let head = 0;
  while (head < queue.length) {
    const current = queue[head];
    head += 1;
    for (const pred of store.incoming(current)) {
      if (!visited.has(pred)) {
        visited.add(pred);
        queue.push(pred);
      }
    }
  }
  const result = [];
  for (const nid of visited) {
    if (nid !== origin) {
      result.push(nid);
    }
  }
  result.sort((left, right) => left - right);
  return result;
}

function reaches(store, start, target) {
  const visited = new Set();
  const stack = [start];
  while (stack.length > 0) {
    const current = stack.pop();
    if (current === target) {
      return true;
    }
    if (visited.has(current)) {
      continue;
    }
    visited.add(current);
    for (const next of store.outgoing(current)) {
      if (!visited.has(next)) {
        stack.push(next);
      }
    }
  }
  return false;
}

function cycleThrough(store, start) {
  const visited = new Set([start]);
  let frontier = [[start, [start]]];
  let depth = 0;
  while (frontier.length > 0 && depth < MAX_NODES) {
    let returning = null;
    const next = new Map();
    for (const item of frontier) {
      const current = item[0];
      const path = item[1];
      for (const dst of store.outgoing(current)) {
        if (dst === start) {
          if (depth + 1 >= 2) {
            const candidate = path.concat([start]);
            if (returning === null || comparePaths(candidate, returning) < 0) {
              returning = candidate;
            }
          }
          continue;
        }
        if (dst <= start || visited.has(dst)) {
          continue;
        }
        const extended = path.concat([dst]);
        const known = next.get(dst);
        if (known === undefined || comparePaths(extended, known) < 0) {
          next.set(dst, extended);
        }
      }
    }
    if (returning !== null) {
      return returning.slice(0, returning.length - 1);
    }
    for (const dst of next.keys()) {
      visited.add(dst);
    }
    frontier = [];
    for (const entry of next) {
      frontier.push([entry[0], entry[1]]);
    }
    depth += 1;
  }
  return null;
}

function findCycle(store) {
  let best = null;
  for (const nid of store.allIds()) {
    const cycle = cycleThrough(store, nid);
    if (cycle === null) {
      continue;
    }
    if (best === null || cycle.length < best.length ||
        (cycle.length === best.length && comparePaths(cycle, best) < 0)) {
      best = cycle;
    }
  }
  return best;
}

function nodesOnCycle(store) {
  let count = 0;
  for (const nid of store.allIds()) {
    for (const succ of store.outgoing(nid)) {
      if (reaches(store, succ, nid)) {
        count += 1;
        break;
      }
    }
  }
  return count;
}

function idsOfKind(store, kind) {
  const result = [];
  for (const node of store.nodes) {
    if (node.kind === kind) {
      result.push(node.id);
    }
  }
  result.sort((left, right) => left - right);
  return result;
}

module.exports = {
  comparePaths,
  reverseReach,
  reaches,
  cycleThrough,
  findCycle,
  nodesOnCycle,
  idsOfKind,
};
