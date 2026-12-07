"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeMod = require("./store");
const { History } = require("./history");

function dispatch(store, hist, tokens) {
  const cmd = parser.upper(tokens[0]);
  const argc = tokens.length;
  if (cmd === "LOAD") {
    if (argc !== 2) {
      return "ERR SYNTAX";
    }
    return mutations.mutLoad(store, hist, tokens[1]);
  }
  if (cmd === "ADD") {
    if (argc !== 5) {
      return "ERR SYNTAX";
    }
    return mutations.mutAdd(store, hist, tokens[1], tokens[2], tokens[3], tokens[4]);
  }
  if (cmd === "SET") {
    if (argc !== 4) {
      return "ERR SYNTAX";
    }
    return mutations.mutSet(store, hist, tokens[1], tokens[2], tokens[3]);
  }
  if (cmd === "DEL") {
    if (argc !== 2) {
      return "ERR SYNTAX";
    }
    return mutations.mutDel(store, hist, tokens[1]);
  }
  if (cmd === "COPY") {
    if (argc !== 3) {
      return "ERR SYNTAX";
    }
    return mutations.mutCopy(store, hist, tokens[1], tokens[2]);
  }
  if (cmd === "UNDO") {
    if (argc !== 1) {
      return "ERR SYNTAX";
    }
    return hist.undo(store);
  }
  if (cmd === "LIST") {
    if (argc !== 1 && argc !== 3) {
      return "ERR SYNTAX";
    }
    const picked = argc === 1 ? query.select(store, null, null) : query.select(store, tokens[1], tokens[2]);
    if (picked.code !== null) {
      return "ERR " + picked.code;
    }
    return query.render(store, picked.rows);
  }
  if (cmd === "RANK") {
    if (argc !== 1 && argc !== 2) {
      return "ERR SYNTAX";
    }
    let k = 3;
    if (argc === 2) {
      k = parser.parseInteger(tokens[1]);
      if (k === null) {
        return "ERR SYNTAX";
      }
      if (k <= 0 || k > 1000) {
        return "ERR RANGE";
      }
    }
    const ranked = ranking.rank(store, k);
    const lines = ["TOPK " + ranked.length];
    for (let i = 0; i < ranked.length; i += 1) {
      lines.push("RK " + ranked[i][0] + " " + ranked[i][1] + " " + ranked[i][2]);
    }
    return lines.join("\n");
  }
  if (cmd === "STATS") {
    if (argc !== 1) {
      return "ERR SYNTAX";
    }
    return analytics.stats(store);
  }
  return "ERR UNKNOWN_CMD";
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  const store = new storeMod.Store();
  const hist = new History();
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.upper(tokens[0]) === "QUIT") {
      break;
    }
    process.stdout.write(dispatch(store, hist, tokens) + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, main };
