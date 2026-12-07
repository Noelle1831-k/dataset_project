function computeStats(store) {
  const jobs = store.ordered();
  let totalSize = 0;
  let enabled = 0;
  const byDest = { LOCAL: 0, EXTERNAL: 0, CLOUD: 0 };
  for (const job of jobs) {
    totalSize += job.size;
    byDest[job.dest] += job.size;
    if (job.enabled === 1) enabled += 1;
  }
  const count = jobs.length;
  const average = count > 0 ? Math.floor(totalSize / count) : 0;
  return {
    count: count,
    enabled: enabled,
    totalSize: totalSize,
    average: average,
    local: byDest.LOCAL,
    external: byDest.EXTERNAL,
    cloud: byDest.CLOUD
  };
}

function renderStats(stats) {
  return "STATS " + stats.count + " " + stats.enabled + " " +
    stats.totalSize + " " + stats.average + " " + stats.local + " " +
    stats.external + " " + stats.cloud;
}

module.exports = { computeStats, renderStats };
