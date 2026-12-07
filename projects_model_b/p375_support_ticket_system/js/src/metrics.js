"use strict";
// Integer rollups and canonical output formatting.
const { computeScore } = require("./domain");

function meanScore(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianScore(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function renderTicket(ticket) {
  return `TICKET id=${ticket.ticket_id} agent=${ticket.agent} priority=${ticket.priority} ` +
    `category=${ticket.category} status=${ticket.status} updates=${ticket.updates} score=${computeScore(ticket)}`;
}

function renderInspection(ticket, threshold) {
  return `OK INSPECT id=${ticket.ticket_id} agent=${ticket.agent} priority=${ticket.priority} ` +
    `category=${ticket.category} status=${ticket.status} updates=${ticket.updates} ` +
    `score=${computeScore(ticket)} threshold=${threshold}`;
}

function renderFilter(tickets, limit) {
  const values = tickets.map(computeScore);
  const max = values.length === 0 ? 0 : Math.max(...values);
  const lines = [`OK FILTER count=${tickets.length} avg=${meanScore(values)} ` +
    `max=${max} median=${medianScore(values)}`];
  for (let index = 0; index < tickets.length && index < limit; index += 1) {
    lines.push(renderTicket(tickets[index]));
  }
  return lines;
}

function renderLeaderboard(rows, limit) {
  const lines = [`OK LEADERBOARD count=${rows.length}`];
  let rank = 0;
  while (rank < rows.length && rank < limit) {
    const row = rows[rank];
    rank += 1;
    lines.push(`RANK rank=${rank} agent=${row.agent} tickets=${row.tickets} ` +
      `score=${row.score} escalated=${row.escalated} resolved=${row.resolved}`);
  }
  return lines;
}

module.exports = { meanScore, medianScore, renderTicket, renderInspection, renderFilter, renderLeaderboard };
