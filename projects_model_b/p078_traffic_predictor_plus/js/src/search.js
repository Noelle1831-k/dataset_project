"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { ProtocolError } = lexer;

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function hasOwn(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function forecast(repository, pairs) {
  lexer.rejectExtra(pairs, ["id", "horizon"]);
  const sid = lexer.parseIdArg(pairs, "id");
  const horizon = lexer.parseIntArg(pairs, "horizon", 1, 24, false, 1);
  const segment = repository.get(sid);
  const volume = domain.demandVolume(segment, horizon);
  const score = domain.congestionBps(segment, horizon);
  const delay = domain.delaySec(segment, horizon);
  const pressure = Math.min(10000,
    Math.floor((volume * 10000) / segment.capacityVph));
  return ["PREDICT id=" + segment.sid + " horizon=" + horizon +
    " volume=" + volume + " base_sec=" + domain.baseTimeSec(segment) +
    " pressure_bps=" + pressure + " congestion_bps=" + score +
    " delay_sec=" + delay + " level=" + domain.levelName(score)];
}

function adjacency(repository) {
  const graph = Object.create(null);
  for (const segment of repository.values()) {
    if (segment.status === domain.STATUS_CLOSED) {
      continue;
    }
    if (!hasOwn(graph, segment.origin)) {
      graph[segment.origin] = [];
    }
    graph[segment.origin].push(segment);
  }
  for (const origin of Object.keys(graph)) {
    graph[origin].sort((left, right) =>
      compareText(left.dest, right.dest) || compareText(left.sid, right.sid));
  }
  return graph;
}

function pickNode(distances, hops, visited) {
  let best = null;
  for (const node of Object.keys(distances)) {
    if (visited.has(node)) {
      continue;
    }
    if (best === null || distances[node] < distances[best] ||
        (distances[node] === distances[best] && hops[node] < hops[best]) ||
        (distances[node] === distances[best] && hops[node] === hops[best] &&
         compareText(node, best) < 0)) {
      best = node;
    }
  }
  return best;
}

function route(repository, pairs) {
  lexer.rejectExtra(pairs, ["from", "to", "horizon"]);
  const origin = lexer.parseIdArg(pairs, "from");
  const dest = lexer.parseIdArg(pairs, "to");
  const horizon = lexer.parseIntArg(pairs, "horizon", 1, 24, false, 1);
  if (origin === dest) {
    return ["ROUTE from=" + origin + " to=" + dest +
      " segments=0 time_sec=0 distance_m=0 path=-"];
  }
  const graph = adjacency(repository);
  if (!hasOwn(graph, origin)) {
    throw new ProtocolError("NOT_FOUND");
  }
  const distances = Object.create(null);
  const hops = Object.create(null);
  const previous = Object.create(null);
  distances[origin] = 0;
  hops[origin] = 0;
  const visited = new Set();
  while (true) {
    const node = pickNode(distances, hops, visited);
    if (node === null || node === dest) {
      break;
    }
    visited.add(node);
    for (const edge of (graph[node] || [])) {
      const weight = domain.delaySec(edge, horizon);
      const candidate = distances[node] + weight;
      const candidateHops = hops[node] + 1;
      if (!hasOwn(distances, edge.dest) ||
          candidate < distances[edge.dest] ||
          (candidate === distances[edge.dest] && candidateHops < hops[edge.dest])) {
        distances[edge.dest] = candidate;
        hops[edge.dest] = candidateHops;
        previous[edge.dest] = { parent: node, edge };
      }
    }
  }
  if (!hasOwn(distances, dest)) {
    throw new ProtocolError("NOT_FOUND");
  }
  const path = [];
  let cursor = dest;
  while (cursor !== origin) {
    const step = previous[cursor];
    path.push(step.edge);
    cursor = step.parent;
  }
  path.reverse();
  let distance = 0;
  for (const edge of path) {
    distance += edge.lengthM;
  }
  const labels = path.map((edge) => edge.sid).join(">");
  return ["ROUTE from=" + origin + " to=" + dest + " segments=" + path.length +
    " time_sec=" + distances[dest] + " distance_m=" + distance +
    " path=" + labels];
}

function report(repository, pairs) {
  lexer.rejectExtra(pairs, ["status", "min_congestion", "sort", "limit"]);
  const wantedStatus = lexer.parseStatus(pairs, null);
  const threshold = lexer.parseIntArg(pairs, "min_congestion", 0, 10000, false, 0);
  const order = hasOwn(pairs, "sort") ? pairs.sort : "id";
  if (!["id", "congestion", "delay", "volume"].includes(order)) {
    throw new ProtocolError("BOUNDS");
  }
  const limit = lexer.parseIntArg(pairs, "limit", 1, 100, false, 10);
  const chosen = [];
  for (const segment of repository.values()) {
    if (wantedStatus !== null && segment.status !== wantedStatus) {
      continue;
    }
    if (domain.congestionBps(segment, 1) < threshold) {
      continue;
    }
    chosen.push(segment);
  }
  if (order === "id") {
    chosen.sort((left, right) => compareText(left.sid, right.sid));
  } else if (order === "volume") {
    chosen.sort((left, right) =>
      (right.volumeVph - left.volumeVph) || compareText(left.sid, right.sid));
  } else if (order === "delay") {
    chosen.sort((left, right) =>
      (domain.delaySec(right, 1) - domain.delaySec(left, 1)) ||
      compareText(left.sid, right.sid));
  } else {
    chosen.sort((left, right) =>
      (domain.congestionBps(right, 1) - domain.congestionBps(left, 1)) ||
      compareText(left.sid, right.sid));
  }
  const shown = chosen.slice(0, limit);
  return metrics.formatReport(repository.values(), chosen.length, shown);
}

module.exports = { forecast, route, report };
