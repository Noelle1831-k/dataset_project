"use strict";

const { TRACKS, VEHICLES } = require("./domain");
const { parseChoice, rejectExtra } = require("./lexer");

function median(values) {
  // The lower-middle sample is canonical for even counts.
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) {
    return 0;
  }
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function report(registry, params, tick) {
    rejectExtra(params, ["track", "vehicle"]);
    const track = params.track === undefined ? null : parseChoice(params.track, TRACKS);
    const vehicle = params.vehicle === undefined ? null : parseChoice(params.vehicle, VEHICLES);
    const scope = [];
    for (const racer of registry.values()) {
      if (track !== null && racer.track !== track) {
        continue;
      }
      if (vehicle !== null && racer.vehicle !== vehicle) {
        continue;
      }
      scope.push(racer);
    }
    let total = 0;
    let active = 0;
    let finished = 0;
    for (const racer of scope) {
      total += racer.progress;
      if (racer.status === "active") {
        active += 1;
      } else {
        finished += 1;
      }
    }
    const count = scope.length;
    const average = count === 0 ? 0 : Math.floor(total / count);
    let bestId = "-";
    let bestProgress = 0;
    for (const racer of scope) {
      if (
        racer.progress > bestProgress ||
        (racer.progress === bestProgress && (bestId === "-" || racer.racerId < bestId))
      ) {
        bestId = racer.racerId;
        bestProgress = racer.progress;
      }
    }
    const summary = [
      `REPORT racers=${count}`,
      `active=${active}`,
      `finished=${finished}`,
      `avg_progress=${average}`,
      `median_progress=${median(scope.map((racer) => racer.progress))}`,
      `best_id=${bestId}`,
      `best_progress=${bestProgress}`,
      `ticks=${tick}`,
    ].join(" ");
    return [summary];
}

module.exports = { median, report };
