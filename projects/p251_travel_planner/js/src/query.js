"use strict";

const { parseMode, validName } = require("./parser");

function cmdList(store, args) {
  let field = null;
  let value = null;
  if (args.length === 2) {
    field = args[0];
    value = args[1];
    if (field !== "MODE" && field !== "FROM" && field !== "TO") {
      return ["ERR ARGS"];
    }
    if (field === "MODE") {
      const mode = parseMode(value);
      if (mode === null) {
        return ["ERR SYNTAX"];
      }
      value = mode;
    } else if (!validName(value)) {
      return ["ERR SYNTAX"];
    }
  } else if (args.length !== 0) {
    return ["ERR ARGS"];
  }

  const selected = [];
  const legs = store.allSorted();
  for (let i = 0; i < legs.length; i += 1) {
    const leg = legs[i];
    if (field === "MODE" && leg.mode !== value) {
      continue;
    }
    if (field === "FROM" && leg.src !== value) {
      continue;
    }
    if (field === "TO" && leg.dst !== value) {
      continue;
    }
    selected.push(leg);
  }

  const lines = ["OK " + selected.length];
  for (let i = 0; i < selected.length; i += 1) {
    const leg = selected[i];
    lines.push([
      leg.id, leg.src, leg.dst, leg.mode,
      String(leg.dist), String(leg.cost), String(leg.mins), String(leg.traffic)
    ].join(" "));
  }
  return lines;
}

module.exports = { cmdList };
