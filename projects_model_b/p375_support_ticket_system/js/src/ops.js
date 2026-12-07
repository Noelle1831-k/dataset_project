"use strict";
// Stateful operations and ticket policy enforcement.
const { createTicket, cloneTicket, computeScore, escalationThreshold,
  shouldAutoEscalate, statusChangeAllowed } = require("./domain");
const { validId, validAgent, validPriority, validCategory, validStatus,
  decodeInt } = require("./lexer");
const metrics = require("./metrics");

function err(code) { return [`ERR ${code}`]; }
function exact(pairs, names) {
  const keys = Object.keys(pairs);
  return keys.length === names.size && keys.every((key) => names.has(key));
}

function createOperationEngine(registry, journal) {
  function register(pairs) {
    if (!exact(pairs, new Set(["id", "agent", "priority", "category"]))) return err("SYNTAX");
    const priority = validPriority(pairs.priority);
    const category = validCategory(pairs.category);
    if (!validId(pairs.id) || !validAgent(pairs.agent) || priority === null || category === null) {
      return err("ARG");
    }
    if (registry.has(pairs.id)) return err("EXISTS");
    const ticket = createTicket(pairs.id, pairs.agent, priority, category);
    journal.record("CREATE", ticket.ticket_id, null);
    registry.add(ticket);
    return [`OK REGISTER id=${ticket.ticket_id} score=${computeScore(ticket)} status=${ticket.status}`];
  }

  function update(pairs) {
    if (!("id" in pairs) || Object.keys(pairs).some((key) => !new Set(["id", "agent", "priority", "status"]).has(key))) {
      return err("SYNTAX");
    }
    if (Object.keys(pairs).length === 1) return err("ARG");
    const ticket = registry.get(pairs.id);
    if (!ticket) return err("NOT_FOUND");
    if (ticket.status === "CLOSED") return err("STATE");
    let nextAgent = ticket.agent;
    let nextPriority = ticket.priority;
    let nextStatus = ticket.status;
    if ("agent" in pairs) {
      if (!validAgent(pairs.agent)) return err("ARG");
      nextAgent = pairs.agent;
    }
    if ("priority" in pairs) {
      nextPriority = validPriority(pairs.priority);
      if (nextPriority === null) return err("ARG");
    }
    if ("status" in pairs) {
      nextStatus = validStatus(pairs.status);
      if (nextStatus === null) return err("ARG");
      if (!statusChangeAllowed(ticket.status, nextStatus)) return err("STATE");
    }
    const before = cloneTicket(ticket);
    ticket.agent = nextAgent;
    ticket.priority = nextPriority;
    ticket.status = nextStatus;
    ticket.updates += 1;
    if (!("status" in pairs) && shouldAutoEscalate(ticket)) ticket.status = "ESCALATED";
    journal.record("UPDATE", ticket.ticket_id, before);
    return [`OK UPDATE id=${ticket.ticket_id} score=${computeScore(ticket)} status=${ticket.status} updates=${ticket.updates}`];
  }

  function remove(pairs) {
    if (!exact(pairs, new Set(["id"])) || !validId(pairs.id)) return err("SYNTAX");
    const ticket = registry.get(pairs.id);
    if (!ticket) return err("NOT_FOUND");
    journal.record("REMOVE", ticket.ticket_id, ticket);
    registry.remove(ticket.ticket_id);
    return [`OK REMOVE id=${ticket.ticket_id}`];
  }

  function rollback(pairs) {
    if (Object.keys(pairs).some((key) => key !== "steps")) return err("SYNTAX");
    const steps = decodeInt(Object.prototype.hasOwnProperty.call(pairs, "steps") ? pairs.steps : "1");
    if (steps === null || steps < 1 || steps > 50) return err("ARG");
    if (journal.size() === 0) return err("EMPTY");
    if (!journal.canRewind(steps)) return err("RANGE");
    for (const entry of journal.rewind(steps)) {
      if (entry.action === "CREATE") registry.remove(entry.ticketId);
      else registry.put(cloneTicket(entry.before));
    }
    return [`OK ROLLBACK steps=${steps}`];
  }

  function inspect(pairs) {
    if (!exact(pairs, new Set(["id"])) || !validId(pairs.id)) return err("SYNTAX");
    const ticket = registry.get(pairs.id);
    if (!ticket) return err("NOT_FOUND");
    return [metrics.renderInspection(ticket, escalationThreshold(ticket))];
  }

  return { register, update, remove, rollback, inspect };
}

module.exports = { createOperationEngine };
