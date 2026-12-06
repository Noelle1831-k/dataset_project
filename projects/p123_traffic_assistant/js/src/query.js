"use strict";

const { exactArgs, validId } = require("./parser");
const { incidentRoads, nodeExists, sortedRoads } = require("./store");

function edgeCost(road, mode) {
  const length = road.length;
  const flow = road.flow;
  const accident = road.accident;
  const missing = 10000 - road.quality;
  if (mode === "fast") {
    return length * 10 + Math.floor(flow / 50) + accident * 600 + Math.floor(missing / 10);
  }
  if (mode === "safe") {
    return length * 12 + Math.floor(flow / 100) + accident * 3000 + missing * 3;
  }
  return length * 8 + Math.floor(flow / 30) + accident * 1500 + missing * 2;
}

function routeCost(state, start, finish, mode) {
  const adjacency = new Map();
  for (const road of sortedRoads(state)) {
    const weight = edgeCost(road, mode);
    if (!adjacency.has(road.a)) {
      adjacency.set(road.a, []);
    }
    if (!adjacency.has(road.b)) {
      adjacency.set(road.b, []);
    }
    adjacency.get(road.a).push([road.b, weight]);
    adjacency.get(road.b).push([road.a, weight]);
  }
  const distances = new Map([[start, 0]]);
  const visited = new Set();
  while (true) {
    let bestNode = null;
    let bestCost = 0;
    for (const [node, cost] of distances) {
      if (visited.has(node)) {
        continue;
      }
      if (bestNode === null || cost < bestCost ||
          (cost === bestCost && node < bestNode)) {
        bestNode = node;
        bestCost = cost;
      }
    }
    if (bestNode === null) {
      break;
    }
    visited.add(bestNode);
    if (bestNode === finish) {
      return bestCost;
    }
    const edges = adjacency.get(bestNode) || [];
    for (const [neighbor, weight] of edges) {
      const candidate = bestCost + weight;
      const old = distances.get(neighbor);
      if (old === undefined || candidate < old) {
        distances.set(neighbor, candidate);
      }
    }
  }
  return null;
}

function commandRoute(state, args) {
  if (!exactArgs(args, 3)) {
    return ["ERR ARGS"];
  }
  const [start, finish, modeText] = args;
  if (!validId(start) || !validId(finish)) {
    return ["ERR ID"];
  }
  const mode = modeText.toLowerCase();
  if (mode !== "fast" && mode !== "safe" && mode !== "eco") {
    return ["ERR MODE"];
  }
  if (!nodeExists(state, start) || !nodeExists(state, finish)) {
    return ["ERR UNKNOWN_NODE"];
  }
  if (start === finish) {
    return ["ROUTE 0"];
  }
  const cost = routeCost(state, start, finish, mode);
  if (cost === null) {
    return ["ERR NO_ROUTE"];
  }
  return ["ROUTE " + String(cost)];
}

function formatRoad(road) {
  return "ROAD " + [
    road.id, road.a, road.b, String(road.length),
    String(road.quality), String(road.flow), String(road.accident),
  ].join(" ");
}

function commandList(state, args) {
  if (args.length > 1) {
    return ["ERR ARGS"];
  }
  let rows = null;
  if (args.length === 0) {
    rows = sortedRoads(state);
  } else {
    if (!validId(args[0])) {
      return ["ERR ID"];
    }
    rows = incidentRoads(state, args[0]);
  }
  const output = rows.map(formatRoad);
  output.push("END");
  return output;
}

module.exports = { edgeCost, routeCost, commandRoute, formatRoad, commandList };
