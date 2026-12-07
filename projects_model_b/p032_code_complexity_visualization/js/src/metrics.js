// Statistical rollups and canonical line formatters.
const GRADE_ORDER = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];

function snippetLine(snippet) {
  return `SNIPPET id=${snippet.ident} lang=${snippet.lang} loc=${snippet.loc} ` +
    `cyclo=${snippet.cyclo} depth=${snippet.depth} dup=${snippet.dup} ` +
    `risk=${snippet.risk} grade=${snippet.grade}`;
}

function renderFilter(items) {
  return [`FILTER count=${items.length}`, ...items.map(snippetLine)];
}

function renderLeaderboard(items, metric, top, order) {
  const lines = [`LEADERBOARD metric=${metric} top=${top} order=${order} count=${items.length}`];
  items.forEach((item, index) => {
    lines.push(`RANK rank=${index + 1} id=${item.ident} value=${item[metric]} ` +
      `risk=${item.risk} grade=${item.grade}`);
  });
  return lines;
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((90 * ordered.length + 99) / 100);
  return ordered[Math.max(0, rank - 1)];
}

function renderReport(items) {
  const count = items.length;
  const risks = items.map((item) => item.risk);
  let locTotal = 0, cycloTotal = 0, depthTotal = 0, dupTotal = 0, riskTotal = 0;
  for (const item of items) {
    locTotal += item.loc; cycloTotal += item.cyclo;
    depthTotal += item.depth; dupTotal += item.dup; riskTotal += item.risk;
  }
  const average = count > 0 ? Math.floor(riskTotal / count) : 0;
  const peak = count > 0 ? Math.max(...risks) : 0;
  const counts = { LOW: 0, MEDIUM: 0, HIGH: 0, CRITICAL: 0 };
  for (const item of items) counts[item.grade] += 1;
  let summary = `REPORT count=${count} loc_total=${locTotal} ` +
    `cyclo_total=${cycloTotal} depth_total=${depthTotal} dup_total=${dupTotal} ` +
    `risk_avg=${average} risk_median=${median(risks)} risk_p90=${p90(risks)} ` +
    `max_risk=${peak}`;
  for (const grade of GRADE_ORDER.slice().reverse()) {
    summary += ` ${grade.toLowerCase()}=${counts[grade]}`;
  }
  if (count === 0) return [summary, "TOP id=none risk=0 grade=NONE"];
  const hotspot = items.slice().sort((left, right) => right.risk - left.risk ||
    (left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0))[0];
  return [summary, `TOP id=${hotspot.ident} risk=${hotspot.risk} grade=${hotspot.grade}`];
}

module.exports = { renderFilter, renderLeaderboard, renderReport, median, p90 };
