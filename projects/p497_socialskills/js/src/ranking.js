"use strict";

function comesBefore(left, right, skill) {
  if (left.scores[skill] !== right.scores[skill]) {
    return left.scores[skill] > right.scores[skill];
  }
  if (left.xp !== right.xp) {
    return left.xp > right.xp;
  }
  return left.uid < right.uid;
}

function orderUsers(store, skill) {
  const ordered = store.users.slice();
  let pos = 1;
  while (pos < ordered.length) {
    const item = ordered[pos];
    let scan = pos - 1;
    while (scan >= 0 && comesBefore(item, ordered[scan], skill)) {
      ordered[scan + 1] = ordered[scan];
      scan -= 1;
    }
    ordered[scan + 1] = item;
    pos += 1;
  }
  return ordered;
}

function topUsers(store, skill, limit) {
  const ordered = orderUsers(store, skill);
  if (ordered.length <= limit) {
    return ordered;
  }
  const trimmed = [];
  let taken = 0;
  for (const user of ordered) {
    if (taken >= limit) {
      break;
    }
    trimmed.push(user);
    taken += 1;
  }
  return trimmed;
}

function formatRank(rank, user, skill) {
  const parts = ["RANK", String(rank), user.uid, user.name, String(user.scores[skill]), String(user.xp)];
  return parts.join(" ");
}

module.exports = { comesBefore, orderUsers, topUsers, formatRank };
