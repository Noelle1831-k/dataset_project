"use strict";
const { ProtocolError, requireKeys, decodeUser, decodeInt, rangeInt } = require("./lexer");
const { decodeHhmm, encodeHhmm, validateDate, makeUser, makeLog, scoreFor,
  MIN_GOAL, MAX_GOAL } = require("./domain");
function createEngine(registry, journal) { return { registry, journal }; }
function commit(engine) {
  engine.registry.advance();
  engine.journal.capture(engine.registry);
}
function handleRegister(engine, pairs) {
  requireKeys(pairs, ["user", "bed", "wake", "goal"], ["user", "bed", "wake", "goal"]);
  const uid = decodeUser(pairs.user);
  if (engine.registry.getUser(uid) !== null) throw new ProtocolError("ERR EXISTS");
  const bed = decodeHhmm(pairs.bed);
  const wake = decodeHhmm(pairs.wake);
  const goal = rangeInt(pairs.goal, MIN_GOAL, MAX_GOAL);
  engine.registry.addUser(makeUser(uid, bed, wake, goal));
  commit(engine);
  return `OK REGISTER user=${uid}`;
}
function handleLog(engine, pairs) {
  requireKeys(pairs, ["user", "date", "quality", "caffeine", "exercise"],
    ["user", "date", "quality", "caffeine", "exercise"]);
  const uid = decodeUser(pairs.user);
  const user = engine.registry.getUser(uid);
  if (user === null) throw new ProtocolError("ERR NOT_FOUND");
  const date = validateDate(pairs.date);
  const quality = rangeInt(pairs.quality, 0, 100);
  const caffeine = rangeInt(pairs.caffeine, 0, 10);
  const exercise = rangeInt(pairs.exercise, 0, 10);
  engine.registry.addLog(makeLog(uid, date, quality, caffeine, exercise));
  commit(engine);
  return `OK LOG user=${uid} quality=${quality} score=${scoreFor(user)}`;
}
function handleUpdate(engine, pairs) {
  requireKeys(pairs, ["user"], ["user", "bed", "wake", "goal"]);
  const uid = decodeUser(pairs.user);
  const fields = ["bed", "wake", "goal"].filter((name) => pairs[name] !== undefined);
  if (fields.length !== 1) throw new ProtocolError("ERR SYNTAX");
  const user = engine.registry.getUser(uid);
  if (user === null) throw new ProtocolError("ERR NOT_FOUND");
  const field = fields[0];
  const value = field === "goal" ? rangeInt(pairs[field], MIN_GOAL, MAX_GOAL) : decodeHhmm(pairs[field]);
  user[field] = value;
  commit(engine);
  const shown = field === "goal" ? String(value) : encodeHhmm(value);
  return `OK UPDATE user=${uid} ${field}=${shown}`;
}
function handleRemove(engine, pairs) {
  requireKeys(pairs, ["user"], ["user"]);
  const uid = decodeUser(pairs.user);
  if (engine.registry.getUser(uid) === null) throw new ProtocolError("ERR NOT_FOUND");
  engine.registry.removeUser(uid);
  commit(engine);
  return `OK REMOVE user=${uid}`;
}
function handleRollback(engine, pairs) {
  requireKeys(pairs, ["steps"], ["steps"]);
  const steps = decodeInt(pairs.steps);
  if (steps < 1) throw new ProtocolError("ERR ROLLBACK");
  return `OK ROLLBACK version=${engine.journal.rollback(engine.registry, steps)}`;
}
module.exports = { createEngine, handleRegister, handleLog, handleUpdate, handleRemove, handleRollback };
