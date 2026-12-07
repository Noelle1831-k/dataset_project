const { topInterestCounts } = require("./search");
function computeStats(registry) {
  const active = registry.allActive();
  const ages = active.map((item) => item.age).sort((a, b) => a - b);
  let total = 0;
  for (const age of ages) total += age;
  const meanAge = ages.length === 0 ? 0 : Math.floor(total / ages.length);
  const medianAge = ages.length === 0 ? 0 : ages[Math.floor((ages.length - 1) / 2)];
  return {
    profiles: registry.count(),
    active: active.length,
    meanAge,
    medianAge,
    cities: registry.distinctCities(),
    topInterests: topInterestCounts(registry, 3),
  };
}
function renderMatches(ranked) {
  const lines = [`MATCH ${ranked.length}`];
  for (let index = 0; index < ranked.length; index += 1) {
    const row = ranked[index];
    lines.push(`RANK ${index + 1} ${row.pid} ${row.score} ${row.shared}`);
  }
  return lines;
}
function renderFilter(selected) {
  const lines = [`FILTER ${selected.length}`];
  for (const profile of selected) {
    lines.push(`PROFILE ${profile.pid} ${profile.age} ${profile.city} ${profile.interests.length}`);
  }
  return lines;
}
function renderReport(stats) {
  const leaders = stats.topInterests.length === 0
    ? "NONE"
    : stats.topInterests.map((row) => `${row[0]}:${row[1]}`).join(",");
  return [
    `PROFILES ${stats.profiles}`,
    `ACTIVE ${stats.active}`,
    `MEAN_AGE ${stats.meanAge}`,
    `MEDIAN_AGE ${stats.medianAge}`,
    `CITIES ${stats.cities}`,
    `TOP_INTERESTS ${leaders}`,
  ];
}
module.exports = { computeStats, renderMatches, renderFilter, renderReport };
