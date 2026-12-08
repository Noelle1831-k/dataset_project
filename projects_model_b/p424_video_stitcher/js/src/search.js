"use strict";
const { only, bounded } = require("./lexer");
const metrics = require("./metrics");

function compareIds(a, b) {
  if (a < b) return -1;
  return a > b ? 1 : 0;
}

function query(registry, args) {
  if (args.mode === "filter") return filterClips(registry, args);
  if (args.mode === "rank") return rankProjects(registry, args);
  if (args.mode === "stats") return stats(registry, args);
  return "ERR ARG";
}

function filterClips(registry, args) {
  const allowed = ["mode", "min_duration", "max_duration", "fps", "min_quality",
    "max_quality", "sort", "order", "limit"];
  if (!only(args, allowed)) return "ERR SYNTAX";
  const low = args.min_duration !== undefined ? bounded(args.min_duration, 0, 600000) : 0;
  const high = args.max_duration !== undefined ? bounded(args.max_duration, 0, 600000) : 600000;
  const minq = args.min_quality !== undefined ? bounded(args.min_quality, 0, 1000) : 0;
  const maxq = args.max_quality !== undefined ? bounded(args.max_quality, 0, 1000) : 1000;
  const fps = args.fps !== undefined ? bounded(args.fps, 1, 240) : null;
  const limit = args.limit !== undefined ? bounded(args.limit, 1, 100) : 20;
  if ([low, high, minq, maxq, limit].some((value) => value === null)
      || low > high || minq > maxq) return "ERR ARG";
  const sort = args.sort === undefined ? "id" : args.sort;
  const order = args.order === undefined ? "asc" : args.order;
  if (!["id", "duration", "fps", "quality"].includes(sort)
      || !["asc", "desc"].includes(order)) return "ERR ARG";
  let clips = Object.values(registry.getClips()).filter((clip) =>
    low <= clip.duration && clip.duration <= high && minq <= clip.quality
    && clip.quality <= maxq && (fps === null || clip.fps === fps));
  clips.sort((a, b) => compareIds(a.id, b.id));
  if (sort !== "id") {
    clips.sort((a, b) => order === "desc" ? b[sort] - a[sort] : a[sort] - b[sort]);
  } else if (order === "desc") {
    clips.sort((a, b) => compareIds(b.id, a.id));
  }
  clips = clips.slice(0, limit);
  const lines = [`OK QUERY mode=filter count=${clips.length}`];
  for (const clip of clips) lines.push(metrics.renderClip(clip));
  return lines.join("\n");
}

function rankProjects(registry, args) {
  if (!only(args, ["mode", "metric", "limit"]) || args.metric === undefined) return "ERR SYNTAX";
  if (!["total", "smooth", "clips"].includes(args.metric)) return "ERR ARG";
  const limit = args.limit !== undefined ? bounded(args.limit, 1, 100) : 10;
  if (limit === null) return "ERR ARG";
  const scores = Object.values(registry.getProjects()).map((project) => {
    let value = project[args.metric];
    if (args.metric === "total") value = project.total;
    if (args.metric === "smooth") value = project.smooth;
    if (args.metric === "clips") value = project.clipIds.length;
    return [project.id, value];
  });
  scores.sort((a, b) => compareIds(a[0], b[0]));
  scores.sort((a, b) => b[1] - a[1]);
  const lines = [`OK QUERY mode=rank metric=${args.metric} count=${Math.min(limit, scores.length)}`];
  scores.slice(0, limit).forEach(([pid, value], index) => {
    lines.push(metrics.renderRank(index + 1, pid, value));
  });
  return lines.join("\n");
}

function stats(registry, args) {
  if (!only(args, ["mode", "scope", "metric"])) return "ERR SYNTAX";
  const scope = args.scope === undefined ? "clips" : args.scope;
  const metric = args.metric === undefined ? "duration" : args.metric;
  let values;
  if (scope === "clips" && ["duration", "quality"].includes(metric)) {
    values = Object.values(registry.getClips()).map((clip) => clip[metric]);
  } else if (scope === "projects" && ["total", "smooth"].includes(metric)) {
    values = Object.values(registry.getProjects()).map((project) => project[metric]);
  } else return "ERR ARG";
  return metrics.renderStats(scope, metric, metrics.summarize(values));
}

module.exports = { query };
