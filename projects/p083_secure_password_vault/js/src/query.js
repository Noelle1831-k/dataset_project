"use strict";

const parser = require("./parser");

function search(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  const needle = tokens[2];
  if (!parser.validVaultName(name)) {
    return ["ERR NAME"];
  }
  const vault = store.findVault(name);
  if (vault === undefined) {
    return ["ERR NOVAULT"];
  }
  if (!parser.validSearch(needle)) {
    return ["ERR ARG"];
  }
  const target = needle === "*" ? "" : needle.toLowerCase();
  const matches = [];
  for (const entry of store.vaultEntries(name)) {
    const site = entry.site.toLowerCase();
    if (target === "" || site.indexOf(target) >= 0) {
      matches.push(entry);
    }
  }
  matches.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.eid - right.eid;
  });
  const lines = ["LIST " + matches.length];
  for (const entry of matches) {
    lines.push("E " + entry.eid + " " + entry.site + " " + entry.score + " " + entry.grade);
  }
  return lines;
}

module.exports = { search };
