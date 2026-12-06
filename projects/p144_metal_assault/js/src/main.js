"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const MUTATIONS = ["SPAWN", "ENGAGE", "RELOAD", "UPGRADE"];

function handleInit(world, stack, tokens) {
  if (!parser.hasArgs(tokens, 2)) {
    return [world, parser.err("ARGS")];
  }
  const soldiers = parser.argInt(tokens, 1);
  const funds = parser.argInt(tokens, 2);
  if (!soldiers.ok || !funds.ok) {
    return [world, parser.err("ARGS")];
  }
  if (!parser.inRange(soldiers.value, 1, 20) || !parser.inRange(funds.value, 0, 100000)) {
    return [world, parser.err("RANGE")];
  }
  history.clear(stack);
  const fresh = store.makeWorld(soldiers.value, funds.value);
  return [fresh, "OK INIT soldiers=" + soldiers.value + " funds=" + funds.value];
}

function handleMutation(world, stack, tokens) {
  const name = parser.cmdName(tokens);
  history.push(stack, world);
  let out;
  if (name === "SPAWN") {
    out = mutations.spawn(world, tokens);
  } else if (name === "ENGAGE") {
    out = mutations.engage(world, tokens);
  } else if (name === "RELOAD") {
    out = mutations.reload(world, tokens);
  } else {
    out = mutations.upgrade(world, tokens);
  }
  if (out.slice(0, 3) !== "OK ") {
    history.pop(stack);
  }
  return [world, out];
}

function process(world, stack, tokens) {
  const name = parser.cmdName(tokens);
  if (name === "INIT") {
    return handleInit(world, stack, tokens);
  }
  if (!world.inited) {
    return [world, parser.err("NO_INIT")];
  }
  if (name === "UNDO") {
    if (!parser.hasArgs(tokens, 0)) {
      return [world, parser.err("ARGS")];
    }
    return [world, history.undo(world, stack)];
  }
  if (name === "QUERY") {
    return [world, query.dispatch(world, tokens)];
  }
  if (name === "STATS") {
    if (!parser.hasArgs(tokens, 0)) {
      return [world, parser.err("ARGS")];
    }
    return [world, analytics.statsReport(world)];
  }
  if (MUTATIONS.indexOf(name) >= 0) {
    return handleMutation(world, stack, tokens);
  }
  return [world, parser.err("UNKNOWN_CMD")];
}

function main() {
  let world = store.emptyWorld();
  const stack = history.makeHistory();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r\n|\n|\r/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.cmdName(tokens) === "QUIT") {
      break;
    }
    let out;
    const result = process(world, stack, tokens);
    world = result[0];
    out = result[1];
    if (out) {
      console.log(out);
    }
  }
}

main();
