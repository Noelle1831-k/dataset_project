const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addDocument, deleteDocument, updateDocument } = require("./mutations");
const { listDocuments } = require("./query");
const { topDocuments } = require("./ranking");
const { statsDocuments } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return addDocument(store, history, args);
  }
  if (command === "UPDATE") {
    return updateDocument(store, history, args);
  }
  if (command === "DELETE") {
    return deleteDocument(store, history, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return history.undo(store);
  }
  if (command === "LIST") {
    return listDocuments(store, args);
  }
  if (command === "TOP") {
    return topDocuments(store, args);
  }
  if (command === "STATS") {
    return statsDocuments(store, args);
  }
  return "ERR CMD";
}

function emit(result) {
  if (Array.isArray(result)) {
    process.stdout.write(result.join("\n") + "\n");
  } else {
    process.stdout.write(result + "\n");
  }
}

function run(input) {
  const store = new Store();
  const history = new History();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const tokens = tokenize(line);
    let result;
    try {
      result = dispatch(tokens, store, history);
    } catch (error) {
      result = "ERR ARG";
    }
    emit(result);
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

module.exports = { dispatch, run };
