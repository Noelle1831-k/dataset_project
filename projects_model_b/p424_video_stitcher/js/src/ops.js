"use strict";
const { FIELDS, FIELD_LIMITS, MODES, validField, assembleProject } = require("./domain");
const { only, bounded, csvIds, isIdentifier } = require("./lexer");
const metrics = require("./metrics");

function createOperationEngine(registry, journal) {
  function register(args) {
    if (!only(args, [...FIELDS, "id"]) || args.id === undefined) return "ERR SYNTAX";
    if (FIELDS.some((field) => args[field] === undefined)) return "ERR SYNTAX";
    if (!isIdentifier(args.id)) return "ERR ARG";
    const values = {};
    for (const field of FIELDS) {
      const value = bounded(args[field], FIELD_LIMITS[field][0], FIELD_LIMITS[field][1]);
      if (value === null) return "ERR ARG";
      values[field] = value;
    }
    if (registry.getClip(args.id)) return "ERR EXISTS";
    journal.capture(registry, "REGISTER");
    registry.addClip({ id: args.id, ...values });
    const [clips] = registry.counts();
    return `OK REGISTER id=${args.id} clips=${clips}`;
  }
  function update(args) {
    if (!only(args, [...FIELDS, "id"]) || args.id === undefined) return "ERR SYNTAX";
    if (!isIdentifier(args.id)) return "ERR ARG";
    const clip = registry.getClip(args.id);
    if (!clip) return "ERR NOT_FOUND";
    const supplied = FIELDS.filter((field) => args[field] !== undefined);
    if (supplied.length === 0) return "ERR SYNTAX";
    const values = {};
    for (const field of supplied) {
      const value = bounded(args[field], FIELD_LIMITS[field][0], FIELD_LIMITS[field][1]);
      if (value === null) return "ERR ARG";
      values[field] = value;
    }
    const affected = registry.projectsUsing(args.id);
    journal.capture(registry, "UPDATE");
    const next = { id: args.id };
    for (const field of FIELDS) next[field] = values[field] === undefined ? clip[field] : values[field];
    registry.addClip(next);
    registry.rebuild(affected);
    return `OK UPDATE id=${args.id} projects=${affected.length}`;
  }
  function remove(args) {
    if (!only(args, ["id"]) || args.id === undefined) return "ERR SYNTAX";
    if (!isIdentifier(args.id)) return "ERR ARG";
    if (!registry.getClip(args.id)) return "ERR NOT_FOUND";
    if (registry.projectsUsing(args.id).length > 0) return "ERR IN_USE";
    journal.capture(registry, "REMOVE");
    registry.removeClip(args.id);
    const [clips] = registry.counts();
    return `OK REMOVE id=${args.id} clips=${clips}`;
  }
  function stitch(args) {
    const allowed = ["project", "clips", "mode", "overlap"];
    if (!only(args, allowed) || allowed.some((key) => args[key] === undefined)) return "ERR SYNTAX";
    if (!isIdentifier(args.project) || !MODES.includes(args.mode)) return "ERR ARG";
    const overlap = bounded(args.overlap, 0, 2000);
    if (overlap === null || (args.mode === "cut" && overlap !== 0)) return "ERR ARG";
    const ids = csvIds(args.clips);
    if (ids === null || ids.length < 2) return "ERR ARG";
    if (ids.some((cid) => !registry.getClip(cid))) return "ERR NOT_FOUND";
    journal.capture(registry, "STITCH");
    const project = assembleProject(args.project, ids, args.mode, overlap, registry.getClips());
    registry.addProject(project);
    return `OK STITCH project=${args.project} clips=${ids.length} total=${project.total} ` +
      `smooth=${project.smooth} mode=${args.mode} clamped=${project.clamped} alerts=${project.alerts}`;
  }
  function inspect(args) {
    if (Object.keys(args).length === 0) {
      const [clips, projects] = registry.counts();
      return `HISTORY mutations=${journal.size()} clips=${clips} projects=${projects}`;
    }
    if (!only(args, ["clip", "project"])) return "ERR SYNTAX";
    if (args.clip !== undefined && args.project !== undefined) return "ERR SYNTAX";
    if (args.clip !== undefined) {
      const clip = registry.getClip(args.clip);
      return clip ? metrics.renderClip(clip) : "ERR NOT_FOUND";
    }
    const project = registry.getProject(args.project);
    return project ? metrics.renderProject(project) : "ERR NOT_FOUND";
  }
  return { register, update, remove, stitch, inspect };
}

module.exports = { createOperationEngine };
