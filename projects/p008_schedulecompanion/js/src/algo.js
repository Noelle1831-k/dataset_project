function allocKey(task) {
  const weight = 100 - task.progress;
  return [-(task.priority * 100 + weight), task.duration, task.id];
}

function recommendScore(task) {
  const bonus = task.duration <= 60 ? 50 : 0;
  return task.priority * 1000 + (100 - task.progress) * 5 + bonus;
}

function recommendKey(task) {
  return [-recommendScore(task), task.duration, task.id];
}

function compareKeys(a, b) {
  let i = 0;
  while (i < a.length) {
    if (a[i] < b[i]) {
      return -1;
    }
    if (a[i] > b[i]) {
      return 1;
    }
    i++;
  }
  return 0;
}

function sortByKey(items, keyFn) {
  return items
    .map((item) => ({ item, key: keyFn(item) }))
    .sort((left, right) => compareKeys(left.key, right.key))
    .map((entry) => entry.item);
}

function overlaps(start, duration, intervals) {
  const end = start + duration;
  for (let i = 0; i < intervals.length; i++) {
    const a = intervals[i][0];
    const b = intervals[i][1];
    if (start < b && a < end) {
      return true;
    }
  }
  return false;
}

function greedyAllocate(tasks, intervals) {
  const pending = tasks.filter((t) => t.slot === 0);
  const ordered = sortByKey(pending, allocKey);
  const assigned = [];
  let cursor = 0;
  let queue = ordered.slice();
  let rounds = 0;
  while (queue.length > 0 && rounds <= ordered.length) {
    rounds += 1;
    const retry = [];
    for (const task of queue) {
      const start = cursor;
      if (!overlaps(start, task.duration, intervals)) {
        task.slot = start > 0 ? start : 1;
        intervals.push([task.slot, task.slot + task.duration]);
        cursor = task.slot + task.duration;
        assigned.push(task);
        continue;
      }
      let next = -1;
      for (const pair of intervals) {
        if (pair[1] >= start) {
          next = pair[1];
          break;
        }
      }
      cursor = next > cursor ? next : cursor + 1;
      retry.push(task);
    }
    queue = retry;
  }
  return { assigned, lastEnd: cursor };
}

const BUCKET = 120;
const BUCKETS = 12;

function loadBuckets(tasks) {
  const counts = [];
  for (let i = 0; i < BUCKETS; i++) {
    counts.push(0);
  }
  for (const task of tasks) {
    if (task.slot <= 0) {
      continue;
    }
    let idx = Math.floor(task.slot / BUCKET);
    if (idx >= BUCKETS) {
      idx = BUCKETS - 1;
    }
    counts[idx] += 1;
  }
  return counts;
}

function busiest(counts) {
  let best = 0;
  let idx = -1;
  for (let i = 0; i < counts.length; i++) {
    if (counts[i] > best) {
      best = counts[i];
      idx = i;
    }
  }
  return { minute: idx >= 0 ? idx * BUCKET : 0, best };
}

function inWindow(progress, lo, hi) {
  return progress >= lo && progress <= hi;
}

function queryKey(task) {
  return [-task.priority, -task.progress, task.id];
}

function average(total, count) {
  if (count === 0) {
    return 0.0;
  }
  return total / count;
}

module.exports = {
  allocKey, recommendScore, recommendKey, sortByKey, overlaps, greedyAllocate,
  loadBuckets, busiest, inWindow, queryKey, average,
};
