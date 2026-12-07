"use strict";

const { parseInteger, parseWord } = require("./lexer");

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
    this.name = "DomainError";
  }
}

const LIMITS = {
  day: [1, 365],
  duration: [1, 720],
  capacity: [1, 64],
  players: [1, 32],
  minutes: [1, 600],
  complexity: [1, 5],
};

function makeEvent(fields) {
  return {
    id: parseWord(fields.id),
    name: parseWord(fields.name),
    day: parseInteger(fields.day, ...LIMITS.day),
    duration: parseInteger(fields.duration, ...LIMITS.duration),
    capacity: parseInteger(fields.capacity, ...LIMITS.capacity),
    attendees: [],
    plans: [],
  };
}

function makeGame(fields) {
  const minimum = parseInteger(fields.min, ...LIMITS.players);
  const maximum = parseInteger(fields.max, ...LIMITS.players);
  if (maximum < minimum) {
    throw new DomainError("BAD_ARG");
  }
  return {
    id: parseWord(fields.id),
    name: parseWord(fields.name),
    minPlayers: minimum,
    maxPlayers: maximum,
    minutes: parseInteger(fields.minutes, ...LIMITS.minutes),
    complexity: parseInteger(fields.complexity, ...LIMITS.complexity),
  };
}

function addAttendee(event, player) {
  if (event.attendees.length >= event.capacity) {
    throw new DomainError("CAPACITY");
  }
  if (event.attendees.includes(player)) {
    throw new DomainError("DUPLICATE_PLAYER");
  }
  event.attendees.push(player);
}

function removeAttendee(event, player) {
  const index = event.attendees.indexOf(player);
  if (index < 0) {
    throw new DomainError("MISSING_ATTENDEE");
  }
  event.attendees.splice(index, 1);
}

function validatePlan(event, game) {
  if (event.attendees.length === 0) {
    throw new DomainError("PLAYER_RANGE");
  }
  const players = event.attendees.length;
  if (players < game.minPlayers || players > game.maxPlayers) {
    throw new DomainError("PLAYER_RANGE");
  }
  if (game.minutes > event.duration) {
    throw new DomainError("DURATION");
  }
  if (event.plans.some((plan) => plan.gameId === game.id)) {
    throw new DomainError("GAME_PLANNED");
  }
  return players;
}

module.exports = {
  DomainError,
  addAttendee,
  makeEvent,
  makeGame,
  removeAttendee,
  validatePlan,
};
