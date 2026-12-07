const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function dispatch(state, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  switch (command) {
    case "ADD":
      mutations.cmdAdd(state, args);
      break;
    case "EDIT":
      mutations.cmdEdit(state, args);
      break;
    case "REMOVE":
      mutations.cmdRemove(state, args);
      break;
    case "LINK":
      mutations.cmdLink(state, args);
      break;
    case "FLOW":
      query.cmdFlow(state, args);
      break;
    case "STATS":
      analytics.cmdStats(state, args);
      break;
    case "UNDO": {
      if (args.length !== 0) {
        console.log("ERR SYNTAX");
        break;
      }
      const action = history.undoLast(state);
      if (action === null) {
        console.log("ERR NO_UNDO");
      } else {
        console.log(`UNDO ${action}`);
      }
      break;
    }
    default:
      console.log("ERR UNKNOWN");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = store.makeState();
  const lines = input.split("\n");
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens === null) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    dispatch(state, tokens);
  }
  process.exitCode = 0;
}

main();
