"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const UPDATE_KEYS = new Set(["bpm", "duration", "style", "color", "zoom"]);

function decodeFields(tokens) {
  const pairs = lexer.parseAssignments(tokens);
  if (pairs.length === 0) throw new lexer.DecodeError("ARG");
  const assigned = {};
  for (const pair of pairs) {
    if (!UPDATE_KEYS.has(pair.key)) throw new lexer.DecodeError("ARG");
    assigned[pair.key] = pair.value;
  }
  return assigned;
}

function createOperations(repository, journal) {
  function register(args) {
    if (args.length < 1 || !lexer.validId(args[0])) return "ERR ARG";
    if (repository.get(args[0]) !== undefined) return "ERR DUPLICATE";
    try {
      const assigned = decodeFields(args.slice(1));
      if (!["bpm", "duration", "style", "color"].every(
        (key) => Object.prototype.hasOwnProperty.call(assigned, key))) {
        throw new lexer.DecodeError("ARG");
      }
      const bpm = lexer.parseInteger(assigned.bpm, 40, 240);
      const duration = lexer.parseInteger(assigned.duration, 1000, 600000);
      const zoom = lexer.parseInteger(assigned.zoom || "100", 50, 200);
      const track = domain.makeTrack(args[0], bpm, duration, assigned.style,
        assigned.color, zoom);
      journal.capture(repository);
      repository.add(track);
      return "OK REGISTER id=" + track.trackId;
    } catch (error) {
      return "ERR " + error.message;
    }
  }

  function update(args) {
    if (args.length < 2 || !lexer.validId(args[0])) return "ERR ARG";
    const current = repository.get(args[0]);
    if (current === undefined) return "ERR NOT_FOUND";
    try {
      const assigned = decodeFields(args.slice(1));
      const bpm = Object.prototype.hasOwnProperty.call(assigned, "bpm") ?
        lexer.parseInteger(assigned.bpm, 40, 240) : current.bpm;
      const duration = Object.prototype.hasOwnProperty.call(assigned, "duration") ?
        lexer.parseInteger(assigned.duration, 1000, 600000) : current.duration;
      const zoom = Object.prototype.hasOwnProperty.call(assigned, "zoom") ?
        lexer.parseInteger(assigned.zoom, 50, 200) : current.zoom;
      const style = Object.prototype.hasOwnProperty.call(assigned, "style") ?
        assigned.style : current.style;
      const color = Object.prototype.hasOwnProperty.call(assigned, "color") ?
        assigned.color : current.color;
      if (!domain.STYLES.includes(style) || !domain.COLORS.includes(color)) {
        throw new lexer.DecodeError("ARG");
      }
      const updated = domain.makeTrack(current.trackId, bpm, duration,
        style, color, zoom);
      journal.capture(repository);
      repository.put(updated);
      return "OK UPDATE id=" + args[0] + " changes=" +
        Object.keys(assigned).length;
    } catch (error) {
      return "ERR " + error.message;
    }
  }

  function remove(args) {
    if (args.length !== 1 || !lexer.validId(args[0])) return "ERR ARG";
    if (repository.get(args[0]) === undefined) return "ERR NOT_FOUND";
    journal.capture(repository);
    repository.remove(args[0]);
    return "OK REMOVE id=" + args[0];
  }

  function rollback(args) {
    if (args.length !== 1) return "ERR ARG";
    let steps;
    try {
      steps = lexer.parseInteger(args[0], 1, 100000);
    } catch (error) {
      return "ERR " + error.message;
    }
    const remaining = journal.rollback(steps, repository);
    if (remaining === null) return "ERR ROLLBACK_DEPTH";
    return "OK ROLLBACK steps=" + steps + " remaining=" + remaining;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
