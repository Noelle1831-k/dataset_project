"use strict";

const { entityNotes, entityScore, entitySpan, rootName } = require("./domain");

function summarize(entities) {
  const spans = entities.map(entitySpan).sort((left, right) => left - right);
  const count = spans.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0 };
  }
  let total = 0;
  for (const value of spans) {
    total += value;
  }
  const mean = Math.floor(total / count);
  const median = spans[Math.floor((count - 1) / 2)];
  let percentileIndex = Math.floor((90 * count + 99) / 100) - 1;
  percentileIndex = Math.max(0, Math.min(count - 1, percentileIndex));
  const p90 = spans[percentileIndex];
  let outliers = 0;
  for (const value of spans) {
    if (Math.abs(value - mean) > 3) {
      outliers += 1;
    }
  }
  return { count, mean, median, p90, outliers };
}

function scaleRow(entity) {
  return `SCALE id=${entity.id} root=${rootName(entity.root)} scale=${entity.scale} ` +
    `notes=${entityNotes(entity).length} span=${entitySpan(entity)} tempo=${entity.tempo} shift=${entity.shift}`;
}

function renderCreated(report) {
  const entity = report.entity;
  return [`OK CREATED id=${entity.id} root=${rootName(entity.root)} scale=${entity.scale} ` +
    `notes=${entityNotes(entity).length} span=${entitySpan(entity)} tempo=${entity.tempo}`];
}

function renderTransposed(report) {
  const entity = report.entity;
  return [`OK TRANSPOSED id=${entity.id} root=${rootName(entity.root)} ` +
    `by=${report.by} shift=${entity.shift} span=${entitySpan(entity)}`];
}

function renderRemoved(report) {
  return [`OK REMOVED id=${report.entity.id} remaining=${report.remaining}`];
}

function renderRollback(report) {
  return [`OK ROLLBACK steps=${report.steps} entities=${report.entityCount}`];
}

function renderFilter(entities) {
  const lines = [`OK FILTER count=${entities.length}`];
  for (const entity of entities) {
    lines.push(scaleRow(entity));
  }
  return lines;
}

function renderLeaderboard(matches, top, limit) {
  const stats = summarize(matches);
  const lines = [`OK LEADERBOARD count=${stats.count} limit=${limit}`];
  for (let index = 0; index < top.length; index += 1) {
    const entity = top[index];
    lines.push(`RANK position=${index + 1} id=${entity.id} score=${entityScore(entity)} ` +
      `span=${entitySpan(entity)} notes=${entityNotes(entity).length} tempo=${entity.tempo}`);
  }
  lines.push(`SUMMARY count=${stats.count} mean_span=${stats.mean} median_span=${stats.median} ` +
    `p90_span=${stats.p90} outliers=${stats.outliers}`);
  return lines;
}

function renderInspect(entity) {
  const notes = entityNotes(entity);
  const stats = summarize([entity]);
  return [
    `OK INSPECT id=${entity.id}`,
    `ROOT note=${rootName(entity.root)} pitch=${entity.root} scale=${entity.scale} tempo=${entity.tempo}`,
    `NOTES count=${notes.length} span=${entitySpan(entity)} values=${notes.join(",")}`,
    `PROFILE shift=${entity.shift} score=${entityScore(entity)}`,
    `STATS mean=${stats.mean} median=${stats.median} p90=${stats.p90} outliers=${stats.outliers}`
  ];
}

module.exports = {
  summarize,
  renderCreated,
  renderTransposed,
  renderRemoved,
  renderRollback,
  renderFilter,
  renderLeaderboard,
  renderInspect
};
