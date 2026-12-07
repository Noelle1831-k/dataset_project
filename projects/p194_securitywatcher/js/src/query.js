"use strict";

const { validKind } = require("./parser");

const STATUS_WORDS = ["OPEN", "QUARANTINED", "REMOVED", "ALL"];

function list(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARGS"];
  }
  const status = args[0].toUpperCase();
  if (STATUS_WORDS.indexOf(status) < 0) {
    return ["ERR BAD_STATUS"];
  }
  let kind = null;
  if (args.length === 2) {
    if (!validKind(args[1])) {
      return ["ERR BAD_KIND"];
    }
    kind = args[1];
  }
  let rows = store.select(status === "ALL" ? "ALL" : status.toLowerCase());
  if (kind !== null) {
    rows = rows.filter((item) => item.kind === kind);
  }
  rows.sort((a, b) => {
    if (a.risk !== b.risk) {
      return b.risk - a.risk;
    }
    return a.id < b.id ? -1 : (a.id > b.id ? 1 : 0);
  });
  const lines = ["OK LIST " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const item = rows[i];
    lines.push(item.id + " " + item.kind + " " + item.risk + " " +
      item.obs + " " + item.status + " " + item.name);
  }
  return lines;
}

module.exports = { list, STATUS_WORDS };
