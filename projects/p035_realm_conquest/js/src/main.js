const fs = require("fs");
const { Store } = require("./store");
const { initGame, addRealm, train, move } = require("./mutations");
const { undo } = require("./history");
const { listRealms } = require("./query");
const { rank } = require("./ranking");
const { stats } = require("./analytics");

function dispatch(store, line) {
  const tokens = line.split(/\s+/).filter((token) => token.length > 0);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "INIT") {
    return [initGame(store, args)];
  }
  if (command === "ADD") {
    return [addRealm(store, args)];
  }
  if (command === "TRAIN") {
    return [train(store, args)];
  }
  if (command === "MOVE") {
    return [move(store, args)];
  }
  if (command === "UNDO") {
    return [undo(store, args)];
  }
  if (command === "LIST") {
    return listRealms(store, args);
  }
  if (command === "RANK") {
    return rank(store, args);
  }
  if (command === "STATS") {
    return stats(store, args);
  }
  if (command === "QUIT") {
    return null;
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new Store();
  const lines = text.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    let output;
    try {
      output = dispatch(store, line);
    } catch (error) {
      output = ["ERR INTERNAL"];
    }
    if (output === null) {
      break;
    }
    for (const row of output) {
      process.stdout.write(row + "\n");
    }
  }
  return 0;
}

const source = fs.readFileSync(0, "utf8");
process.exitCode = run(source);
