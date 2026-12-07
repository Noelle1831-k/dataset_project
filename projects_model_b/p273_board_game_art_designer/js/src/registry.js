// Indexed asset repository with stable scans and aggregate counters.
const { STATUSES, DomainError, snapshot } = require("./domain");

function createRegistry() {
  const items = Object.create(null);
  let alerts = 0;

  function add(asset) {
    if (items[asset.id] !== undefined) {
      throw new DomainError("CONFLICT");
    }
    items[asset.id] = asset;
  }

  function get(id) {
    return items[id] === undefined ? null : items[id];
  }

  function requireAsset(id) {
    const asset = get(id);
    if (asset === null) throw new DomainError("NOT_FOUND");
    return asset;
  }

  function put(asset) {
    items[asset.id] = snapshot(asset);
  }

  function remove(id) {
    const asset = get(id);
    delete items[id];
    return asset;
  }

  function allAssets() {
    return Object.keys(items).sort().map((id) => items[id]);
  }

  function statusCounts() {
    const counts = {};
    for (const status of STATUSES) counts[status] = 0;
    for (const asset of Object.values(items)) counts[asset.status] += 1;
    return counts;
  }

  return {
    add, get, require: requireAsset, put, remove, allAssets,
    statusCounts,
    count: () => Object.keys(items).length,
    addAlerts: (value) => { alerts += value; },
    getAlerts: () => alerts,
  };
}

module.exports = { createRegistry };
