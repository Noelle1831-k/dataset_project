const fs = require("fs");
const { tokenize } = require("./parser");
const { new_engine } = require("./store");
const { cmd_init, cmd_add, cmd_track, cmd_photo, cmd_remove } = require("./mutations");
const { cmd_undo } = require("./history");
const { cmd_query } = require("./query");

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    return cmd_init(engine, tokens);
  }
  if (command === "ADD") {
    return cmd_add(engine, tokens);
  }
  if (command === "TRACK") {
    return cmd_track(engine, tokens);
  }
  if (command === "PHOTO") {
    return cmd_photo(engine, tokens);
  }
  if (command === "REMOVE") {
    return cmd_remove(engine, tokens);
  }
  if (command === "UNDO") {
    return cmd_undo(engine, tokens);
  }
  if (command === "QUERY") {
    return cmd_query(engine, tokens);
  }
  return "ERR UNKNOWN";
}

function run() {
  const engine = new_engine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(engine, tokens);
    if (result) {
      console.log(result);
    }
  }
}

run();
