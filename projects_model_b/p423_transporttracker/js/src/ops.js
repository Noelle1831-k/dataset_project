"use strict";

// Stateful domain operations, policy rules and journaled mutations.

const domain = require("./domain");
const lexer = require("./lexer");

function createOperationEngine(repo, journal) {
  function register(args) {
    if (args.length !== 4) throw new lexer.LexError(lexer.ERR_SYNTAX, "REGISTER");
    const vid = lexer.decodeWord(args[0], 1, 24);
    const mode = args[1];
    if (!domain.MODES.includes(mode)) throw new lexer.LexError(lexer.ERR_BADARG, mode);
    const route = lexer.decodeWord(args[2], 1, 16);
    const capacity = lexer.decodeInt(args[3], domain.CAP_MIN, domain.CAP_MAX);
    if (repo.has(vid)) throw new lexer.LexError(lexer.ERR_EXISTS, vid);
    journal.record(vid, null);
    repo.add(domain.createVehicle(vid, mode, route, capacity));
    return ["OK REGISTER " + vid];
  }

  function update(args) {
    if (args.length !== 4) throw new lexer.LexError(lexer.ERR_SYNTAX, "UPDATE");
    const vid = lexer.decodeWord(args[0], 1, 24);
    const vehicle = repo.get(vid);
    if (vehicle === null) throw new lexer.LexError(lexer.ERR_NOTFOUND, vid);
    const stopIndex = lexer.decodeInt(args[1], domain.MIN_STOP_INDEX, domain.MAX_STOP_INDEX);
    const delaySec = lexer.decodeInt(args[2], domain.MIN_DELAY_SEC, domain.MAX_DELAY_SEC);
    const passengers = lexer.decodeInt(args[3], 0, vehicle.capacity);
    if (!domain.passengersFit(vehicle, passengers)) {
      throw new lexer.LexError(lexer.ERR_BADARG, args[3]);
    }
    journal.record(vid, domain.cloneVehicle(vehicle));
    vehicle.stopIndex = stopIndex;
    vehicle.delaySec = delaySec;
    vehicle.passengers = passengers;
    const status = domain.statusOf(vehicle);
    const score = domain.scoreOf(vehicle);
    return ["OK UPDATE " + vid + " " + status + " " + score];
  }

  function remove(args) {
    if (args.length !== 1) throw new lexer.LexError(lexer.ERR_SYNTAX, "REMOVE");
    const vid = lexer.decodeWord(args[0], 1, 24);
    const old = repo.get(vid);
    if (old === null) throw new lexer.LexError(lexer.ERR_NOTFOUND, vid);
    journal.record(vid, domain.cloneVehicle(old));
    repo.drop(vid);
    return ["OK REMOVE " + vid];
  }

  function rollback(args) {
    if (args.length !== 1) throw new lexer.LexError(lexer.ERR_SYNTAX, "ROLLBACK");
    const count = lexer.decodeInt(args[0], 1, lexer.MAX_ROLLBACK);
    const pending = journal.remaining();
    if (pending === 0) throw new lexer.LexError(lexer.ERR_EMPTY, "journal");
    if (count > pending) throw new lexer.LexError(lexer.ERR_RANGE, args[0]);
    const restored = journal.replay(count, repo);
    return ["OK ROLLBACK " + restored + " " + journal.remaining()];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
