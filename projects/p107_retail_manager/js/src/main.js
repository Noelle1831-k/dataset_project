"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function err(code) {
  console.log("ERR " + code);
}

function cmdInit(state, hist, tokens) {
  if (tokens.length !== 3) {
    return err("SYNTAX");
  }
  const cash = parser.parseInteger(tokens[1]);
  const capacity = parser.parseInteger(tokens[2]);
  if (!parser.inRange(cash, 0, parser.MAX_CASH)) {
    return err("ARG");
  }
  if (!parser.inRange(capacity, 1, parser.MAX_CAPACITY)) {
    return err("ARG");
  }
  state.reset(cash, capacity);
  hist.clear();
  console.log("OK INIT day=0 cash=" + cash + " capacity=" + capacity);
}

function cmdStock(state, hist, tokens) {
  if (tokens.length !== 4) {
    return err("SYNTAX");
  }
  const qty = parser.parseInteger(tokens[2]);
  const cost = parser.parseInteger(tokens[3]);
  const snap = store.snapshot(state);
  const code = mutations.stock(state, tokens[1], qty, cost);
  if (code !== null) {
    return err(code);
  }
  hist.push(snap);
  const sku = store.findSku(state, tokens[1]);
  console.log("OK STOCK " + sku.id + " qty=" + sku.qty + " cost=" + sku.cost + " cash=" + state.cash);
}

function cmdPrice(state, hist, tokens) {
  if (tokens.length !== 3) {
    return err("SYNTAX");
  }
  const price = parser.parseInteger(tokens[2]);
  const snap = store.snapshot(state);
  const code = mutations.setPrice(state, tokens[1], price);
  if (code !== null) {
    return err(code);
  }
  hist.push(snap);
  console.log("OK PRICE " + tokens[1] + " price=" + price);
}

function cmdStaff(state, hist, tokens) {
  if (tokens.length !== 3) {
    return err("SYNTAX");
  }
  const wage = parser.parseInteger(tokens[2]);
  const snap = store.snapshot(state);
  const code = mutations.staff(state, tokens[1], wage);
  if (code !== null) {
    return err(code);
  }
  hist.push(snap);
  if (wage === 0) {
    console.log("OK FIRE " + tokens[1] + " staff=" + state.staff.size);
  } else {
    console.log("OK STAFF " + tokens[1] + " wage=" + wage);
  }
}

function cmdStep(state, hist, tokens) {
  if (tokens.length !== 2) {
    return err("SYNTAX");
  }
  const days = parser.parseInteger(tokens[1]);
  if (!parser.inRange(days, 1, parser.MAX_DAYS)) {
    return err("ARG");
  }
  if (!state.ready) {
    return err("STATE");
  }
  if (state.cash < 0) {
    return err("BANKRUPT");
  }
  const snap = store.snapshot(state);
  const code = analytics.advance(state, days);
  if (code !== null) {
    return err(code);
  }
  hist.push(snap);
  const net = state.revenue - state.cogs - state.wages;
  console.log(
    "OK STEP days=" + days + " day=" + state.day + " cash=" + state.cash + " revenue=" + state.revenue + " profit=" + net
  );
}

function cmdUndo(state, hist) {
  if (!hist.undo(state)) {
    return err("NO_UNDO");
  }
  console.log("OK UNDO day=" + state.day + " cash=" + state.cash);
}

function cmdReport(state, tokens) {
  if (tokens.length < 2) {
    return err("SYNTAX");
  }
  const mode = tokens[1].toUpperCase();
  if (mode === "STATE") {
    if (tokens.length !== 2) {
      return err("SYNTAX");
    }
    for (const line of query.stateReport(state)) {
      console.log(line);
    }
  } else if (mode === "LIST") {
    if (tokens.length !== 2) {
      return err("SYNTAX");
    }
    for (const line of query.skuList(state)) {
      console.log(line);
    }
  } else if (mode === "QUERY") {
    if (tokens.length !== 3) {
      return err("SYNTAX");
    }
    const line = query.querySku(state, tokens[2]);
    if (line === null) {
      return err("NO_SKU");
    }
    console.log(line);
  } else if (mode === "RANK") {
    if (tokens.length !== 3) {
      return err("SYNTAX");
    }
    const k = parser.parseInteger(tokens[2]);
    if (!parser.inRange(k, 1, parser.MAX_RANK)) {
      return err("ARG");
    }
    for (const line of ranking.rank(state, k)) {
      console.log(line);
    }
  } else if (mode === "STATS") {
    if (tokens.length !== 2) {
      return err("SYNTAX");
    }
    console.log(analytics.stats(state));
  } else {
    err("SYNTAX");
  }
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  const state = new store.GameState();
  const hist = new history.History();
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const verb = tokens[0].toUpperCase();
    if (verb === "QUIT") {
      return 0;
    }
    if (verb === "INIT") {
      cmdInit(state, hist, tokens);
    } else if (!state.ready) {
      err("STATE");
    } else if (verb === "STOCK") {
      cmdStock(state, hist, tokens);
    } else if (verb === "PRICE") {
      cmdPrice(state, hist, tokens);
    } else if (verb === "STAFF") {
      cmdStaff(state, hist, tokens);
    } else if (verb === "STEP") {
      cmdStep(state, hist, tokens);
    } else if (verb === "UNDO") {
      if (tokens.length !== 1) {
        err("SYNTAX");
      } else {
        cmdUndo(state, hist);
      }
    } else if (verb === "REPORT") {
      cmdReport(state, tokens);
    } else {
      err("SYNTAX");
    }
  }
  return 0;
}

run();
