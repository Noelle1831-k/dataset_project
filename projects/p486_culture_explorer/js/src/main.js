"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, hist, argv) {
  const cmd = argv[0];
  const rest = argv.slice(1);
  if (cmd === "ADD") {
    return mutations.add(st, hist, rest);
  }
  if (cmd === "UPDATE") {
    return mutations.update(st, hist, rest);
  }
  if (cmd === "DEL") {
    return mutations.remove(st, hist, rest);
  }
  if (cmd === "UNDO") {
    if (rest.length !== 0) {
      return ["ERR ARGC"];
    }
    return hist.undo(st);
  }
  if (cmd === "LIST") {
    if (rest.length !== 2) {
      return ["ERR ARGC"];
    }
    const medium = rest[0];
    const culture = rest[1];
    if (!parser.isStar(medium) && !parser.isMedium(medium)) {
      return ["ERR MEDIUM"];
    }
    if (!parser.isStar(culture) && !parser.isWord(culture, 32)) {
      return ["ERR CULTURE"];
    }
    return query.render(query.listItems(st, medium, culture));
  }
  if (cmd === "RANK") {
    if (rest.length !== 2) {
      return ["ERR ARGC"];
    }
    const medium = rest[0];
    if (!parser.isStar(medium) && !parser.isMedium(medium)) {
      return ["ERR MEDIUM"];
    }
    const k = parser.parseInteger(rest[1]);
    if (!k.ok || k.value < 1 || k.value > 1000) {
      return ["ERR K"];
    }
    return ranking.render(ranking.topK(st, medium, k.value));
  }
  if (cmd === "STATS") {
    if (rest.length !== 0) {
      return ["ERR ARGC"];
    }
    return analytics.summarize(st);
  }
  return ["ERR CMD"];
}

function run(text) {
  const st = new store.Store();
  const hist = new history.History();
  const out = [];
  const rows = text.split(/\r?\n/);
  for (const line of rows) {
    const argv = parser.tokenize(line);
    if (argv.length === 0) {
      continue;
    }
    const cmd = argv[0];
    if (cmd === "QUIT" || cmd === "EOF") {
      if (argv.length > 1) {
        out.push("ERR ARGC");
        continue;
      }
      break;
    }
    const lines = dispatch(st, hist, argv);
    for (const rendered of lines) {
      out.push(rendered);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

run(fs.readFileSync(0, "utf8"));
