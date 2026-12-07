"use strict";
// Predicate scanning, deterministic sorting, and agent ranking.
const { computeScore } = require("./domain");
const { validStatus, validAgent, validPriority, validCategory, decodeInt } = require("./lexer");
const metrics = require("./metrics");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function comparator(mode) {
  if (mode === "agent") return (a, b) => compareText(a.agent, b.agent) || compareText(a.ticket_id, b.ticket_id);
  if (mode === "priority") {
    return (a, b) => (b.priority - a.priority) || (computeScore(b) - computeScore(a)) ||
      compareText(a.ticket_id, b.ticket_id);
  }
  if (mode === "score") {
    return (a, b) => (computeScore(b) - computeScore(a)) || (b.priority - a.priority) ||
      compareText(a.ticket_id, b.ticket_id);
  }
  return (a, b) => compareText(a.ticket_id, b.ticket_id);
}

function matches(ticket, status, agent, priority, category) {
  return (status === null || ticket.status === status) &&
    (agent === null || ticket.agent === agent) &&
    (priority === null || ticket.priority === priority) &&
    (category === null || ticket.category === category);
}

function applyFilter(registry, pairs) {
  const allowed = new Set(["status", "agent", "priority", "category", "sort", "limit"]);
  if (Object.keys(pairs).some((key) => !allowed.has(key))) return ["ERR SYNTAX"];
  const status = "status" in pairs ? validStatus(pairs.status) : null;
  const agent = "agent" in pairs ? validAgent(pairs.agent) : null;
  const priority = "priority" in pairs ? validPriority(pairs.priority) : null;
  const category = "category" in pairs ? validCategory(pairs.category) : null;
  if (("status" in pairs && status === null) || ("agent" in pairs && agent === null) ||
      ("priority" in pairs && priority === null) || ("category" in pairs && category === null)) {
    return ["ERR ARG"];
  }
  const mode = pairs.sort || "id";
  if (!["id", "agent", "priority", "score"].includes(mode)) return ["ERR ARG"];
  const limit = decodeInt("limit" in pairs ? pairs.limit : "50");
  if (limit === null || limit < 1 || limit > 50) return ["ERR ARG"];
  const found = registry.allTickets().filter((ticket) =>
    matches(ticket, status, agent, priority, category));
  found.sort(comparator(mode));
  return metrics.renderFilter(found, limit);
}

function leaderboard(registry, pairs) {
  if (Object.keys(pairs).some((key) => key !== "limit")) return ["ERR SYNTAX"];
  const limit = decodeInt("limit" in pairs ? pairs.limit : "5");
  if (limit === null || limit < 1 || limit > 50) return ["ERR ARG"];
  const groups = new Map();
  for (const ticket of registry.allTickets()) {
    if (!groups.has(ticket.agent)) {
      groups.set(ticket.agent, { agent: ticket.agent, tickets: 0, score: 0, resolved: 0, escalated: 0 });
    }
    const group = groups.get(ticket.agent);
    group.tickets += 1;
    group.score += computeScore(ticket);
    if (ticket.status === "RESOLVED") group.resolved += 1;
    if (ticket.status === "ESCALATED") group.escalated += 1;
  }
  const rows = Array.from(groups.values());
  rows.sort((a, b) => (b.score - a.score) || (b.resolved - a.resolved) ||
    (b.tickets - a.tickets) || compareText(a.agent, b.agent));
  return metrics.renderLeaderboard(rows, limit);
}

module.exports = { applyFilter, leaderboard, compareText, comparator };
