"use strict";

const { LexError, parseInteger, requireKeys } = require("./lexer");

const FILTER_FIELDS = new Set(["prio", "dur", "deadline", "start"]);
const COMPARISONS = new Set(["lt", "lte", "eq", "gte", "gt"]);
const SORT_FIELDS = new Set(["id", "prio", "dur", "deadline", "start"]);
const STATUS_VALUES = new Set(["ALL", "SCHEDULED", "UNSCHEDULED"]);

function createFilterSpec() {
  return {
    field: null, op: null, value: null,
    status: "ALL", sort: "id", order: "asc", limit: null,
  };
}

function buildFilter(args) {
  requireKeys(args, [], [
    "field", "op", "value", "status", "sort", "order", "limit",
  ]);
  const spec = createFilterSpec();
  const present = ["field", "op", "value"].filter((key) =>
    Object.prototype.hasOwnProperty.call(args, key));
  if (present.length > 0 && present.length < 3) {
    throw new LexError("SYNTAX");
  }
  if (present.length === 3) {
    if (!FILTER_FIELDS.has(args.field) || !COMPARISONS.has(args.op)) {
      throw new LexError("SYNTAX");
    }
    spec.field = args.field;
    spec.op = args.op;
    spec.value = parseInteger(args.value);
  }
  if (args.status !== undefined) {
    if (!STATUS_VALUES.has(args.status)) {
      throw new LexError("SYNTAX");
    }
    spec.status = args.status;
  }
  if (args.sort !== undefined) {
    if (!SORT_FIELDS.has(args.sort)) {
      throw new LexError("SYNTAX");
    }
    spec.sort = args.sort;
  }
  if (args.order !== undefined) {
    if (args.order !== "asc" && args.order !== "desc") {
      throw new LexError("SYNTAX");
    }
    spec.order = args.order;
  }
  if (args.limit !== undefined) {
    spec.limit = parseInteger(args.limit);
    if (spec.limit < 1 || spec.limit > 1000) {
      throw new LexError("RANGE");
    }
  }
  return spec;
}

function matches(value, op, target) {
  switch (op) {
    case "lt": return value < target;
    case "lte": return value <= target;
    case "eq": return value === target;
    case "gte": return value >= target;
    default: return value > target;
  }
}

function sortValue(task, field) {
  return field === "id" ? task.id : task[field];
}

function compareTasks(left, right, spec) {
  const leftValue = sortValue(left, spec.sort);
  const rightValue = sortValue(right, spec.sort);
  if (leftValue !== rightValue) {
    const base = leftValue < rightValue ? -1 : 1;
    return spec.order === "asc" ? base : -base;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function applyFilter(tasks, spec) {
  const chosen = tasks.filter((task) => {
    if (spec.status !== "ALL" && task.status !== spec.status) {
      return false;
    }
    if (spec.field !== null && !matches(task[spec.field], spec.op, spec.value)) {
      return false;
    }
    return true;
  });
  chosen.sort((left, right) => compareTasks(left, right, spec));
  return spec.limit === null ? chosen : chosen.slice(0, spec.limit);
}

module.exports = { buildFilter, applyFilter };
