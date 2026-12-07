"use strict";

const CONGESTED_FLOW = 700;

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function percentileLower(values, numerator, denominator) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor(((values.length - 1) * numerator) / denominator)];
}

/** Derive the three canonical REPORT lines from an ordered registry view. */
function evaluateMetrics(repo) {
  const segs = repo.ordered();
  if (segs.length === 0) {
    throw new Error("ERR EMPTY");
  }
  const count = segs.length;
  const qualities = segs.map((seg) => seg.quality).sort((a, b) => a - b);
  const flows = segs.map((seg) => seg.flow);
  let congested = 0;
  let totalLength = 0;
  let qualitySum = 0;
  let flowSum = 0;
  let accidentSum = 0;
  segs.forEach((seg) => {
    if (seg.flow >= CONGESTED_FLOW) {
      congested += 1;
    }
    totalLength += seg.length;
    qualitySum += seg.quality * 100;
    flowSum += seg.flow;
    accidentSum += seg.accidents;
  });
  const head = "REPORT count=" + count + " congested=" + congested +
    " total_length=" + totalLength + " rev=" + repo.revision();
  const quality = "QUALITY mean_bp=" + Math.floor(qualitySum / count) +
    " median=" + lowerMedian(qualities) +
    " p90=" + percentileLower(qualities, 9, 10) +
    " spread=" + (qualities[count - 1] - qualities[0]);
  const flow = "FLOW mean=" + Math.floor(flowSum / count) +
    " max=" + Math.max.apply(null, flows) +
    " min=" + Math.min.apply(null, flows) +
    " accidents=" + accidentSum;
  return [head, quality, flow];
}

module.exports = { evaluateMetrics, lowerMedian, percentileLower };
