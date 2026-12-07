"use strict";
const { copySite } = require("./domain");
function createRegistry() {
  const sites = new Map();
  function add(site) {
    if (sites.has(site.sid)) {
      return false;
    }
    sites.set(site.sid, site);
    return true;
  }
  function get(sid) {
    return sites.get(sid);
  }
  function remove(sid) {
    return sites.delete(sid);
  }
  function items() {
    return Array.from(sites.values());
  }
  function size() {
    return sites.size;
  }
  function snapshot() {
    const saved = new Map();
    for (const [sid, site] of sites) {
      saved.set(sid, copySite(site));
    }
    return saved;
  }
  function restore(saved) {
    sites.clear();
    for (const [sid, site] of saved) {
      sites.set(sid, copySite(site));
    }
  }
  return { add, get, remove, items, size, snapshot, restore };
}
module.exports = { createRegistry };
