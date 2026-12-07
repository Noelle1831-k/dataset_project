"use strict";

const { LexError, parseInteger, validIdentifier } = require("./lexer");
const { DomainError, createWorkspace, checkedSeats, checkedOccupied } = require("./domain");

function createOperationEngine(registry, journal) {
  function register(wid, zone, seatsToken, occupiedToken) {
    if (!validIdentifier(wid) || !validIdentifier(zone)) {
      throw new LexError("BAD_ID");
    }
    const seats = parseInteger(seatsToken, 1, 1000);
    const occupied = parseInteger(occupiedToken, 0, seats);
    const workspace = createWorkspace(wid, zone, seats, occupied);
    registry.add(workspace);
    journal.record(wid, null, "REGISTER");
    return workspace;
  }

  function update(wid, fields) {
    for (const key of Object.keys(fields)) {
      if (key !== "zone" && key !== "seats" && key !== "occupied") {
        throw new LexError("BAD_FIELD");
      }
    }
    const old = registry.get(wid);
    let zone = old.zone;
    let seats = old.seats;
    let occupied = old.occupied;
    if (fields.zone !== undefined) {
      if (!validIdentifier(fields.zone)) {
        throw new LexError("BAD_ID");
      }
      zone = fields.zone;
    }
    if (fields.seats !== undefined) {
      seats = checkedSeats(parseInteger(fields.seats));
    }
    if (fields.occupied !== undefined) {
      occupied = parseInteger(fields.occupied);
    }
    occupied = checkedOccupied(occupied, seats);
    const updated = createWorkspace(wid, zone, seats, occupied);
    registry.replace(updated);
    journal.record(wid, old, "UPDATE");
    return updated;
  }

  function remove(wid) {
    const old = registry.get(wid);
    registry.remove(wid);
    journal.record(wid, old, "REMOVE");
    return old;
  }

  function rollback(steps) {
    if (steps < 1 || steps > journal.remaining()) {
      throw new DomainError("ROLLBACK_RANGE");
    }
    for (let count = 0; count < steps; count += 1) {
      const entry = journal.pop();
      if (entry.before === null) {
        registry.remove(entry.wid);
      } else if (registry.contains(entry.wid)) {
        registry.replace(entry.before);
      } else {
        registry.add(entry.before);
      }
    }
    return steps;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
