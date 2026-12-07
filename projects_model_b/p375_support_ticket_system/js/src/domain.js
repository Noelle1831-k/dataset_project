"use strict";
// Ticket entities, score weights, and status policy.
const CATEGORY_WEIGHTS = { billing: 20, technical: 30, account: 10, feature: 15, other: 0 };
const STATUS_WEIGHTS = { OPEN: 0, WORKING: 10, ESCALATED: 25, RESOLVED: 40, CLOSED: 50 };
const TERMINAL_STATUS = "CLOSED";

function createTicket(ticketId, agent, priority, category) {
  return { ticket_id: ticketId, agent, priority, category, status: "OPEN", updates: 0 };
}

function computeScore(ticket) {
  return ticket.priority * 20 + CATEGORY_WEIGHTS[ticket.category] + STATUS_WEIGHTS[ticket.status];
}

function escalationThreshold(ticket) {
  if (ticket.priority >= 5) return 3;
  if (ticket.priority === 4) return 4;
  return 0;
}

function shouldAutoEscalate(ticket) {
  const threshold = escalationThreshold(ticket);
  const active = ticket.status === "OPEN" || ticket.status === "WORKING";
  return threshold > 0 && active && ticket.updates >= threshold;
}

function statusChangeAllowed(current, target) {
  if (current === TERMINAL_STATUS) return false;
  if (current === target) return true;
  if (target === "OPEN") return current === "WORKING" || current === "RESOLVED";
  if (target === "WORKING") return current === "OPEN" || current === "ESCALATED" || current === "RESOLVED";
  if (target === "ESCALATED") return current === "OPEN" || current === "WORKING";
  if (target === "RESOLVED") return current === "WORKING" || current === "ESCALATED";
  if (target === "CLOSED") return current === "RESOLVED";
  return false;
}

function cloneTicket(ticket) {
  if (ticket === null || ticket === undefined) return null;
  return { ticket_id: ticket.ticket_id, agent: ticket.agent, priority: ticket.priority,
    category: ticket.category, status: ticket.status, updates: ticket.updates };
}

module.exports = { CATEGORY_WEIGHTS, STATUS_WEIGHTS, createTicket, computeScore,
  escalationThreshold, shouldAutoEscalate, statusChangeAllowed, cloneTicket };
