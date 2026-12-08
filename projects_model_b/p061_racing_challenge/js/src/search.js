"use strict";

const { STATUSES, TRACKS, VEHICLES, racerLine } = require("./domain");
const { parseChoice, parseIntBounded, rejectExtra } = require("./lexer");

function compareRanked(left, right) {
  // Finished racers always precede active racers.
  if (left.status !== right.status) {
    return left.status === "finished" ? -1 : 1;
  }
  if (left.status === "finished" && left.finishTick !== right.finishTick) {
    return left.finishTick - right.finishTick;
  }
  if (left.status === "active" && left.progress !== right.progress) {
    return right.progress - left.progress;
  }
  if (left.racerId < right.racerId) {
    return -1;
  }
  return left.racerId > right.racerId ? 1 : 0;
}

function leaderboard(registry, params) {
  rejectExtra(params, ["track", "vehicle", "status", "top"]);
  const track = params.track === undefined ? null : parseChoice(params.track, TRACKS);
  const vehicle = params.vehicle === undefined ? null : parseChoice(params.vehicle, VEHICLES);
  const status = params.status === undefined ? null : parseChoice(params.status, STATUSES);
  const top = parseIntBounded(params.top ?? "10", 1, 100);
  const selected = [];
  for (const racer of registry.values()) {
    if (track !== null && racer.track !== track) {
      continue;
    }
    if (vehicle !== null && racer.vehicle !== vehicle) {
      continue;
    }
    if (status !== null && racer.status !== status) {
      continue;
    }
    selected.push(racer);
  }
  selected.sort(compareRanked);
  const shown = selected.slice(0, top);
  const lines = [`LEADERBOARD count=${shown.length}`];
  for (let index = 0; index < shown.length; index += 1) {
    lines.push(`RANK=${index + 1} ${racerLine(shown[index])}`);
  }
  return lines;
}

module.exports = { leaderboard, compareRanked };
