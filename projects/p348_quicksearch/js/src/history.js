"use strict";

const parser = require("./parser");
const store = require("./store");

function record(state, action) {
  if (!Array.isArray(state.history)) {
    state.history = [];
  }
  state.history.push(action);
}

function depth(state) {
  return state.history.length;
}

function undo(state, count) {
  let done = 0;
  const stack = state.history;
  while (done < count && stack.length > 0) {
    const action = stack.pop();
    if (action.kind === "ADD") {
      const index = store.findIndex(state, action.bookId);
      if (index >= 0) {
        store.removeIndex(state, index);
      }
    } else if (action.kind === "UPDATE") {
      const index = store.findIndex(state, action.book.id);
      if (index >= 0) {
        state.books[index] = { ...action.book };
      }
    } else if (action.kind === "DEL") {
      store.addBook(state, { ...action.book });
      if (action.wasRead) {
        store.addReading(state, action.book.id);
      }
    } else if (action.kind === "READ") {
      store.removeReading(state, action.bookId);
    } else if (action.kind === "DROP") {
      store.addReading(state, action.bookId);
    }
    done += 1;
  }
  return done;
}

function undoCommand(state, tokens, out) {
  if (tokens.length !== 1 && tokens.length !== 2) {
    out.push("ERR ARGS");
    return;
  }
  let count = 1;
  if (tokens.length === 2) {
    count = parser.parseInteger(tokens[1]);
    if (count === null) {
      out.push("ERR INT");
      return;
    }
    if (count < 1 || count > 100) {
      out.push("ERR RANGE");
      return;
    }
  }
  if (depth(state) === 0) {
    out.push("ERR NO_UNDO");
    return;
  }
  const done = undo(state, count);
  out.push("OK UNDO " + done);
}

module.exports = { record, depth, undo, undoCommand };
