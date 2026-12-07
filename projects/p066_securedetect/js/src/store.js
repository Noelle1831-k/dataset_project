"use strict";

const { STATUS_ACTIVE } = require("./parser");

class Alert {
  constructor(aid, atype, severity, src, score, status) {
    this.aid = aid;
    this.atype = atype;
    this.severity = severity;
    this.src = src;
    this.score = score;
    this.status = status;
  }

  clone() {
    return new Alert(this.aid, this.atype, this.severity, this.src, this.score, this.status);
  }
}

class Store {
  constructor(capacity = 500) {
    this.alerts = {};
    this.capacity = capacity;
  }

  size() {
    return Object.keys(this.alerts).length;
  }

  contains(aid) {
    return Object.prototype.hasOwnProperty.call(this.alerts, aid);
  }

  get(aid) {
    if (!this.contains(aid)) {
      return undefined;
    }
    return this.alerts[aid];
  }

  put(alert) {
    this.alerts[alert.aid] = alert;
  }

  remove(aid) {
    if (!this.contains(aid)) {
      return undefined;
    }
    const removed = this.alerts[aid];
    delete this.alerts[aid];
    return removed;
  }

  isFull() {
    return this.size() >= this.capacity;
  }

  sortedAlerts() {
    const keys = Object.keys(this.alerts).sort();
    const rows = [];
    for (const key of keys) {
      rows.push(this.alerts[key]);
    }
    return rows;
  }

  activeAlerts() {
    const rows = [];
    const keys = Object.keys(this.alerts).sort();
    for (const key of keys) {
      const alert = this.alerts[key];
      if (alert.status === STATUS_ACTIVE) {
        rows.push(alert);
      }
    }
    return rows;
  }
}

module.exports = { Alert, Store };
