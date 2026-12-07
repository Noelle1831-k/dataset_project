"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function number(token) {
  return parser.parseInteger(token, -100000000, 100000000);
}

function layerCommand(doodle, args) {
  if (args.length < 2) {
    return ["ERR ARGS"];
  }
  const action = args[0];
  if (action === "ADD") {
    if (args.length !== 3) {
      return ["ERR ARGS"];
    }
    const layerId = number(args[1]);
    if (layerId === null) {
      return ["ERR INT"];
    }
    if (layerId < 1 || layerId > 1000000) {
      return ["ERR RANGE"];
    }
    const error = mutations.addLayer(doodle, layerId, args[2]);
    return error === null ? [] : [`ERR ${error}`];
  }
  if (action === "MOVE" || action === "DROP") {
    const expected = action === "MOVE" ? 3 : 2;
    if (args.length !== expected) {
      return ["ERR ARGS"];
    }
    const layerId = number(args[1]);
    if (layerId === null) {
      return ["ERR INT"];
    }
    let error;
    if (action === "MOVE") {
      const position = number(args[2]);
      if (position === null) {
        return ["ERR INT"];
      }
      error = mutations.moveLayer(doodle, layerId, position);
    } else {
      error = mutations.dropLayer(doodle, layerId);
    }
    return error === null ? [] : [`ERR ${error}`];
  }
  return ["ERR CMD"];
}

function drawCommand(doodle, args) {
  if (args.length !== 9) {
    return ["ERR ARGS"];
  }
  const values = [];
  for (let index = 0; index < 8; index += 1) {
    values.push(number(args[index]));
  }
  if (values.some((value) => value === null)) {
    return ["ERR INT"];
  }
  const [strokeId, layerId, x1, y1, x2, y2, width, opacity] = values;
  const color = parser.parseColor(args[8]);
  if (color === null) {
    return ["ERR COLOR"];
  }
  if (width < 1 || width > 64 || opacity < 0 || opacity > 10000) {
    return ["ERR RANGE"];
  }
  const error = mutations.drawStroke(
    doodle, strokeId, layerId, x1, y1, x2, y2, width, opacity, color);
  return error === null ? [] : [`ERR ${error}`];
}

function queryCommand(doodle, args) {
  if (args.length === 0) {
    return ["ERR ARGS"];
  }
  const kind = args[0];
  if (kind === "LIST" && args.length === 1) {
    return query.listView(doodle);
  }
  if (kind === "STATS" && args.length === 1) {
    return analytics.statsView(doodle);
  }
  if (kind === "GET" || kind === "LAYER" || kind === "TOP" || kind === "HIST") {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    const value = number(args[1]);
    if (value === null) {
      return ["ERR INT"];
    }
    if (kind === "GET") {
      return query.getStroke(doodle, value);
    }
    if (kind === "LAYER") {
      return query.layerView(doodle, value);
    }
    if (kind === "TOP") {
      if (value < 1 || value > 1000) {
        return ["ERR RANGE"];
      }
      return ranking.rankView(doodle, value);
    }
    if (value < 1 || value > 32) {
      return ["ERR RANGE"];
    }
    return analytics.histogramView(doodle, value);
  }
  return ["ERR CMD"];
}

function dispatch(doodle, parts) {
  const command = parts[0];
  const args = parts.slice(1);
  if (command === "SETUP") {
    if (args.length !== 2) {
      return [doodle, ["ERR ARGS"]];
    }
    const width = number(args[0]);
    const height = number(args[1]);
    if (width === null || height === null) {
      return [doodle, ["ERR INT"]];
    }
    if (width < 1 || width > 10000 || height < 1 || height > 10000) {
      return [doodle, ["ERR RANGE"]];
    }
    return [new store.Doodle(width, height), []];
  }
  if (command === "LAYER") {
    return [doodle, layerCommand(doodle, args)];
  }
  if (command === "DRAW") {
    return [doodle, drawCommand(doodle, args)];
  }
  if (command === "ERASE") {
    if (args.length !== 1) {
      return [doodle, ["ERR ARGS"]];
    }
    const strokeId = number(args[0]);
    if (strokeId === null) {
      return [doodle, ["ERR INT"]];
    }
    const error = mutations.eraseStroke(doodle, strokeId);
    return [doodle, error === null ? [] : [`ERR ${error}`]];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return [doodle, ["ERR ARGS"]];
    }
    const error = history.undo(doodle);
    return [doodle, error === null ? [] : [`ERR ${error}`]];
  }
  if (command === "QUERY") {
    return [doodle, queryCommand(doodle, args)];
  }
  return [doodle, ["ERR CMD"]];
}

function main() {
  let doodle = new store.Doodle(0, 0);
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const parts = line.split(/\s+/);
    if (parts[0] === "QUIT") {
      break;
    }
    const result = dispatch(doodle, parts);
    doodle = result[0];
    for (const output of result[1]) {
      console.log(output);
    }
  }
}

main();
