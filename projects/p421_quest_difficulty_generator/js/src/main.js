const fs = require("fs");
const { statsReport } = require("./analytics");
const { History } = require("./history");
const { addQuest, updateQuest, deleteQuest } = require("./mutations");
const { tokenize, parseCommand, parseRange } = require("./parser");
const { queryOne, listQuests } = require("./query");
const { rankLines } = require("./ranking");
const { Store } = require("./store");

function undoLast(store, history) {
  const [action, qid, error] = history.undo(store);
  if (error !== null) {
    return [`ERR ${error}`, false];
  }
  return [`OK UNDO ${action} ${qid}`, false];
}

function execute(store, history, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return ["", false];
  }
  const [command, commandError] = parseCommand(tokens);
  if (commandError !== null) {
    return [`ERR ${commandError}`, false];
  }
  const args = tokens.slice(1);
  if (command === "INIT") {
    let capacity = 100;
    if (args.length > 0) {
      const [value, error] = parseRange(args[0], 1, 200);
      if (error !== null) {
        return [`ERR ${error}`, false];
      }
      capacity = value;
    }
    store.reset(capacity);
    history.clear();
    return [`OK INIT ${capacity}`, false];
  }
  let message = null;
  let error = null;
  if (command === "ADD") {
    [message, error] = addQuest(store, history, args);
  } else if (command === "UPDATE") {
    [message, error] = updateQuest(store, history, args);
  } else if (command === "DELETE") {
    [message, error] = deleteQuest(store, history, args);
  } else if (command === "UNDO") {
    return undoLast(store, history);
  } else if (command === "QUERY") {
    [message, error] = queryOne(store, args);
  } else if (command === "LIST") {
    [message, error] = listQuests(store, args);
  } else if (command === "TOP") {
    [message, error] = [null, parseRange(args[0], 1, 200)[1]];
    if (error === null) {
      message = rankLines(store.values(), Number(args[0]));
    }
  } else if (command === "STATS") {
    message = statsReport(store);
  } else {
    return ["OK BYE", true];
  }
  if (error !== null) {
    return [`ERR ${error}`, false];
  }
  return [message, false];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = input.split("\n");
  for (const line of lines) {
    const [output, shouldStop] = execute(store, history, line);
    if (output.length > 0) {
      console.log(output);
    }
    if (shouldStop) {
      break;
    }
  }
  return 0;
}

process.exitCode = run();
