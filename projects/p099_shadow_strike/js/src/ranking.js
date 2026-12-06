"use strict";

function priority(target) {
  return Math.floor((target.value * 1000) / (target.difficulty + 10));
}

function compareTargets(left, right) {
  const leftPriority = priority(left);
  const rightPriority = priority(right);
  if (leftPriority !== rightPriority) {
    return rightPriority - leftPriority;
  }
  if (left.value !== right.value) {
    return right.value - left.value;
  }
  if (left.tid < right.tid) {
    return -1;
  }
  if (left.tid > right.tid) {
    return 1;
  }
  return 0;
}

function rankedActive(state) {
  const active = [];
  for (const target of state.targets.values()) {
    if (target.status === 0) {
      active.push(target);
    }
  }
  active.sort(compareTargets);
  return active;
}

function runRank(state, limit) {
  const selected = rankedActive(state).slice(0, limit);
  if (selected.length === 0) {
    return "NONE";
  }
  const lines = [];
  for (let i = 0; i < selected.length; i += 1) {
    const target = selected[i];
    lines.push("R " + (i + 1) + " " + target.tid + " " + priority(target));
  }
  return lines.join("\n");
}

module.exports = { priority, compareTargets, rankedActive, runRank };
