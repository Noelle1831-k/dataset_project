"use strict";

const store = require("./store");
const ranking = require("./ranking");

function medianDistance(targets) {
  if (targets.length === 0) {
    return 0;
  }
  const ordered = targets.map((target) => target.distance).sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function commandStats(args, state, snapshots) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const targets = state.targets;
  let sumPriority = 0;
  let sumDistance = 0;
  for (const target of targets) {
    sumPriority += target.priority;
    sumDistance += target.distance;
  }
  const total = targets.length;
  const priorityMean = total > 0 ? Math.floor(sumPriority / total) : 0;
  const distanceMean = total > 0 ? Math.floor(sumDistance / total) : 0;
  const best = ranking.bestActive(state);
  const bestId = best !== null ? best.id : "-";
  const summary = `STATS total=${total} active=${store.activeCount(state)} `;
  const summaryTail = `neutralized=${store.neutralizedCount(state)} shots=${state.shots} `;
  const summaryRest = `hits=${state.hits} ammo=${state.ammo} alert=${state.alert} `;
  const summaryEnd = `score=${state.score} failed=${state.failed}`;
  const aggregate = `AGG value_total=${store.valueTotal(state)} `;
  const aggregateTail = `active_value=${store.activeValue(state)} `;
  const aggregateRest = `priority_mean=${priorityMean} distance_mean=${distanceMean} `;
  const aggregateEnd = `median_distance=${medianDistance(targets)} top=${bestId}`;
  return [summary + summaryTail + summaryRest + summaryEnd,
    aggregate + aggregateTail + aggregateRest + aggregateEnd];
}

module.exports = { medianDistance, commandStats };
