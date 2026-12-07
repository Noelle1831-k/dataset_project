const fs = require("fs");
const { stats } = require("./analytics");
const { createHistory, undo } = require("./history");
const { addRoute, deleteRoute, updateRoute } = require("./mutations");
const { parseIntToken, tokenize, validMode, validName } = require("./parser");
const { render, select } = require("./query");
const { optionLine, top } = require("./ranking");
const { createStore } = require("./store");

function handleAdd(store, history, parts) {
  if (parts.length !== 9) {
    return ["ERR SYNTAX"];
  }
  const routeId = parts[1];
  const origin = parts[2];
  const destination = parts[3];
  const mode = parts[4];
  if (!validName(routeId)) {
    return ["ERR BAD_ID"];
  }
  if (!validName(origin) || !validName(destination)) {
    return ["ERR BAD_NAME"];
  }
  if (!validMode(mode)) {
    return ["ERR BAD_MODE"];
  }
  const distance = parseIntToken(parts[5], 1, 10000);
  const duration = parseIntToken(parts[6], 1, 10000);
  const cost = parseIntToken(parts[7], 0, 1000000);
  const traffic = parseIntToken(parts[8], 0, 100);
  if (!distance.ok || !duration.ok || !cost.ok || !traffic.ok) {
    return ["ERR BAD_INT"];
  }
  const route = {
    id: routeId,
    origin,
    destination,
    mode,
    distance: distance.value,
    duration: duration.value,
    cost: cost.value,
    traffic: traffic.value,
  };
  const result = addRoute(store, history, route);
  if (result === "OK") {
    return ["OK ADD " + routeId];
  }
  return [result];
}

function handleUpdate(store, history, parts) {
  if (parts.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const duration = parseIntToken(parts[2], 1, 10000);
  const cost = parseIntToken(parts[3], 0, 1000000);
  const traffic = parseIntToken(parts[4], 0, 100);
  if (!duration.ok || !cost.ok || !traffic.ok) {
    return ["ERR BAD_INT"];
  }
  const result = updateRoute(store, history, parts[1], duration.value, cost.value, traffic.value);
  if (result === "OK") {
    return ["OK UPDATE " + parts[1]];
  }
  return [result];
}

function handleDel(store, history, parts) {
  if (parts.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const result = deleteRoute(store, history, parts[1]);
  if (result === "OK") {
    return ["OK DEL " + parts[1]];
  }
  return [result];
}

function handleQuery(store, parts) {
  if (parts.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const maxCost = parseIntToken(parts[3], 0, 2000000000);
  if (!maxCost.ok) {
    return ["ERR BAD_INT"];
  }
  const found = select(store, parts[1], parts[2], maxCost.value);
  const lines = ["ROUTES " + String(found.length)];
  for (let i = 0; i < found.length; i += 1) {
    lines.push(render(found[i]));
  }
  return lines;
}

function handleSchedule(store, parts) {
  if (parts.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const maxCost = parseIntToken(parts[3], 0, 2000000000);
  const limit = parseIntToken(parts[4], 1, 20);
  if (!maxCost.ok || !limit.ok) {
    return ["ERR BAD_INT"];
  }
  const chosen = top(store, parts[1], parts[2], maxCost.value, limit.value);
  const lines = ["SCHEDULE " + String(chosen.length)];
  for (let i = 0; i < chosen.length; i += 1) {
    lines.push(optionLine(i + 1, chosen[i]));
  }
  return lines;
}

function processLine(store, history, line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return [];
  }
  const command = parts[0];
  if (command === "ADD") {
    return handleAdd(store, history, parts);
  }
  if (command === "UPDATE") {
    return handleUpdate(store, history, parts);
  }
  if (command === "DEL") {
    return handleDel(store, history, parts);
  }
  if (command === "QUERY") {
    return handleQuery(store, parts);
  }
  if (command === "SCHEDULE") {
    return handleSchedule(store, parts);
  }
  if (command === "UNDO") {
    if (parts.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [undo(history, store)];
  }
  if (command === "STATS") {
    if (parts.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const scope = parts[1];
    if (scope !== "ALL" && !validMode(scope)) {
      return ["ERR BAD_MODE"];
    }
    return stats(store, scope);
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = createStore();
  const history = createHistory();
  const output = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parts = tokenize(lines[i]);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      break;
    }
    const produced = processLine(store, history, lines[i]);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  if (output.length > 0) {
    console.log(output.join("\n"));
  }
}

main();

module.exports = { processLine, main };
