"use strict";

const { isActive } = require("./mutations");

function byUid(left, right) {
  if (left.uid < right.uid) {
    return -1;
  }
  if (left.uid > right.uid) {
    return 1;
  }
  return 0;
}

function sortedUsers(store) {
  const view = store.users.slice();
  view.sort(byUid);
  return view;
}

function filterMin(store, skill, minimum) {
  const hits = [];
  for (const user of store.users) {
    if (user.scores[skill] >= minimum) {
      hits.push(user);
    }
  }
  hits.sort(byUid);
  return hits;
}

function countAtLeast(store, skill, minimum) {
  let total = 0;
  for (const user of store.users) {
    if (user.scores[skill] >= minimum) {
      total += 1;
    }
  }
  return total;
}

function activeCount(store, skill) {
  let total = 0;
  for (const user of store.users) {
    if (isActive(user, skill)) {
      total += 1;
    }
  }
  return total;
}

function lookupPrefix(store, prefix) {
  const hits = [];
  for (const user of sortedUsers(store)) {
    if (prefix.length <= user.uid.length && user.uid.slice(0, prefix.length) === prefix) {
      hits.push(user);
    }
  }
  return hits;
}

module.exports = { filterMin, countAtLeast, activeCount, sortedUsers, lookupPrefix };
