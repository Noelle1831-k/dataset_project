"use strict";
// Map-backed employee repository with deterministic scans.
const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    add(employee) {
      if (items.has(employee.eid)) return false;
      items.set(employee.eid, employee);
      return true;
    },
    get(eid) { return items.get(eid); },
    contains(eid) { return items.has(eid); },
    remove(eid) {
      const found = items.get(eid);
      if (found === undefined) return null;
      items.delete(eid);
      return found;
    },
    count() { return items.size; },
    all() {
      return Array.from(items.values()).sort((a, b) => (a.eid < b.eid ? -1 : a.eid > b.eid ? 1 : 0));
    },
    clone() {
      const copy = createRegistry();
      items.forEach((employee) => copy.add(domain.cloneEmployee(employee)));
      return copy;
    },
    payroll() {
      let total = 0;
      items.forEach((employee) => { total += employee.salary; });
      return total;
    },
    aggregate() {
      let star = 0;
      let risky = 0;
      items.forEach((employee) => {
        const status = domain.statusOf(employee);
        if (status === "STAR") star += 1;
        if (status === "AT_RISK") risky += 1;
      });
      return { count: items.size, payroll: this.payroll(), star, risky };
    },
  };
}

module.exports = { createRegistry };
