"use strict";

const MAX_PLAYERS = 200;
const MAX_SESSIONS = 400;


class Player {
  constructor(pid, sport, skill, start, end) {
    this.pid = pid;
    this.sport = sport;
    this.skill = skill;
    this.start = start;
    this.end = end;
    this.games = 0;
  }

  hasSpan() {
    return this.end > this.start;
  }

  overlap(other) {
    const left = this.start > other.start ? this.start : other.start;
    const right = this.end < other.end ? this.end : other.end;
    if (right <= left) {
      return 0;
    }
    return right - left;
  }

  covers(start, end) {
    if (this.start > start) {
      return false;
    }
    if (end > this.end) {
      return false;
    }
    return true;
  }
}


class Session {
  constructor(sid, first, second, start, end) {
    this.sid = sid;
    this.first = first;
    this.second = second;
    this.start = start;
    this.end = end;
  }

  duration() {
    return this.end - this.start;
  }

  touches(pid) {
    return this.first === pid || this.second === pid;
  }

  clashes(start, end) {
    const left = this.start > start ? this.start : start;
    const right = this.end < end ? this.end : end;
    return left < right;
  }
}


class Store {
  constructor() {
    this.players = [];
    this.sessions = [];
    this.nextSid = 1;
  }

  find(pid) {
    for (let i = 0; i < this.players.length; i += 1) {
      if (this.players[i].pid === pid) {
        return this.players[i];
      }
    }
    return null;
  }

  openSlot() {
    if (this.players.length >= MAX_PLAYERS) {
      return -1;
    }
    return this.players.length;
  }

  addPlayer(pid, sport, skill, start, end) {
    if (this.openSlot() < 0) {
      return null;
    }
    const player = new Player(pid, sport, skill, start, end);
    this.players.push(player);
    return player;
  }

  removePlayer(pid) {
    let index = -1;
    for (let i = 0; i < this.players.length; i += 1) {
      if (this.players[i].pid === pid) {
        index = i;
        break;
      }
    }
    if (index < 0) {
      return -1;
    }
    this.players.splice(index, 1);
    let cancelled = 0;
    let pos = 0;
    while (pos < this.sessions.length) {
      const session = this.sessions[pos];
      if (session.touches(pid)) {
        const other = session.first === pid ? session.second : session.first;
        const partner = this.find(other);
        if (partner !== null && partner.games > 0) {
          partner.games -= 1;
        }
        this.sessions.splice(pos, 1);
        cancelled += 1;
      } else {
        pos += 1;
      }
    }
    return cancelled;
  }

  addSession(first, second, start, end) {
    if (this.sessions.length >= MAX_SESSIONS) {
      return -1;
    }
    const sid = this.nextSid;
    this.nextSid += 1;
    this.sessions.push(new Session(sid, first, second, start, end));
    return sid;
  }

  removeSession(sid) {
    for (let i = 0; i < this.sessions.length; i += 1) {
      if (this.sessions[i].sid === sid) {
        this.sessions.splice(i, 1);
        return 1;
      }
    }
    return 0;
  }
}


module.exports = { MAX_PLAYERS, MAX_SESSIONS, Player, Session, Store };
