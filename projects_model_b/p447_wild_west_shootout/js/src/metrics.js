"use strict";

const { scoreOf } = require("./domain");
const { metricValue } = require("./search");

function mean(values) {
  let total = 0;
  for (const value of values) total += value;
  return values.length === 0 ? 0 : Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  const index = Math.max(0, Math.min(ordered.length - 1, rank - 1));
  return ordered[index];
}

function summarize(entities) {
  const scores = entities.map((entity) => scoreOf(entity));
  const hitPoints = entities.map((entity) => entity.hp);
  return {
    count: entities.length,
    up: entities.filter((entity) => entity.status === "up").length,
    meanHp: mean(hitPoints),
    medianScore: median(scores),
    p90Score: percentile(scores, 90),
  };
}

function renderCombatant(entity) {
  return `C ${entity.ident} name=${entity.name} role=${entity.role} `
    + `hp=${entity.hp} ammo=${entity.ammo} acc=${entity.acc} `
    + `bounty=${entity.bounty} kills=${entity.kills} `
    + `status=${entity.status} score=${scoreOf(entity)}`;
}

function renderFilter(entities) {
  const stats = summarize(entities);
  const lines = [
    `FILTER count=${stats.count} up=${stats.up} mean_hp=${stats.meanHp} `
    + `median_score=${stats.medianScore}`,
  ];
  for (const entity of entities) lines.push(renderCombatant(entity));
  return lines;
}

function renderLeaderboard(metric, entities) {
  const lines = [`LEADERBOARD metric=${metric} count=${entities.length}`];
  for (let index = 0; index < entities.length; index += 1) {
    const entity = entities[index];
    lines.push(`RANK ${index + 1} id=${entity.ident} `
      + `value=${metricValue(entity, metric)} score=${scoreOf(entity)}`);
  }
  return lines;
}

module.exports = {
  mean, median, percentile, summarize, renderCombatant, renderFilter,
  renderLeaderboard,
};
