const fs = require("fs");
const { Store } = require("./store");
const { ParseError, parseAdd, parseUpdate, parseDelete, parseRoute, parseRank } = require("./parser");
const { addRoad, updateRoad, deleteRoad } = require("./mutations");
const { shortestPath } = require("./query");
const { rankRoads } = require("./ranking");
const { networkStats } = require("./analytics");
const { undo } = require("./history");

function execute(store, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD_ROAD") {
    const road = parseAdd(args);
    const error = addRoad(store, history, road);
    return error === null ? "OK ADD " + road.id : "ERR " + error;
  }
  if (command === "UPDATE_ROAD") {
    const update = parseUpdate(args);
    const error = updateRoad(store, history, update);
    return error === null ? "OK UPDATE " + update.id : "ERR " + error;
  }
  if (command === "DELETE_ROAD") {
    const roadId = parseDelete(args);
    const error = deleteRoad(store, history, roadId);
    return error === null ? "OK DELETE " + roadId : "ERR " + error;
  }
  if (command === "ROUTE") {
    const request = parseRoute(args);
    const result = shortestPath(store, request.src, request.dst);
    if (result.error !== null) {
      return "ERR " + result.error;
    }
    return "ROUTE " + result.value.cost + " " + result.value.hops + " " +
      result.value.path.join(" ");
  }
  if (command === "RANK") {
    const request = parseRank(args);
    const rows = rankRoads(store, request.limit, request.minQuality, request.maxTraffic);
    const lines = ["RANK " + rows.length];
    for (const row of rows) {
      lines.push(row.position + " " + row.road.id + " " + row.score + " " +
        row.road.distance + " " + row.road.traffic + " " + row.road.quality);
    }
    return lines.join("\n");
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      throw new ParseError("BAD_ARGS");
    }
    const stats = networkStats(store);
    return "STATS roads=" + stats.roads + " nodes=" + stats.nodes +
      " total_distance=" + stats.total + " avg_distance=" + stats.avg +
      " min_distance=" + stats.min + " max_distance=" + stats.max +
      " incidents=" + stats.incidents + " components=" + stats.components;
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      throw new ParseError("BAD_ARGS");
    }
    const action = undo(store, history);
    return action === null ? "ERR EMPTY" : "UNDO " + action.action + " " + action.id;
  }
  return "ERR UNKNOWN";
}

function main() {
  const store = new Store();
  const history = [];
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      output.push(execute(store, history, tokens));
    } catch (error) {
      output.push("ERR " + (error instanceof ParseError ? error.code : "UNKNOWN"));
    }
  }
    if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
