"use strict";
const lex = require("./lexer");
const domain = require("./domain");
const REGISTER_KEYS = ["id", "from", "to", "distance", "base", "lanes"];
const UPDATE_KEYS = ["id", "flow", "accidents", "closed"];

function applyRegister(registry, args) {
  const kv = lex.parseKv(args, REGISTER_KEYS);
  const road = domain.buildRoad({
    roadId: lex.decodeId(kv.id), source: lex.decodeId(kv.from), target: lex.decodeId(kv.to),
    distance: lex.decodeInt(kv.distance, 1, 1e9), base: lex.decodeInt(kv.base, 1, 1e6),
    lanes: lex.decodeInt(kv.lanes, 1, 20),
  });
  registry.add(road);
  return [`OK REGISTER id=${road.roadId}`];
}

function applyUpdate(registry, args) {
  const kv = lex.parseKv(args, UPDATE_KEYS);
  const road = registry.get(lex.decodeId(kv.id));
  road.flow = lex.decodeInt(kv.flow, 0, 1e9);
  road.accidents = lex.decodeInt(kv.accidents, 0, 100);
  road.closed = Boolean(lex.decodeInt(kv.closed, 0, 1));
  return [`OK UPDATE id=${road.roadId} congestion_bps=${domain.congestionBps(road)} ` +
    `minutes=${domain.travelMinutes(road)} alert=${domain.alertLevel(road)}`];
}

function applyRemove(registry, args) {
  if (args.length !== 1) throw new Error("SYNTAX");
  const id = lex.decodeId(args[0]);
  registry.remove(id);
  return [`OK REMOVE id=${id}`];
}

function edgeCost(road, mode) {
  if (mode === "shortest") return road.distance;
  if (mode === "balanced") return Math.floor(road.distance / 10) + domain.travelMinutes(road) * 3;
  return domain.travelMinutes(road);
}

function compareTuple(a, b) {
  for (let index = 0; index < 4; index += 1) {
    if (a[index] !== b[index]) return a[index] < b[index] ? -1 : 1;
    if (typeof a[index] === "string" && a[index] !== b[index]) {
      return a[index] < b[index] ? -1 : 1;
    }
  }
  return 0;
}

function applyRoute(registry, args) {
  const kv = lex.parseKv(args, ["from", "to", "mode"]);
  const start = lex.decodeId(kv.from), goal = lex.decodeId(kv.to);
  const mode = lex.decodeMode(kv.mode);
  if (start === goal) return [`OK ROUTE mode=${mode} cost=0 distance=0 minutes=0 roads=-`];
  const outgoing = new Map();
  for (const road of registry.ordered()) {
    if (road.closed) continue;
    if (!outgoing.has(road.source)) outgoing.set(road.source, []);
    outgoing.get(road.source).push(road);
  }
  const initial = [0, 0, 0, "", start];
  const frontier = [initial], settled = new Set(), best = new Map([[start, initial]]);
  while (frontier.length) {
    frontier.sort(compareTuple);
    const current = frontier.shift();
    const node = current[4];
    if (settled.has(node)) continue;
    settled.add(node);
    if (node === goal) {
      return [`OK ROUTE mode=${mode} cost=${current[0]} distance=${current[1]} ` +
        `minutes=${current[2]} roads=${current[3] || "-"}`];
    }
    for (const road of outgoing.get(node) || []) {
      const path = current[3] ? `${current[3]}|${road.roadId}` : road.roadId;
      const candidate = [current[0] + edgeCost(road, mode), current[1] + road.distance,
        current[2] + domain.travelMinutes(road), path, road.target];
      if (!settled.has(road.target) && (!best.has(road.target) ||
          compareTuple(candidate, best.get(road.target)) < 0)) {
        best.set(road.target, candidate);
        frontier.push(candidate);
      }
    }
  }
  throw new Error("NO_ROUTE");
}

module.exports = { applyRegister, applyUpdate, applyRemove, applyRoute, edgeCost, compareTuple };
