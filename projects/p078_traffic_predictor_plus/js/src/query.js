"use strict";

const MAX_SCORE = 20000;
const INCIDENT_WINDOW = 4;

function hourAverage(segment, hour) {
  const count = segment.obsCnt[hour];
  if (count <= 0) {
    return 0;
  }
  return Math.floor(segment.obsSum[hour] / count);
}

function incidentPenalty(segment, hour) {
  let penalty = 0;
  for (const entry of segment.incidents) {
    if (entry.hour > hour) {
      continue;
    }
    const distance = hour - entry.hour;
    if (distance > INCIDENT_WINDOW) {
      continue;
    }
    const value = entry.severity * 400 - distance * 80;
    if (value > 0) {
      penalty += value;
    }
  }
  return penalty;
}

function predictScore(segment, hour) {
  const average = hourAverage(segment, hour);
  let base = Math.floor((average * 10000) / segment.capacity);
  if (base > 15000) {
    base = 15000;
  }
  let trend = 0;
  if (hour > 0 && segment.obsCnt[hour - 1] > 0) {
    const previous = hourAverage(segment, hour - 1);
    const delta = average - previous;
    if (delta >= 0) {
      trend = Math.floor((delta * 3000) / segment.capacity);
    } else {
      const magnitude = Math.floor(((-delta) * 3000) / segment.capacity);
      trend = -magnitude;
    }
  }
  let score = base + trend + incidentPenalty(segment, hour);
  if (score < 0) {
    score = 0;
  }
  if (score > MAX_SCORE) {
    score = MAX_SCORE;
  }
  return score;
}

function travelCost(segment, hour) {
  const cost = Math.floor((segment.length * (1000 + predictScore(segment, hour))) / 1000);
  if (cost < 1) {
    return 1;
  }
  return cost;
}

function betterLabel(a, b) {
  if (a.cost !== b.cost) {
    return a.cost < b.cost;
  }
  if (a.hops !== b.hops) {
    return a.hops < b.hops;
  }
  return a.node < b.node;
}

function shortestPath(s, source, target, hour) {
  if (source === target) {
    return { cost: 0, hops: 0, path: [source] };
  }
  const labels = new Map();
  labels.set(source, { cost: 0, hops: 0 });
  const parent = new Map();
  parent.set(source, null);
  const pending = [{ cost: 0, hops: 0, node: source }];
  while (pending.length > 0) {
    let bestIndex = 0;
    for (let i = 1; i < pending.length; i += 1) {
      if (betterLabel(pending[i], pending[bestIndex])) {
        bestIndex = i;
      }
    }
    const current = pending[bestIndex];
    pending.splice(bestIndex, 1);
    if (current.node === target) {
      break;
    }
    const stored = labels.get(current.node);
    if (stored === undefined || stored.cost !== current.cost || stored.hops !== current.hops) {
      continue;
    }
    for (const segment of s.outgoing(current.node)) {
      const ncost = current.cost + travelCost(segment, hour);
      const nhops = current.hops + 1;
      const old = labels.get(segment.to);
      if (old === undefined || ncost < old.cost || (ncost === old.cost && nhops < old.hops)) {
        labels.set(segment.to, { cost: ncost, hops: nhops });
        parent.set(segment.to, current.node);
        pending.push({ cost: ncost, hops: nhops, node: segment.to });
      }
    }
  }
  if (!labels.has(target)) {
    return null;
  }
  const label = labels.get(target);
  const path = [];
  let cursor = target;
  while (cursor !== null && cursor !== undefined) {
    path.push(cursor);
    cursor = parent.get(cursor);
  }
  path.reverse();
  return { cost: label.cost, hops: label.hops, path };
}

module.exports = {
  hourAverage,
  incidentPenalty,
  predictScore,
  travelCost,
  shortestPath,
  MAX_SCORE,
  INCIDENT_WINDOW,
};
