"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function selectItems(items, state, agent) {
  const picked = [];
  for (const item of items) {
    if (state !== "ALL" && item.state !== state) {
      continue;
    }
    if (agent !== null && item.agent !== agent) {
      continue;
    }
    picked.push(item);
  }
  return picked;
}

function formatDetail(item) {
  return [
    "T",
    item.tid,
    String(item.priority),
    item.state,
    item.agent,
    String(item.minutes),
    String(item.escalated),
    String(ranking.score(item)),
    item.subject,
  ].join(" ");
}

function runQuery(state, args) {
  if (args.length < 1 || args.length > 2) {
    return { ok: false, lines: ["ERR SYNTAX"] };
  }
  const wanted = args[0];
  if (wanted !== "ALL" && parser.STATES.indexOf(wanted) < 0) {
    return { ok: false, lines: ["ERR STATE"] };
  }
  let agent = null;
  if (args.length === 2) {
    agent = args[1];
  }
  const picked = selectItems(state.items, wanted, agent);
  const ordered = ranking.sortItems(picked);
  const lines = ["OK QUERY " + ordered.length];
  for (const item of ordered) {
    lines.push(formatDetail(item));
  }
  return { ok: true, lines };
}

module.exports = { selectItems, formatDetail, runQuery };
