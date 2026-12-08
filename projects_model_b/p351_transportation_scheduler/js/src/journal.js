"use strict";

const { ProtocolError } = require("./lexer");

function createJournal(capacity = 500) {
  const history = [];

  return {
    record(state) {
      if (history.length >= capacity) {
        history.shift();
      }
      history.push(state.slice());
    },
    depth() {
      return history.length;
    },
    rollback(steps) {
      if (steps < 1 || steps > history.length) {
        throw new ProtocolError("ERR BAD_ROLLBACK");
      }
      let target = [];
      for (let count = 0; count < steps; count += 1) {
        target = history.pop();
      }
      return target;
    },
    clear() {
      history.length = 0;
    },
  };
}

module.exports = { createJournal };
