"use strict";

const {
  addAttendee,
  DomainError,
  makeEvent,
  makeGame,
  removeAttendee,
  validatePlan,
} = require("./domain");
const { parseInteger, parseWord, requireFields } = require("./lexer");

function createOperationEngine(registry, journal) {
  function createEvent(fields) {
    requireFields(fields, ["id", "name", "day", "duration", "capacity"]);
    const event = makeEvent(fields);
    registry.addEvent(event);
    return [
      `EVENT ${event.id} day=${event.day} duration=${event.duration} ` +
        `capacity=${event.capacity}`,
    ];
  }

  function createGame(fields) {
    requireFields(fields, [
      "id", "name", "min", "max", "minutes", "complexity",
    ]);
    const game = makeGame(fields);
    registry.addGame(game);
    return [
      `GAME ${game.id} players=${game.minPlayers}-${game.maxPlayers} ` +
        `minutes=${game.minutes} complexity=${game.complexity}`,
    ];
  }

  function join(fields) {
    requireFields(fields, ["event", "player"]);
    const event = registry.resolveEvent(parseWord(fields.event));
    const player = parseWord(fields.player);
    addAttendee(event, player);
    return [`JOIN ${event.id} ${player} attendees=${event.attendees.length}`];
  }

  function plan(fields) {
    requireFields(fields, ["event", "game"]);
    const event = registry.resolveEvent(parseWord(fields.event));
    const game = registry.resolveGame(parseWord(fields.game));
    const players = validatePlan(event, game);
    const seq = registry.nextSequence();
    const planned = {
      seq,
      gameId: game.id,
      players,
      minutes: game.minutes,
      complexity: game.complexity,
    };
    event.plans.push(planned);
    journal.recordPlan(event.id, planned);
    return [
      `PLAN ${event.id} seq=${seq} game=${game.id} ` +
        `players=${players} minutes=${game.minutes}`,
    ];
  }

  function cancel(fields) {
    requireFields(fields, ["event"], ["player", "seq"]);
    const event = registry.resolveEvent(parseWord(fields.event));
    const hasPlayer = fields.player !== undefined;
    const hasSeq = fields.seq !== undefined;
    if (hasPlayer === hasSeq) {
      throw new DomainError("BAD_ARG");
    }
    if (hasPlayer) {
      const player = parseWord(fields.player);
      removeAttendee(event, player);
      return [
        `CANCEL ${event.id} player=${player} attendees=${event.attendees.length}`,
      ];
    }
    const seq = parseInteger(fields.seq, 1, 1000000000);
    const index = event.plans.findIndex((item) => item.seq === seq);
    if (index < 0) {
      throw new DomainError("NOT_FOUND");
    }
    event.plans.splice(index, 1);
    journal.dropPlan(event.id, seq);
    return [`CANCEL ${event.id} plan=${seq} plans=${event.plans.length}`];
  }

  function undo(fields) {
    requireFields(fields, ["event"]);
    const event = registry.resolveEvent(parseWord(fields.event));
    const planned = journal.undoPlan(event.id);
    if (planned === null) {
      throw new DomainError("NO_PLAN");
    }
    event.plans = event.plans.filter((item) => item.seq !== planned.seq);
    return [`UNDO ${event.id} seq=${planned.seq}`];
  }

  return { cancel, createEvent, createGame, join, plan, undo };
}

module.exports = { createOperationEngine };
