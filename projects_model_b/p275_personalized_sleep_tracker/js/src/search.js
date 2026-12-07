"use strict";
const { ProtocolError, requireKeys, decodeUser, rangeInt } = require("./lexer");
const { encodeHhmm, durationMinutes, scoreFor, adviceFor } = require("./domain");
function textOrder(left, right) {
  if (left < right) return -1;
  return left > right ? 1 : 0;
}
function rankedUsers(users, sortKey, descending) {
  const extract = {
    score: scoreFor,
    quality: (user) => user.quality,
    duration: (user) => durationMinutes(user.bed, user.wake)
  };
  const copy = users.slice();
  copy.sort((left, right) => {
    if (sortKey === "user") {
      const byId = textOrder(left.uid, right.uid);
      return descending ? -byId : byId;
    }
    let difference = extract[sortKey](left) - extract[sortKey](right);
    if (descending) difference = -difference;
    return difference !== 0 ? difference : textOrder(left.uid, right.uid);
  });
  return copy;
}
function renderUser(registry, uid) {
  const user = registry.getUser(uid);
  if (user === null) throw new ProtocolError("ERR NOT_FOUND");
  const duration = durationMinutes(user.bed, user.wake);
  return `USER user=${uid} bed=${encodeHhmm(user.bed)} wake=${encodeHhmm(user.wake)} ` +
    `goal=${user.goal} logs=${user.logs} score=${scoreFor(user)} duration=${duration} ` +
    `quality=${user.quality} caffeine=${user.caffeine} exercise=${user.exercise} advice=${adviceFor(user)}`;
}
function handleQuery(registry, pairs) {
  requireKeys(pairs, [], ["user", "scope", "sort", "order", "limit", "min_quality", "max_caffeine"]);
  if (pairs.user !== undefined) {
    if (pairs.scope !== undefined || Object.keys(pairs).length !== 1) throw new ProtocolError("ERR SYNTAX");
    return [renderUser(registry, decodeUser(pairs.user))];
  }
  if (pairs.scope !== "all") throw new ProtocolError("ERR SYNTAX");
  const sortKey = pairs.sort === undefined ? "score" : pairs.sort;
  const order = pairs.order === undefined ? "desc" : pairs.order;
  if (!["score", "quality", "duration", "user"].includes(sortKey) || !["asc", "desc"].includes(order)) {
    throw new ProtocolError("ERR FIELD");
  }
  const limit = rangeInt(pairs.limit === undefined ? "10" : pairs.limit, 1, 50);
  const minQuality = rangeInt(pairs.min_quality === undefined ? "0" : pairs.min_quality, 0, 100);
  const maxCaffeine = rangeInt(pairs.max_caffeine === undefined ? "10" : pairs.max_caffeine, 0, 10);
  const selected = registry.listUsers().filter((user) =>
    user.quality >= minQuality && user.caffeine <= maxCaffeine);
  if (selected.length === 0) throw new ProtocolError("ERR EMPTY");
  const ranked = rankedUsers(selected, sortKey, order === "desc").slice(0, limit);
  const lines = [`QUERY count=${ranked.length}`];
  ranked.forEach((user, index) => {
    lines.push(`RANK ${index + 1} user=${user.uid} score=${scoreFor(user)} ` +
      `quality=${user.quality} duration=${durationMinutes(user.bed, user.wake)}`);
  });
  return lines;
}
module.exports = { textOrder, rankedUsers, renderUser, handleQuery };
