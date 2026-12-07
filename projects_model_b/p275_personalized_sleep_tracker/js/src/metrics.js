"use strict";
const { ProtocolError, requireKeys, decodeUser } = require("./lexer");
const { durationMinutes, scoreFor, adviceFor } = require("./domain");
function percentile(sortedValues, percent) {
  return sortedValues[Math.floor(((sortedValues.length - 1) * percent) / 100)];
}
function summarize(registry) {
  const scores = registry.listUsers().map(scoreFor).sort((left, right) => left - right);
  if (scores.length === 0) throw new ProtocolError("ERR EMPTY");
  const total = scores.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / scores.length);
  const middle = Math.floor(scores.length / 2);
  const median = scores.length % 2 === 1 ? scores[middle] :
    Math.floor((scores[middle - 1] + scores[middle]) / 2);
  const outliers = scores.filter((value) => Math.abs(value - mean) >= 20).length;
  return { users: scores.length, total, mean, median, p90: percentile(scores, 90), outliers };
}
function renderUser(registry, uid) {
  const user = registry.getUser(uid);
  if (user === null) throw new ProtocolError("ERR NOT_FOUND");
  return `REPORT user=${uid} score=${scoreFor(user)} ` +
    `duration=${durationMinutes(user.bed, user.wake)} quality=${user.quality} advice=${adviceFor(user)}`;
}
function handleReport(registry, pairs) {
  requireKeys(pairs, [], ["user", "scope"]);
  if (pairs.user !== undefined) {
    if (pairs.scope !== undefined || Object.keys(pairs).length !== 1) throw new ProtocolError("ERR SYNTAX");
    return [renderUser(registry, decodeUser(pairs.user))];
  }
  if (pairs.scope !== "all") throw new ProtocolError("ERR SYNTAX");
  const stats = summarize(registry);
  return [`REPORT users=${stats.users} logs=${registry.totalLogs()} mean=${stats.mean} ` +
    `median=${stats.median} p90=${stats.p90} outliers=${stats.outliers}`];
}
module.exports = { percentile, summarize, renderUser, handleReport };
