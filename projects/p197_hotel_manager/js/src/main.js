"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Hotel } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle(hotel, history, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    return [mutations.doInit(hotel, history, tokens)];
  }
  if (command === "ADDROOM") {
    return [mutations.doAddroom(hotel, history, tokens)];
  }
  if (command === "BOOK") {
    return [mutations.doBook(hotel, history, tokens)];
  }
  if (command === "CHECKIN") {
    return [mutations.doCheckin(hotel, history, tokens)];
  }
  if (command === "CHECKOUT") {
    return [mutations.doCheckout(hotel, history, tokens)];
  }
  if (command === "PRICE") {
    return [mutations.doPrice(hotel, history, tokens)];
  }
  if (command === "STAFF") {
    return [mutations.doStaff(hotel, history, tokens)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const label = history.undo(hotel);
    if (label === null) {
      return ["ERR UNDO"];
    }
    return ["OK undo " + label];
  }
  if (command === "QUERY") {
    return query.doQuery(hotel, tokens);
  }
  if (command === "RANK") {
    return ranking.doRank(hotel, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return analytics.doStats(hotel);
  }
  if (command === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return analytics.doState(hotel, history);
  }
  if (command === "HELP") {
    return ["OK commands INIT ADDROOM BOOK CHECKIN CHECKOUT PRICE STAFF UNDO QUERY RANK STATS STATE"];
  }
  return ["ERR CMD"];
}

function main() {
  const hotel = new Hotel();
  const history = new History();
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = handle(hotel, history, tokens);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { handle, main };
