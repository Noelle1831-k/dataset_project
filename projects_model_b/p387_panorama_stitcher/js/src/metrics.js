"use strict";

const { floorDiv } = require("./domain");
const { validTag } = require("./lexer");
const search = require("./search");

function meanInt(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return floorDiv(total, values.length);
}

function medianInt(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return ordered[middle];
  return floorDiv(ordered[middle - 1] + ordered[middle], 2);
}

function frameStats(frames) {
  if (frames.length === 0) return { min: 0, max: 0, mean: 0, median: 0, tint: 0, overlap: 0 };
  const exposures = frames.map((frame) => frame.exposure);
  let min = exposures[0];
  let max = exposures[0];
  for (const value of exposures) {
    if (value < min) min = value;
    if (value > max) max = value;
  }
  let tintTotal = 0;
  let minOverlap = frames[0].overlap;
  for (const frame of frames) {
    tintTotal += frame.tint;
    if (frame.overlap < minOverlap) minOverlap = frame.overlap;
  }
  return {
    min,
    max,
    mean: meanInt(exposures),
    median: medianInt(exposures),
    tint: floorDiv(tintTotal, frames.length),
    overlap: minOverlap,
  };
}

function reportFrames(registry) {
  const stats = frameStats(registry.framesList());
  const line = `OK REPORT scope=frames count=${registry.frameCount()} min_exposure=${stats.min} ` +
    `max_exposure=${stats.max} mean_exposure=${stats.mean} median_exposure=${stats.median} ` +
    `mean_tint=${stats.tint} min_overlap=${stats.overlap}`;
  return { err: null, lines: [line] };
}

function reportProjects(registry) {
  const projects = registry.projectsList();
  let totalPixels = 0;
  let totalQuality = 0;
  for (const project of projects) {
    totalPixels += project.pixels;
    totalQuality += project.quality;
  }
  const count = projects.length;
  const best = search.bestProject(projects);
  const bestPid = best === undefined ? "-" : best.pid;
  const bestQuality = best === undefined ? 0 : best.quality;
  const meanQuality = count === 0 ? 0 : floorDiv(totalQuality, count);
  const line = `OK REPORT scope=projects count=${count} best=${bestPid} ` +
    `best_quality=${bestQuality} mean_quality=${meanQuality} total_pixels=${totalPixels}`;
  return { err: null, lines: [line] };
}

function reportProject(registry, pid) {
  const project = registry.getProject(pid);
  if (project === undefined) return { err: "NOT_FOUND", lines: [] };
  const rank = search.rankOf(registry.projectsList(), pid);
  const line = `OK REPORT project=${project.pid} band=${project.band} ` +
    `frames=${project.frameIds.length} width=${project.width} height=${project.height} ` +
    `pixels=${project.pixels} quality=${project.quality} grade=${project.grade} rank=${rank}`;
  return { err: null, lines: [line] };
}

function report(args, registry) {
  for (const key of Object.keys(args)) {
    if (key !== "scope" && key !== "project") return { err: "ARG", lines: [] };
  }
  if (args.project !== undefined) {
    if (args.scope !== undefined) return { err: "ARG", lines: [] };
    if (!validTag(args.project)) return { err: "ARG", lines: [] };
    return reportProject(registry, args.project);
  }
  const scope = (args.scope === undefined ? "frames" : args.scope).toLowerCase();
  if (scope === "frames") return reportFrames(registry);
  if (scope === "projects") return reportProjects(registry);
  return { err: "ARG", lines: [] };
}

module.exports = { meanInt, medianInt, frameStats, report };
