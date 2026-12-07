"use strict";

const { STATUSES, agentLine } = require("./domain");
const { LexError, readChoice, readInt, readToken, requireKeys } = require("./lexer");

const FILTER_KEYS = ["id", "role", "status", "zone", "min_score", "max_score", "sort", "limit"];
const SORT_KEYS = ["score_desc", "score_asc", "id_asc", "call_asc", "threat_desc"];
const MAX_LIMIT = 1000;

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortAgents(agents, order) {
  const sorted = [...agents];
  if (order === "score_desc") {
    return sorted.sort((a, b) => (b.score - a.score) || (b.kills - a.kills) || (a.id - b.id));
  }
  if (order === "score_asc") {
    return sorted.sort((a, b) => (a.score - b.score) || (a.id - b.id));
  }
  if (order === "id_asc") {
    return sorted.sort((a, b) => a.id - b.id);
  }
  if (order === "call_asc") {
    return sorted.sort((a, b) => compareText(a.call, b.call) || (a.id - b.id));
  }
  if (order === "threat_desc") {
    return sorted.sort((a, b) => (b.threat - a.threat) || (a.id - b.id));
  }
  throw new LexError("BAD_ARG");
}

function filterAgents(repository, args) {
  requireKeys(args, FILTER_KEYS, []);
  const agentId = readInt(args, "id", 1, 999999, false);
  const role = readChoice(args, "role", ["assault", "recon", "support", "heavy"], false);
  const status = readChoice(args, "status", STATUSES, false);
  const zone = readToken(args, "zone", false, false, true);
  const minimum = readInt(args, "min_score", 0, 2000000000, false);
  const maximum = readInt(args, "max_score", 0, 2000000000, false);
  const limit = readInt(args, "limit", 0, MAX_LIMIT, false);
  const order = readChoice(args, "sort", SORT_KEYS, false) || "score_desc";
  if (minimum !== null && maximum !== null && minimum > maximum) throw new LexError("BAD_ARG");
  const matched = repository.values().filter((agent) => {
    if (agentId !== null && agent.id !== agentId) return false;
    if (role !== null && agent.role !== role) return false;
    if (status !== null && agent.status !== status) return false;
    if (zone !== null && agent.zone !== zone) return false;
    if (minimum !== null && agent.score < minimum) return false;
    if (maximum !== null && agent.score > maximum) return false;
    return true;
  });
  const ordered = sortAgents(matched, order);
  const shown = limit === null ? ordered : ordered.slice(0, limit);
  const lines = [`FILTER count=${shown.length} matched=${matched.length}`];
  for (const agent of shown) lines.push(agentLine(agent));
  return lines;
}

function createSearch() {
  return { sortAgents, filterAgents };
}

module.exports = { createSearch, sortAgents, filterAgents, FILTER_KEYS, SORT_KEYS };
