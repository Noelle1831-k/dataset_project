"use strict";

function findRoot(parent, node) {
  let root = node;
  while (parent.get(root) !== root) {
    root = parent.get(root);
  }
  let cur = node;
  while (parent.get(cur) !== root) {
    const next = parent.get(cur);
    parent.set(cur, root);
    cur = next;
  }
  return root;
}

function componentCount(store) {
  const parent = new Map();
  for (const pid of store.places.keys()) {
    parent.set(pid, pid);
  }
  for (const route of store.routes.values()) {
    if (!parent.has(route.src) || !parent.has(route.dst)) {
      continue;
    }
    const left = findRoot(parent, route.src);
    const right = findRoot(parent, route.dst);
    if (left === right) {
      continue;
    }
    if (left < right) {
      parent.set(right, left);
    } else {
      parent.set(left, right);
    }
  }
  let roots = 0;
  for (const pid of parent.keys()) {
    if (findRoot(parent, pid) === pid) {
      roots += 1;
    }
  }
  return roots;
}

function meanMinutes(store) {
  let total = 0;
  let count = 0;
  for (const route of store.routes.values()) {
    total += route.minutes;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function stats(store) {
  let line = "STATS places=" + String(store.placeCount());
  line += " routes=" + String(store.routeCount());
  line += " landmarks=" + String(store.landmarkCount());
  line += " contacts=" + String(store.contactCount());
  line += " components=" + String(componentCount(store));
  line += " avgmin=" + String(meanMinutes(store));
  return line;
}

module.exports = { findRoot, componentCount, meanMinutes, stats };
