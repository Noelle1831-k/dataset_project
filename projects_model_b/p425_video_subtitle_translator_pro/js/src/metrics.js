const domain = require("./domain");

function formatJob(job) {
  return `JOB id=${job.id} lang=${job.lang} status=${job.status} ` +
    `progress=${domain.progressText(job)} quality=${job.quality} score=${domain.scoreOf(job)}`;
}

function meanInt(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianInt(values) {
  const ordered = [...values].sort((a, b) => a - b);
  if (ordered.length === 0) {
    return 0;
  }
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileInt(values, percent) {
  const ordered = [...values].sort((a, b) => a - b);
  if (ordered.length === 0) {
    return 0;
  }
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function evaluateMetrics(registry) {
  const jobs = registry.values();
  const qualities = jobs.map((job) => job.quality);
  const scores = jobs.map((job) => domain.scoreOf(job));
  const totals = registry.totals();
  const coverage = totals.total === 0 ? 0 : Math.floor(totals.translated * 10000 / totals.total);
  const median = medianInt(qualities);
  let outliers = 0;
  for (const value of qualities) {
    if (value > median + 2500) {
      outliers += 1;
    }
  }
  const counts = registry.statusCounts();
  const reportLine = [
    `REPORT jobs=${jobs.length}`,
    `active=${counts[domain.ACTIVE]}`,
    `finalized=${counts[domain.FINALIZED]}`,
    `coverage_bps=${coverage}`,
    `avg_quality=${meanInt(qualities)}`,
    `median_quality=${median}`,
    `p90_quality=${percentileInt(qualities, 90)}`,
    `mean_score=${meanInt(scores)}`,
    `outliers=${outliers}`,
  ].join(" ");
  const ranked = [...jobs].sort((left, right) => {
    const byScore = domain.scoreOf(right) - domain.scoreOf(left);
    if (byScore !== 0) {
      return byScore;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  let topLine = "TOP id=NONE score=0";
  if (ranked.length > 0) {
    topLine = `TOP id=${ranked[0].id} score=${domain.scoreOf(ranked[0])}`;
  }
  return [reportLine, topLine];
}

module.exports = { formatJob, meanInt, medianInt, percentileInt, evaluateMetrics };
