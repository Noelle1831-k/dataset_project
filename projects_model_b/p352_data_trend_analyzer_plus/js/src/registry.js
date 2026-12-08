// Dictionary-backed series repository with deterministic ID ordering.
const domain = require("./domain");

function createRegistry() {
  const items = Object.create(null);

  function find(seriesId) {
    return Object.prototype.hasOwnProperty.call(items, seriesId) ? items[seriesId] : undefined;
  }

  function add(series) {
    if (find(series.seriesId) !== undefined) {
      return domain.ST.DUP;
    }
    if (Object.keys(items).length >= domain.MAX_SERIES) {
      return domain.ST.LIMIT;
    }
    items[series.seriesId] = series;
    return domain.ST.OK;
  }

  function remove(seriesId) {
    if (!Object.prototype.hasOwnProperty.call(items, seriesId)) {
      return false;
    }
    delete items[seriesId];
    return true;
  }

  function ordered() {
    return Object.keys(items).sort().map((key) => items[key]);
  }

  function count() {
    return Object.keys(items).length;
  }

  function totalPoints() {
    let total = 0;
    const series = ordered();
    for (let index = 0; index < series.length; index += 1) {
      total += series[index].values.length;
    }
    return total;
  }

  return { find, add, remove, ordered, count, totalPoints };
}

module.exports = { createRegistry };
