"use strict";
const { ProtocolError, decodeInt, rangeInt } = require("./lexer");
const MIN_GOAL = 240;
const MAX_GOAL = 720;
function decodeHhmm(text) {
  const raw = decodeInt(text);
  if (raw > 2359 || raw % 100 > 59) throw new ProtocolError("ERR RANGE");
  return Math.floor(raw / 100) * 60 + raw % 100;
}
function encodeHhmm(minute) {
  const hh = String(Math.floor(minute / 60)).padStart(2, "0");
  const mm = String(minute % 60).padStart(2, "0");
  return hh + mm;
}
function validateDate(text) {
  const raw = decodeInt(text);
  const month = Math.floor(raw / 100) % 100;
  const day = raw % 100;
  if (raw < 20000101 || raw > 21001231 || month < 1 || month > 12 || day < 1 || day > 31) {
    throw new ProtocolError("ERR RANGE");
  }
  return raw;
}
function durationMinutes(bed, wake) { return (wake - bed + 1440) % 1440; }
function habitScore(caffeine, exercise) {
  return Math.max(0, Math.min(100, 100 - 6 * caffeine + 4 * exercise));
}
function scoreFor(user) {
  const duration = durationMinutes(user.bed, user.wake);
  const durationScore = 100 - Math.min(100, Math.floor(Math.abs(duration - user.goal) / 2));
  const habit = habitScore(user.caffeine, user.exercise);
  return Math.floor((40 * durationScore + 30 * user.quality + 30 * habit) / 100);
}
function adviceFor(user) {
  const duration = durationMinutes(user.bed, user.wake);
  if (Math.abs(duration - user.goal) > 45) return "ADJUST_DURATION";
  if (user.caffeine >= 6) return "REDUCE_CAFFEINE";
  if (user.exercise < 3) return "MORE_EXERCISE";
  return "MAINTAIN";
}
function makeUser(uid, bed, wake, goal) {
  return { uid, bed, wake, goal, quality: 50, caffeine: 0, exercise: 0, logs: 0, lastDate: 0 };
}
function makeLog(uid, date, quality, caffeine, exercise) {
  return { uid, date, quality, caffeine, exercise };
}
module.exports = { MIN_GOAL, MAX_GOAL, decodeHhmm, encodeHhmm, validateDate,
  durationMinutes, habitScore, scoreFor, adviceFor, makeUser, makeLog, rangeInt };
