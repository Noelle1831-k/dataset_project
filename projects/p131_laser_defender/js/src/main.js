const fs = require("fs");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");

function reportError(code) {
  console.log("ERR " + code);
}

function doInit(tokens) {
  if (tokens.length !== 5) {
    return { err: "ARGS" };
  }
  const values = [];
  for (let index = 1; index < tokens.length; index += 1) {
    const value = parser.parseBounded(tokens[index], -1000, 1000);
    if (value === null) {
      return { err: "SYNTAX" };
    }
    values.push(value);
  }
  if (values[0] < 10 || values[0] > 1000 || values[1] < 10 || values[1] > 1000) {
    return { err: "DOMAIN" };
  }
  if (values[2] < 0 || values[2] > 50 || values[3] < 1 || values[3] > 10) {
    return { err: "DOMAIN" };
  }
  return { state: mutations.initGame(values[0], values[1], values[2], values[3]) };
}

function doSpawn(state, tokens) {
  if (tokens.length !== 7) {
    return "ARGS";
  }
  const kind = parser.parseKind(tokens[1]);
  const entityId = parser.parseId(tokens[2]);
  const xValue = parser.parseCoord(tokens[3]);
  const yValue = parser.parseCoord(tokens[4]);
  const hp = parser.parseBounded(tokens[5], 1, 100);
  const threat = parser.parseBounded(tokens[6], 0, 20);
  if (kind === null || entityId === null || xValue === null || yValue === null) {
    return "SYNTAX";
  }
  if (hp === null || threat === null) {
    return "SYNTAX";
  }
  const code = mutations.spawn(state, kind, entityId, xValue, yValue, hp, threat);
  if (code !== null) {
    return code;
  }
  console.log("OK SPAWN " + entityId + " kind=" + kind + " count=" + state.entities.length);
  return null;
}

function doFire(state, tokens) {
  if (tokens.length !== 3) {
    return "ARGS";
  }
  const entityId = parser.parseId(tokens[1]);
  const power = parser.parseBounded(tokens[2], 1, 5);
  if (entityId === null || power === null) {
    return "SYNTAX";
  }
  const result = mutations.fire(state, entityId, power);
  if (result.err) {
    return result.err;
  }
  console.log("FIRE " + result.id + " damage=" + result.damage +
    " hp=" + result.hp + " killed=" + (result.killed ? "1" : "0") +
    " energy=" + state.ship.energy + " score=" + state.score +
    " tick=" + state.tick);
  return null;
}

function doMove(state, tokens) {
  if (tokens.length !== 3) {
    return "ARGS";
  }
  const dx = parser.parseStep(tokens[1]);
  const dy = parser.parseStep(tokens[2]);
  if (dx === null || dy === null) {
    return "SYNTAX";
  }
  if (dx === 0 && dy === 0) {
    return "ARGS";
  }
  const result = mutations.move(state, dx, dy);
  if (result.err) {
    return result.err;
  }
  const collected = result.collected === null ? "none" : result.collected;
  console.log("MOVE x=" + result.x + " y=" + result.y +
    " hull=" + state.ship.hull + " shield=" + state.ship.shield +
    " energy=" + state.ship.energy + " tick=" + state.tick +
    " collect=" + collected);
  return null;
}

function doShield(state, tokens) {
  if (tokens.length !== 2) {
    return "ARGS";
  }
  const amount = parser.parseBounded(tokens[1], 1, 20);
  if (amount === null) {
    return "SYNTAX";
  }
  const code = mutations.raiseShield(state, amount);
  if (code !== null) {
    return code;
  }
  console.log("SHIELD shield=" + state.ship.shield +
    " energy=" + state.ship.energy + " hull=" + state.ship.hull +
    " tick=" + state.tick);
  return null;
}

function doUndo(state, tokens) {
  if (tokens.length !== 2) {
    return "ARGS";
  }
  const amount = parser.parseBounded(tokens[1], 1, 64);
  if (amount === null) {
    return "SYNTAX";
  }
  const code = history.undo(state, amount);
  if (code !== null) {
    return code;
  }
  console.log("UNDO n=" + amount + " tick=" + state.tick);
  return null;
}

function doQuery(state, tokens) {
  if (tokens.length < 2) {
    return "ARGS";
  }
  const subcommand = tokens[1].toUpperCase();
  let lines;
  if (subcommand === "STATE" && tokens.length === 2) {
    lines = query.queryState(state);
  } else if (subcommand === "LIST" && tokens.length === 2) {
    lines = query.queryList(state);
  } else if (subcommand === "RANK" && tokens.length === 2) {
    lines = query.queryRank(state);
  } else if (subcommand === "STATS" && tokens.length === 2) {
    lines = query.queryStats(state);
  } else if (subcommand === "NEAR" && tokens.length === 5) {
    const xValue = parser.parseCoord(tokens[2]);
    const yValue = parser.parseCoord(tokens[3]);
    const radius = parser.parseBounded(tokens[4], 0, 200);
    if (xValue === null || yValue === null || radius === null) {
      return "SYNTAX";
    }
    lines = query.queryNear(state, xValue, yValue, radius);
  } else {
    return "QUERY";
  }
  for (const line of lines) {
    console.log(line);
  }
  return null;
}

function execute(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    const result = doInit(tokens);
    if (result.err) {
      reportError(result.err);
      return state;
    }
    console.log("OK INIT tick=0 score=0");
    return result.state;
  }
  if (state === null) {
    reportError("NO_INIT");
    return state;
  }
  let code = null;
  if (command === "SPAWN") {
    code = doSpawn(state, tokens);
  } else if (command === "FIRE") {
    code = doFire(state, tokens);
  } else if (command === "MOVE") {
    code = doMove(state, tokens);
  } else if (command === "SHIELD") {
    code = doShield(state, tokens);
  } else if (command === "UNDO") {
    code = doUndo(state, tokens);
  } else if (command === "QUERY") {
    code = doQuery(state, tokens);
  } else {
    code = "UNKNOWN";
  }
  if (code !== null) {
    reportError(code);
  }
  return state;
}

const input = fs.readFileSync(0, "utf8");
const rows = input.split(/\r?\n/);
let state = null;
for (const row of rows) {
  const tokens = parser.tokenize(row);
  if (tokens.length === 0) {
    continue;
  }
  if (tokens[0].toUpperCase() === "QUIT") {
    break;
  }
  try {
    state = execute(state, tokens);
  } catch (error) {
    reportError("INTERNAL");
  }
}
