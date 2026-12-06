const { MAX_ACTIONS } = require("./store");

class History {
  constructor() {
    this.records = [];
  }

  clear() {
    this.records = [];
  }

  push(action) {
    if (this.records.length >= MAX_ACTIONS) {
      this.records.shift();
    }
    this.records.push(action);
  }

  recordAdd(eventId) {
    this.push({ kind: "ADD", eventId });
  }

  recordRegister(eventId, teamId, players) {
    this.push({ kind: "REGISTER", eventId, teamId, players });
  }

  recordAssign(eventId) {
    this.push({ kind: "ASSIGN", eventId });
  }

  recordResult(eventId) {
    this.push({ kind: "RESULT", eventId });
  }

  recordRemove(snapshot) {
    this.push({ kind: "REMOVE", snapshot });
  }

  undo(state) {
    if (this.records.length === 0) {
      return false;
    }
    const action = this.records.pop();
    if (action.kind === "ADD") {
      state.remove(action.eventId);
      return true;
    }
    if (action.kind === "REMOVE") {
      return state.restore(action.snapshot);
    }
    const event = state.get(action.eventId);
    if (event === null) {
      return false;
    }
    if (action.kind === "REGISTER") {
      return state.removeTeam(event, action.teamId, action.players);
    }
    if (action.kind === "ASSIGN") {
      event.referee = "";
      return true;
    }
    if (action.kind === "RESULT") {
      event.played = 0;
      event.homeScore = 0;
      event.awayScore = 0;
      return true;
    }
    return false;
  }
}

module.exports = { History };
