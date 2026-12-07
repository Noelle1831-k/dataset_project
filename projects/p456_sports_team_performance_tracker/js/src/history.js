"use strict";

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.records = [];
  }

  record(entry) {
    if (this.records.length >= MAX_HISTORY) {
      this.records.shift();
    }
    this.records.push(entry);
  }

  undo(st) {
    if (this.records.length === 0) {
      return "ERR NOTHING";
    }
    const entry = this.records.pop();
    if (entry.kind === "team") {
      st.removeTeam(entry.tid);
    } else if (entry.kind === "game") {
      st.removeGame(entry.gid);
    } else if (entry.kind === "update") {
      const game = st.findGame(entry.gid);
      if (game !== null) {
        game.goals = entry.goals;
        game.assists = entry.assists;
        game.shots = entry.shots;
        game.poss = entry.poss;
      }
    } else if (entry.kind === "del") {
      if (st.findGame(entry.gid) === null) {
        st.addGame(entry.gid, entry.tid, entry.goals, entry.assists, entry.shots, entry.poss);
      }
    }
    return "OK UNDO " + this.records.length;
  }
}

module.exports = { History, MAX_HISTORY };
