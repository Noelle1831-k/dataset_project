"use strict";

function topStructure(items) {
  let best = null;
  for (const item of items) {
    if (best === null || item.level > best.level) {
      best = item;
    } else if (item.level === best.level && item.id < best.id) {
      best = item;
    }
  }
  return best;
}

function computeMetrics(state, registry, journal) {
  const items = registry.items();
  const count = items.length;
  let totalLevels = 0;
  for (const item of items) {
    totalLevels += item.level;
  }
  const avgBp = count ? Math.floor(totalLevels * 10000 / count) : 0;
  const top = topStructure(items);
  return {
    count,
    totalLevels,
    avgBp,
    built: state.built,
    upgraded: state.upgraded,
    rollbacks: state.rollbacks,
    alerts: state.alerts,
    shortages: state.shortages,
    overcrowded: state.overcrowded,
    top: top === null ? "-" : "S" + top.id,
    history: journal.eventCount(),
  };
}

function renderReport(state, registry, journal) {
  const data = computeMetrics(state, registry, journal);
  const lines = [
    `COLONY name=${state.name} planet=${state.planet} turn=${state.turn}`,
    `RES credits=${state.credits} alloy=${state.alloy} food=${state.food} research=${state.research}`,
    `POP population=${state.pop} capacity=${registry.capacity()} morale=${state.morale} food_need=${Math.floor((state.pop + 4) / 5)}`,
    `METRICS structures=${data.count} total_levels=${data.totalLevels} avg_level_bp=${data.avgBp} built=${data.built} upgraded=${data.upgraded} rollbacks=${data.rollbacks} alerts=${data.alerts} shortages=${data.shortages} overcrowded=${data.overcrowded} top=${data.top}`,
    `HISTORY count=${data.history}`,
  ];
  for (const event of journal.recent(3)) {
    lines.push(`EVENT seq=${event.seq} turn=${event.turn} action=${event.action} detail=${event.detail}`);
  }
  return lines;
}

module.exports = { computeMetrics, renderReport, topStructure };
