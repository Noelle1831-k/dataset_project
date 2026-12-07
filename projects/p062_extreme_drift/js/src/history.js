const store = require("./store");

function record(session, action) {
  session.history.push(action);
}

function clear(session) {
  session.history.length = 0;
}

function undo(session, steps) {
  let count = steps;
  if (count > session.history.length) {
    count = session.history.length;
  }
  for (let index = 0; index < count; index += 1) {
    const action = session.history.pop();
    if (action.type === "ADD") {
      store.removeCar(session, action.id);
    } else if (action.type === "TUNE") {
      store.putCar(session, action.old);
    } else if (action.type === "DEL") {
      store.restoreCar(session, action.car, action.runs);
    } else if (action.type === "RUN") {
      store.removeRun(session, action.runId);
    }
  }
  return count;
}

module.exports = { record, clear, undo };
