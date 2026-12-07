"use strict";
// Indexed ticket repository with copy-out reads.
const { cloneTicket } = require("./domain");

function createRegistry() {
  const items = new Map();
  let revision = 0;

  function add(ticket) {
    items.set(ticket.ticket_id, ticket);
    revision += 1;
  }
  function get(ticketId) { return items.get(ticketId) || null; }
  function has(ticketId) { return items.has(ticketId); }
  function remove(ticketId) { return items.delete(ticketId); }
  function put(ticket) {
    if (ticket) {
      items.set(ticket.ticket_id, ticket);
      revision += 1;
    }
  }
  function clear() { items.clear(); revision += 1; }
  function count() { return items.size; }
  function getRevision() { return revision; }
  function allTickets() { return Array.from(items.values(), cloneTicket); }

  return { add, get, has, remove, put, clear, count, getRevision, allTickets };
}

module.exports = { createRegistry };
