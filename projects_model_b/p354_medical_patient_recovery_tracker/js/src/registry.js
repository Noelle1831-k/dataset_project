"use strict";

const { makeError } = require("./lexer");
const { clonePatient } = require("./domain");

function createRegistry() {
  const store = new Map();
  const order = [];
  const counts = { active: 0, on_hold: 0, discharged: 0 };

  function insert(patient) {
    store.set(patient.pid, patient);
    order.push(patient.pid);
    counts[patient.status] += 1;
    return patient;
  }

  function remove(pid) {
    if (!store.has(pid)) return null;
    const patient = store.get(pid);
    store.delete(pid);
    const position = order.indexOf(pid);
    if (position >= 0) order.splice(position, 1);
    counts[patient.status] -= 1;
    return patient;
  }

  return {
    insert,
    remove,
    size() {
      return order.length;
    },
    has(pid) {
      return store.has(pid);
    },
    get(pid) {
      return store.get(pid);
    },
    requirePatient(pid) {
      const patient = store.get(pid);
      if (!patient) throw makeError("NOT_FOUND");
      return patient;
    },
    restore(snapshot) {
      const patient = clonePatient(snapshot);
      store.set(patient.pid, patient);
      return patient;
    },
    retally() {
      counts.active = 0;
      counts.on_hold = 0;
      counts.discharged = 0;
      for (const pid of order) {
        const patient = store.get(pid);
        if (patient) counts[patient.status] += 1;
      }
      return counts;
    },
    markStatus(oldStatus, newStatus) {
      if (oldStatus in counts) counts[oldStatus] -= 1;
      if (newStatus in counts) counts[newStatus] += 1;
      return counts;
    },
    scan() {
      const rows = [];
      for (const pid of order) {
        const patient = store.get(pid);
        if (patient) rows.push(patient);
      }
      return rows;
    },
    indexOf(pid) {
      return order.indexOf(pid);
    },
  };
}

module.exports = { createRegistry };
