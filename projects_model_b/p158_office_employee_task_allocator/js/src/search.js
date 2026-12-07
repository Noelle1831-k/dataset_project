"use strict";

const { checkKeys, enumField, intField } = require("./lexer");
const { compareIdent } = require("./registry");

const STATUS_CHOICES = ["OPEN", "ACTIVE", "COMPLETE", "ALL"];
const SORT_CHOICES = ["TASK", "SKILL", "EFFORT", "PRIORITY", "PROGRESS", "EMP", "NAME"];
const ORDER_CHOICES = ["ASC", "DESC"];

function projection(sort) {
  if (sort === "SKILL") {
    return (task) => task.skill;
  }
  if (sort === "EFFORT") {
    return (task) => task.effort;
  }
  if (sort === "PRIORITY") {
    return (task) => task.priority;
  }
  if (sort === "PROGRESS") {
    return (task) => task.progress;
  }
  if (sort === "EMP") {
    return (task) => task.owner || "~";
  }
  if (sort === "NAME") {
    return (task) => task.title;
  }
  return (task) => task.ident;
}

function compareValues(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function selectTasks(registry, status, sort, order, limit) {
  const rows = registry.listTasks().filter(
    (task) => status === "ALL" || task.status === status,
  );
  rows.sort((a, b) => compareIdent(a.ident, b.ident));
  const read = projection(sort);
  const sign = order === "DESC" ? -1 : 1;
  rows.sort((a, b) => compareValues(read(a), read(b)) * sign);
  return rows.slice(0, limit);
}

function renderRow(task) {
  const owner = task.owner || "-";
  return `ROW task=${task.ident} emp=${owner} status=${task.status} ` +
    `progress=${task.progress} skill=${task.skill} effort=${task.effort} ` +
    `priority=${task.priority}`;
}

function handleFilter(fields, registry) {
  checkKeys(fields, ["status", "sort", "order", "limit"]);
  const status = enumField(fields, "status", STATUS_CHOICES, "ALL");
  const sort = enumField(fields, "sort", SORT_CHOICES, "TASK");
  const order = enumField(fields, "order", ORDER_CHOICES, "ASC");
  const limit = intField(fields, "limit", 0, 200, 200);
  const rows = selectTasks(registry, status, sort, order, limit);
  const lines = rows.map((task) => renderRow(task));
  lines.push(`FILTER count=${rows.length}`);
  return lines;
}

module.exports = { selectTasks, renderRow, handleFilter };
