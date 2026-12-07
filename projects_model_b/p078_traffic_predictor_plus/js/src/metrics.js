"use strict";

const domain = require("./domain");

function evaluateMetrics() {
  function mean(values) {
    if (values.length === 0) {
      return 0;
    }
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return Math.floor(total / values.length);
  }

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

  function percentile(values, percent) {
    if (values.length === 0) {
      return 0;
    }
    const ordered = values.slice().sort((left, right) => left - right);
    const rank = Math.floor((ordered.length * percent + 99) / 100);
    const index = Math.max(0, rank - 1);
    return ordered[Math.min(index, ordered.length - 1)];
  }

  function snapshot(segments) {
    const scores = segments.map((segment) => domain.congestionBps(segment, 1));
    const delays = segments.map((segment) => domain.delaySec(segment, 1));
    let totalVolume = 0;
    for (const segment of segments) {
      totalVolume += segment.volumeVph;
    }
    return {
      segments: segments.length,
      meanCongestion: mean(scores),
      medianCongestion: median(scores),
      p90Congestion: percentile(scores, 90),
      meanDelay: mean(delays),
      totalVolume,
    };
  }

  return { mean, median, percentile, snapshot };
}

const CALCULATOR = evaluateMetrics();

function formatReport(allSegments, matched, shown) {
  const summary = CALCULATOR.snapshot(allSegments);
  const lines = ["REPORT matched=" + matched + " shown=" + shown.length +
    " segments=" + summary.segments +
    " mean_congestion=" + summary.meanCongestion +
    " median_congestion=" + summary.medianCongestion +
    " p90_congestion=" + summary.p90Congestion +
    " mean_delay=" + summary.meanDelay +
    " total_volume=" + summary.totalVolume];
  for (const segment of shown) {
    const score = domain.congestionBps(segment, 1);
    lines.push("SEG id=" + segment.sid + " status=" + domain.statusName(segment.status) +
      " from=" + segment.origin + " to=" + segment.dest +
      " volume=" + segment.volumeVph + " congestion_bps=" + score +
      " delay_sec=" + domain.delaySec(segment, 1) +
      " length_m=" + segment.lengthM);
  }
  return lines;
}

module.exports = { evaluateMetrics, formatReport };
