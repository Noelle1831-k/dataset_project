"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const events = new Map();
  const games = new Map();
  let sequence = 0;

  function addEvent(event) {
    if (events.has(event.id)) {
      throw new DomainError("DUPLICATE");
    }
    events.set(event.id, event);
  }

  function addGame(game) {
    if (games.has(game.id)) {
      throw new DomainError("DUPLICATE");
    }
    games.set(game.id, game);
  }

  function resolveEvent(eventId) {
    if (!events.has(eventId)) {
      throw new DomainError("NOT_FOUND");
    }
    return events.get(eventId);
  }

  function resolveGame(gameId) {
    if (!games.has(gameId)) {
      throw new DomainError("NOT_FOUND");
    }
    return games.get(gameId);
  }

  function nextSequence() {
    sequence += 1;
    return sequence;
  }

  return {
    addEvent,
    addGame,
    eventCatalog: events,
    gameCatalog: games,
    nextSequence,
    resolveEvent,
    resolveGame,
  };
}

module.exports = { createRegistry };
