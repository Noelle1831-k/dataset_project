const fs = require("fs");
const { buildStats } = require("./analytics");
const { History } = require("./history");
const { createBook, createNote, deleteNote, toggleMark, updateNote } = require("./mutations");
const { parseLine, parseInteger, validKey } = require("./parser");
const { findNotes, renderNotes } = require("./query");
const { topNotes } = require("./ranking");
const { newStore } = require("./store");

function run() {
  let store = newStore();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const { command, args } = parseLine(raw);
    if (command === "") {
      continue;
    }
    if (command === "QUIT") {
      break;
    }
    let result;
    if (command === "NEW") {
      history.push(store);
      result = createBook(store, args);
    } else if (command === "ADD") {
      history.push(store);
      result = createNote(store, args);
    } else if (command === "UPD") {
      history.push(store);
      result = updateNote(store, args);
    } else if (command === "DEL") {
      history.push(store);
      result = deleteNote(store, args);
    } else if (command === "MARK") {
      history.push(store);
      result = toggleMark(store, args);
    } else if (command === "FIND") {
      result = args.length !== 1 || !validKey(args[0]) ? "ERR BAD_ARGS" : renderNotes(findNotes(store, args[0]));
    } else if (command === "TOP") {
      const value = args.length === 1 ? parseInteger(args[0]) : null;
      if (value === null) {
        result = "ERR BAD_INT";
      } else if (value < 1) {
        result = "ERR RANGE";
      } else {
        result = renderNotes(topNotes(store, value));
      }
    } else if (command === "STATS") {
      result = args.length === 0 ? buildStats(store) : "ERR BAD_ARGS";
    } else if (command === "UNDO") {
      [store, result] = history.undo(store);
    } else {
      result = "ERR BAD_CMD";
    }
    if (["NEW", "ADD", "UPD", "DEL", "MARK"].includes(command) && result.startsWith("ERR ")) {
      history.discard();
    }
    process.stdout.write(result + "\n");
  }
}

run();
