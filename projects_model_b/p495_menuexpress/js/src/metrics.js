// Statistical rollups and deterministic REPORT rendering.
function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((90 * ordered.length + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  return ordered[index];
}

function evaluateMetrics(repository) {
  const allMenus = repository.allMenus();
  const confirmed = allMenus.filter((menu) => menu.status === "CONFIRMED");
  const activeCount = allMenus.filter((menu) =>
    menu.status === "DRAFT" || menu.status === "SCHEDULED").length;
  const revenue = confirmed.reduce((total, menu) => total + menu.totalCents, 0);
  const byRestaurant = Object.create(null);
  for (const menu of confirmed) {
    byRestaurant[menu.rid] = (byRestaurant[menu.rid] || 0) + menu.totalCents;
  }
  const restaurantIds = Object.keys(byRestaurant).sort();
  let topRid = "-";
  let topRevenue = 0;
  for (const rid of restaurantIds) {
    if (byRestaurant[rid] > topRevenue) {
      topRid = rid;
      topRevenue = byRestaurant[rid];
    }
  }
  const counts = repository.counts();
  return {
    restaurants: counts[0],
    dishes: counts[1],
    menus: counts[2],
    active: activeCount,
    confirmed: confirmed.length,
    revenue,
    meanTotal: confirmed.length ? Math.floor(revenue / confirmed.length) : 0,
    medianTotal: median(confirmed.map((menu) => menu.totalCents)),
    p90Eta: percentile90(confirmed.map((menu) => menu.etaMin)),
    topRid,
    topRevenue,
  };
}

function reportCommand(repository, pairs, checkSchema) {
  const error = checkSchema(pairs, []);
  if (error) {
    return ["ERR " + error];
  }
  const data = evaluateMetrics(repository);
  return [
    `OK REPORT restaurants=${data.restaurants} dishes=${data.dishes} menus=${data.menus} active=${data.active} confirmed=${data.confirmed} revenue_cents=${data.revenue} mean_total_cents=${data.meanTotal} median_total_cents=${data.medianTotal} p90_eta_min=${data.p90Eta}`,
    `TOP r=${data.topRid} revenue_cents=${data.topRevenue}`,
  ];
}

module.exports = { median, percentile90, evaluateMetrics, reportCommand };
