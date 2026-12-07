"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");
const analytics = require("./analytics");

function formatItem(record) {
  return "ITEM " + record.id + " " + record.type +
    " sets=" + record.sets + " reps=" + record.reps +
    " load=" + record.load + " dur=" + record.duration +
    " sessions=" + record.sessions +
    " score=" + ranking.recordScore(record);
}

function filteredRecords(state, kind) {
  const records = store.sortedRecords(state);
  if (kind === null) {
    return records;
  }
  const selected = [];
  for (let index = 0; index < records.length; index += 1) {
    if (records[index].type === kind) {
      selected.push(records[index]);
    }
  }
  return selected;
}

function renderList(state, args) {
  const kind = args.length > 0 ? args[0] : null;
  const records = filteredRecords(state, kind);
  const lines = ["LIST " + records.length];
  for (let index = 0; index < records.length; index += 1) {
    lines.push(formatItem(records[index]));
  }
  return lines;
}

function renderTop(state, token) {
  const limit = parser.inRange(token, 1, 1000);
  if (limit === null) {
    return ["ERR BAD_ARG"];
  }
  const selected = ranking.topRecords(state, limit);
  const lines = ["RANK " + selected.length];
  for (let index = 0; index < selected.length; index += 1) {
    lines.push("R " + (index + 1) + " " + selected[index].id +
      " " + ranking.recordScore(selected[index]));
  }
  return lines;
}

function execute(state, tokens) {
  if (!state.ready) {
    return ["ERR NO_INIT"];
  }
  const result = parser.parseQueryMode(tokens);
  if (result.error === "BAD_TYPE") {
    return ["ERR BAD_TYPE"];
  }
  if (result.error === "BAD_QUERY") {
    return ["ERR BAD_QUERY"];
  }
  if (result.error === "SYNTAX") {
    return ["ERR SYNTAX"];
  }
  if (result.mode === "LIST") {
    return renderList(state, result.args);
  }
  if (result.mode === "TOP") {
    return renderTop(state, tokens[2]);
  }
  if (result.mode === "STATS") {
    return [analytics.formatStats(state)];
  }
  return analytics.formatTips(state);
}

module.exports = {
  formatItem, filteredRecords, renderList, renderTop, execute,
};
