"use strict";
const { CliError } = require("./lexer");
function createRegistry() {
  const routes = new Map();
  let added = 0;
  let removed = 0;
  return {
    count() { return routes.size; },
    add(route) {
      if (routes.has(route.id)) throw new CliError("ERR_EXISTS");
      routes.set(route.id, route);
      added += 1;
    },
    get(id) {
      if (!routes.has(id)) throw new CliError("ERR_NOT_FOUND");
      return routes.get(id);
    },
    replace(route) {
      if (!routes.has(route.id)) throw new CliError("ERR_NOT_FOUND");
      routes.set(route.id, route);
    },
    remove(id) {
      if (!routes.has(id)) throw new CliError("ERR_NOT_FOUND");
      routes.delete(id);
      removed += 1;
    },
    allRoutes() {
      return Array.from(routes.values()).sort((left, right) => {
        return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
      });
    },
    modeCounts() {
      const counts = { BUS: 0, METRO: 0, TRAM: 0, RAIL: 0 };
      for (const route of routes.values()) counts[route.mode] = (counts[route.mode] || 0) + 1;
      return counts;
    },
    snapshot() { return new Map(routes); },
    restore(snapshot) {
      routes.clear();
      for (const [id, route] of snapshot.entries()) routes.set(id, route);
    },
    counters() { return { added, removed }; },
  };
}
module.exports = { createRegistry };
