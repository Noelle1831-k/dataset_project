"use strict";

const { LexError, checkKeys, parseId } = require("./lexer");
const {
  createElement, applyUpdate, right, bottom,
} = require("./domain");

const AXES = ["left", "right", "top", "bottom"];
const MODES = ["min", "max", "mean"];

function createOperationEngine(registry, journal) {
  function commit(label) {
    journal.record(label, registry.state());
  }

  function register(fields) {
    const element = createElement(fields);
    if (registry.has(element.eid)) throw new LexError("ID_EXISTS");
    commit("register");
    registry.add(element);
    return `OK REGISTER id=${element.eid}`;
  }

  function update(fields) {
    if (!Object.hasOwn(fields, "id")) throw new LexError("ARG");
    const eid = parseId(fields.id);
    const current = registry.get(eid);
    if (current === undefined) throw new LexError("NOT_FOUND");
    const rest = {};
    for (const [key, value] of Object.entries(fields)) {
      if (key !== "id") rest[key] = value;
    }
    const updated = applyUpdate(current, rest);
    commit("update");
    registry.add(updated);
    return `OK UPDATE id=${eid}`;
  }

  function remove(fields) {
    checkKeys(fields, ["id"]);
    const eid = parseId(fields.id);
    if (!registry.has(eid)) throw new LexError("NOT_FOUND");
    commit("remove");
    registry.remove(eid);
    return `OK REMOVE id=${eid}`;
  }

  function select(target) {
    if (target.scope === "all") return registry.all();
    if (target.scope === "kind") {
      return registry.all().filter((item) => item.kind === target.operand);
    }
    const item = registry.get(target.operand);
    return item === undefined ? [] : [item];
  }

  function align(fields) {
    checkKeys(fields, ["target", "axis", "mode"]);
    const target = parseTargetField(fields.target);
    const axis = fields.axis;
    const mode = fields.mode;
    if (!AXES.includes(axis) || !MODES.includes(mode)) throw new LexError("ARG");
    const selected = select(target);
    if (selected.length === 0) throw new LexError("EMPTY");
    const edges = selected.map((item) => {
      if (axis === "left") return item.x;
      if (axis === "right") return right(item);
      if (axis === "top") return item.y;
      return bottom(item);
    });
    let value;
    if (mode === "min") value = Math.min(...edges);
    else if (mode === "max") value = Math.max(...edges);
    else value = Math.floor(edges.reduce((total, item) => total + item, 0) / edges.length);
    const replacements = [];
    for (const item of selected) {
      let x = item.x;
      let y = item.y;
      if (axis === "left") x = value;
      else if (axis === "right") x = value - item.w;
      else if (axis === "top") y = value;
      else y = value - item.h;
      if (x < 0 || x > 9999 || y < 0 || y > 9999) throw new LexError("RANGE");
      replacements.push({ ...item, x, y });
    }
    commit("align");
    for (const item of replacements) registry.add(item);
    return `OK ALIGN target=${fields.target} axis=${axis} mode=${mode} ` +
      `moved=${replacements.length} value=${value}`;
  }

  function rollback(fields) {
    checkKeys(fields, ["steps"]);
    const steps = require("./lexer").parseInteger(fields.steps, "steps");
    if (steps < 1) throw new LexError("ARG");
    const depth = journal.rollback(steps, registry);
    if (depth < 1) throw new LexError("RANGE");
    return `OK ROLLBACK steps=${steps} count=${depth}`;
  }

  return { register, update, remove, align, rollback };
}

function parseTargetField(value) {
  return require("./lexer").parseTarget(value);
}

module.exports = { createOperationEngine };
