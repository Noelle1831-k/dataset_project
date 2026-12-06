"use strict";

const { parseInteger, parseOrder, parseSort } = require("./parser");
const { logScore } = require("./ranking");

const SORT_DATE = 0;
const SORT_DUR = 1;
const SORT_QUALITY = 2;
const SORT_SCORE = 3;

function sortValue(user, log, key) {
  if (key === SORT_DATE) {
    return log.date;
  }
  if (key === SORT_DUR) {
    return log.duration();
  }
  if (key === SORT_QUALITY) {
    return log.quality;
  }
  return logScore(user, log);
}

function orderedLogs(user, key, descending) {
  const direction = descending ? -1 : 1;
  const rows = user.logs.slice();
  rows.sort((left, right) => {
    const leftKey = sortValue(user, left, key);
    const rightKey = sortValue(user, right, key);
    if (leftKey < rightKey) {
      return -1 * direction;
    }
    if (leftKey > rightKey) {
      return 1 * direction;
    }
    return left.lid - right.lid;
  });
  return rows;
}

function handleList(world, toks) {
  if (toks.length !== 5) {
    console.log("ERR SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    console.log("ERR NOENT");
    return;
  }
  const key = parseSort(toks[2]);
  const order = parseOrder(toks[3]);
  if (key === null || order === null) {
    console.log("ERR ARGS");
    return;
  }
  const limit = parseInteger(toks[4]);
  if (limit === null) {
    console.log("ERR SYNTAX");
    return;
  }
  if (limit < 1 || limit > 1000) {
    console.log("ERR DOMAIN");
    return;
  }
  const rows = orderedLogs(user, key, order === 1);
  let shown = 0;
  while (shown < rows.length && shown < limit) {
    const log = rows[shown];
    console.log("ROW " + log.lid + " " + log.date + " " + log.duration() + " " +
                log.quality + " " + logScore(user, log));
    shown += 1;
  }
  console.log("END " + shown);
}

module.exports = { sortValue, orderedLogs, handleList };
