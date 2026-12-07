const {
  MAX_EVENTS,
  MAX_RULES,
  MAX_ALERTS,
  MAX_HISTORY,
} = require("./parser");

class Engine {
  constructor() {
    this.events = [];
    this.rules = [];
    this.alerts = [];
    this.history = [];
    this.nextAlert = 1;
  }

  findEvent(eventId) {
    for (let index = 0; index < this.events.length; index += 1) {
      if (this.events[index].id === eventId) {
        return index;
      }
    }
    return -1;
  }

  findRule(ruleId) {
    for (let index = 0; index < this.rules.length; index += 1) {
      if (this.rules[index].id === ruleId) {
        return index;
      }
    }
    return -1;
  }

  findAlert(alertId) {
    for (let index = 0; index < this.alerts.length; index += 1) {
      if (this.alerts[index].id === alertId) {
        return index;
      }
    }
    return -1;
  }

  removeEvent(index) {
    this.events.splice(index, 1);
  }

  removeRule(index) {
    this.rules.splice(index, 1);
  }

  eventCapacity() {
    return this.events.length < MAX_EVENTS;
  }

  ruleCapacity() {
    return this.rules.length < MAX_RULES;
  }

  alertCapacity() {
    return this.alerts.length < MAX_ALERTS;
  }

  historyCapacity() {
    return this.history.length < MAX_HISTORY;
  }

  reset() {
    this.events = [];
    this.rules = [];
    this.alerts = [];
    this.history = [];
    this.nextAlert = 1;
  }
}

module.exports = { Engine };
