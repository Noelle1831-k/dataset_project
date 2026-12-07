const { cloneGrid } = require("./domain");
const { ProtocolError } = require("./lexer");

function createJournal() {
  const history = new Map();
  const events = [];

  function stackFor(ident) {
    if (!history.has(ident)) history.set(ident, []);
    return history.get(ident);
  }

  function record(texture, action) {
    const stack = stackFor(texture.ident);
    stack.push(cloneGrid(texture));
    events.push({ ident: texture.ident, action, depth: stack.length });
  }

  function depth(texture) {
    return stackFor(texture.ident).length;
  }

  function restore(texture, steps) {
    const stack = stackFor(texture.ident);
    if (stack.length === 0) throw new ProtocolError("EMPTY");
    if (steps > stack.length) throw new ProtocolError("RANGE");
    const previous = stack[stack.length - steps];
    stack.splice(stack.length - steps, steps);
    texture.grid = previous.slice();
    texture.revision += 1;
    events.push({ ident: texture.ident, action: "ROLLBACK", depth: stack.length });
    return texture.grid;
  }

  function traceSize() {
    return events.length;
  }

  return { record, depth, restore, traceSize };
}

module.exports = { createJournal };
