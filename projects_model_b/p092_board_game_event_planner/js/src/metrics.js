"use strict";

function evaluateMetrics(event) {
  let totalMinutes = 0;
  let totalComplexity = 0;
  for (const plan of event.plans) {
    totalMinutes += plan.minutes;
    totalComplexity += plan.complexity;
  }
  const count = event.plans.length;
  let complexityBp = 0;
  let medianMinutes = 0;
  if (count > 0) {
    complexityBp = Math.floor((totalComplexity * 10000) / count);
    const lengths = event.plans.map((plan) => plan.minutes);
    lengths.sort((left, right) => left - right);
    medianMinutes = lengths[Math.floor(count / 2)];
  }
  return {
    attendees: event.attendees.length,
    capacity: event.capacity,
    plans: count,
    totalMinutes,
    complexityBp,
    medianMinutes,
  };
}

function renderSummary(event, summary) {
  return [
    `REPORT ${event.id} attendees=${summary.attendees} ` +
      `capacity=${summary.capacity} plans=${summary.plans} ` +
      `total_minutes=${summary.totalMinutes} ` +
      `complexity_bp=${summary.complexityBp} ` +
      `median_minutes=${summary.medianMinutes}`,
  ];
}

module.exports = { evaluateMetrics, renderSummary };
