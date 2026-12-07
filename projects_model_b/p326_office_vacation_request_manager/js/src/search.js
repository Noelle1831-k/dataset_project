"use strict";

const { parseStatus } = require("./domain");
const { requireKeys } = require("./lexer");

const SORT_MODES = ["start", "req", "days", "emp"];

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function compareRequests(left, right, mode) {
  if (mode === "req") return compareText(left.req, right.req);
  if (mode === "days") {
    return (right.days - left.days) || compareText(left.req, right.req);
  }
  if (mode === "emp") {
    return compareText(left.emp, right.emp) || compareText(left.req, right.req);
  }
  return (left.startOrd - right.startOrd) || compareText(left.req, right.req);
}

function filterRequests(registry, args) {
  requireKeys(args, [], ["req", "emp", "status", "dept", "sort"]);
  const wantedReq = args.req;
  const wantedEmp = args.emp;
  const wantedDept = args.dept;
  const wantedStatus = args.status !== undefined ? parseStatus(args.status) : null;
  const mode = args.sort !== undefined ? args.sort : "start";
  if (!SORT_MODES.includes(mode)) {
    const error = new Error("ARG");
    error.code = "ARG";
    throw error;
  }
  const selected = [];
  for (const item of registry.requests.values()) {
    if (wantedReq !== undefined && item.req !== wantedReq) continue;
    if (wantedEmp !== undefined && item.emp !== wantedEmp) continue;
    if (wantedStatus !== null && item.status !== wantedStatus) continue;
    if (wantedDept !== undefined) {
      const person = registry.employees.get(item.emp);
      if (!person || person.dept !== wantedDept) continue;
    }
    selected.push(item);
  }
  selected.sort((left, right) => compareRequests(left, right, mode));
  const lines = [`OK FILTER count=${selected.length}`];
  for (const item of selected) {
    lines.push(`ROW req=${item.req} emp=${item.emp} start=${item.start} ` +
      `days=${item.days} status=${item.status} reason=${item.reason}`);
  }
  return lines;
}

module.exports = { SORT_MODES, compareRequests, filterRequests };
