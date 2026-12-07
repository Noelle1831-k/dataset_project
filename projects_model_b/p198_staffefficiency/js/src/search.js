"use strict";

const { ROLES, efficiency } = require("./domain");
const { parseInteger, parseKeyValues } = require("./lexer");

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function parseFilter(args) {
  if (args.length !== 4) {
    return { params: null, error: "ERR SYNTAX" };
  }
  const values = parseKeyValues(args, ["role", "min_eff", "order", "limit"]);
  const required = ["role", "min_eff", "order", "limit"];
  if (values === null || Object.keys(values).length !== required.length) {
    return { params: null, error: "ERR SYNTAX" };
  }
  if (values.role !== "*" && !ROLES.includes(values.role)) {
    return { params: null, error: "ERR ROLE" };
  }
  const minimum = parseInteger(values.min_eff, 0, 10000);
  if (minimum === null) {
    return { params: null, error: "ERR RANGE" };
  }
  const limit = parseInteger(values.limit, 1, 50);
  if (limit === null) {
    return { params: null, error: "ERR RANGE" };
  }
  if (!["eff", "skill", "morale", "id"].includes(values.order)) {
    return { params: null, error: "ERR ARG" };
  }
  return { params: { role: values.role, minimum, order: values.order, limit }, error: null };
}

function comparatorFor(order) {
  if (order === "eff") {
    return (a, b) => (efficiency(b) - efficiency(a)) || compareId(a.ident, b.ident);
  }
  if (order === "skill") {
    return (a, b) => (b.skill - a.skill) || (efficiency(b) - efficiency(a)) ||
      compareId(a.ident, b.ident);
  }
  if (order === "morale") {
    return (a, b) => (b.morale - a.morale) || (efficiency(b) - efficiency(a)) ||
      compareId(a.ident, b.ident);
  }
  return (a, b) => compareId(a.ident, b.ident);
}

function createSearchService(registry) {
  function filter(args) {
    const parsed = parseFilter(args);
    if (parsed.error !== null) {
      return [parsed.error];
    }
    const params = parsed.params;
    const rows = registry.all().filter((item) => {
      if (params.role !== "*" && item.role !== params.role) {
        return false;
      }
      return efficiency(item) >= params.minimum;
    });
    rows.sort(comparatorFor(params.order));
    const shown = rows.slice(0, params.limit);
    const lines = [`LIST count=${shown.length}`];
    shown.forEach((item, index) => {
      lines.push(`ITEM rank=${index + 1} id=${item.ident} role=${item.role} eff=${efficiency(item)}`);
    });
    return lines;
  }

  return { filter };
}

module.exports = { createSearchService };
