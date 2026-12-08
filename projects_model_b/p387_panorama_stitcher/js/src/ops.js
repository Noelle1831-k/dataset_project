"use strict";

const domain = require("./domain");
const { splitList, takeInt, validTag } = require("./lexer");

const FRAME_FIELDS = [
  ["width", domain.WIDTH_MIN, domain.WIDTH_MAX, true, 0],
  ["height", domain.WIDTH_MIN, domain.WIDTH_MAX, true, 0],
  ["exposure", domain.EXPOSURE_MIN, domain.EXPOSURE_MAX, false, 5000],
  ["rotation", domain.ROTATION_MIN, domain.ROTATION_MAX, false, 0],
  ["overlap", domain.OVERLAP_MIN, domain.OVERLAP_MAX, false, 20],
  ["tint", domain.TINT_MIN, domain.TINT_MAX, false, 0],
];
const EDITABLE = [
  ["exposure", domain.EXPOSURE_MIN, domain.EXPOSURE_MAX],
  ["rotation", domain.ROTATION_MIN, domain.ROTATION_MAX],
  ["tint", domain.TINT_MIN, domain.TINT_MAX],
];

function hasOutsideKey(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) return true;
  }
  return false;
}

function register(args, registry) {
  const allowed = ["id"];
  for (const spec of FRAME_FIELDS) allowed.push(spec[0]);
  if (hasOutsideKey(args, allowed)) return { err: "ARG", line: "" };
  const fid = args.id === undefined ? "" : args.id;
  if (!validTag(fid)) return { err: "ARG", line: "" };
  const values = {};
  for (const [name, low, high, required, fallback] of FRAME_FIELDS) {
    if (args[name] === undefined) {
      if (required) return { err: "ARG", line: "" };
      values[name] = fallback;
      continue;
    }
    const read = takeInt(args, name, false, fallback);
    if (read.err) return { err: read.err, line: "" };
    if (!domain.inRange(read.value, low, high)) return { err: "RANGE", line: "" };
    values[name] = read.value;
  }
  const frame = domain.createFrame(fid, values.width, values.height, values.exposure,
    values.rotation, values.overlap, values.tint);
  const failure = registry.addFrame(frame);
  if (failure) return { err: failure, line: "" };
  return { err: null, line: `OK REGISTER id=${fid} frames=${registry.frameCount()}` };
}

function update(args, registry) {
  if (hasOutsideKey(args, ["id", "exposure", "rotation", "tint"])) {
    return { err: "ARG", line: "" };
  }
  const fid = args.id === undefined ? "" : args.id;
  if (!validTag(fid)) return { err: "ARG", line: "" };
  const frame = registry.getFrame(fid);
  if (frame === undefined) return { err: "NOT_FOUND", line: "" };
  let changed = 0;
  for (const [name, low, high] of EDITABLE) {
    if (args[name] === undefined) continue;
    const read = takeInt(args, name, false, 0);
    if (read.err) return { err: read.err, line: "" };
    if (!domain.inRange(read.value, low, high)) return { err: "RANGE", line: "" };
    frame[name] = read.value;
    changed += 1;
  }
  if (changed === 0) return { err: "ARG", line: "" };
  return {
    err: null,
    line: `OK UPDATE id=${fid} exposure=${frame.exposure} rotation=${frame.rotation} tint=${frame.tint}`,
  };
}

function remove(args, registry) {
  if (hasOutsideKey(args, ["id"])) return { err: "ARG", line: "" };
  const fid = args.id === undefined ? "" : args.id;
  if (!validTag(fid)) return { err: "ARG", line: "" };
  const failure = registry.removeFrame(fid);
  if (failure) return { err: failure, line: "" };
  return { err: null, line: `OK REMOVE id=${fid} remaining=${registry.frameCount()}` };
}

function stitch(args, registry) {
  if (hasOutsideKey(args, ["project", "frames", "mode"])) return { err: "ARG", line: "" };
  const pid = args.project === undefined ? "" : args.project;
  if (!validTag(pid)) return { err: "ARG", line: "" };
  const ids = splitList(args.frames === undefined ? "" : args.frames);
  if (ids.length < 2 || ids.length > domain.MAX_PLAN_FRAMES) return { err: "ARG", line: "" };
  const unique = new Set(ids);
  if (unique.size !== ids.length) return { err: "DUPLICATE", line: "" };
  const mode = (args.mode === undefined ? "linear" : args.mode).toLowerCase();
  if (!domain.MODES.includes(mode)) return { err: "ARG", line: "" };
  const picked = [];
  for (const fid of ids) {
    if (!validTag(fid)) return { err: "ARG", line: "" };
    const frame = registry.getFrame(fid);
    if (frame === undefined) return { err: "NOT_FOUND", line: "" };
    picked.push(frame);
  }
  let width = picked[0].width;
  let minOverlap = 100;
  for (let index = 1; index < picked.length; index += 1) {
    const frame = picked[index];
    let span = domain.floorDiv(frame.width * (100 - frame.overlap), 100);
    if (span < 1) span = 1;
    width += span;
    if (frame.overlap < minOverlap) minOverlap = frame.overlap;
  }
  let tallest = 0;
  for (const frame of picked) {
    if (frame.height > tallest) tallest = frame.height;
  }
  let height = domain.floorDiv(tallest * domain.MODE_FACTOR[mode], 100);
  if (height < 1) height = 1;
  const pixels = width * height;
  let total = 0;
  for (const frame of picked) total += frame.exposure;
  const meanExposure = domain.floorDiv(total, picked.length);
  let spread = 0;
  let twist = 0;
  for (const frame of picked) {
    spread += Math.abs(frame.exposure - meanExposure);
    twist += Math.abs(frame.rotation);
  }
  spread = domain.floorDiv(spread, picked.length);
  twist = domain.floorDiv(twist, picked.length);
  const penalty = spread * 2 + twist * 3 + (100 - minOverlap) * 5;
  const quality = domain.clamp(10000 - penalty, 0, 10000);
  const grade = domain.gradeFor(quality);
  const project = domain.createProject(pid, domain.MODE_BAND[mode], mode, width,
    height, pixels, quality, grade, ids);
  const failure = registry.addProject(project);
  if (failure) return { err: failure, line: "" };
  return {
    err: null,
    line: `OK STITCH project=${pid} band=${project.band} width=${width} height=${height} ` +
      `pixels=${pixels} quality=${quality} grade=${grade} frames=${picked.length}`,
  };
}

function dispatch(command, args, registry) {
  const table = { REGISTER: register, UPDATE: update, REMOVE: remove, STITCH: stitch };
  const handler = table[command];
  if (handler === undefined) return { err: "UNKNOWN", line: "" };
  return handler(args, registry);
}

module.exports = { dispatch, register, update, remove, stitch, FRAME_FIELDS };
