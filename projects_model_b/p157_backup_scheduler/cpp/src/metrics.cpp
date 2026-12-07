#include "common.hpp"

using namespace std;

namespace engine {

Stats evaluate_metrics(const vector<Job> &jobs) {
  Stats stats;
  stats.n = static_cast<i64>(jobs.size());
  if (stats.n == 0) {
    return stats;
  }
  vector<i64> values;
  values.reserve(jobs.size());
  for (const Job &job : jobs) {
    values.push_back(job.size);
  }
  sort(values.begin(), values.end());
  for (i64 value : values) {
    stats.total += value;
  }
  stats.mean = stats.total / stats.n;
  i64 mid = stats.n / 2;
  if (stats.n % 2 == 1) {
    stats.median = values[static_cast<size_t>(mid)];
  } else {
    stats.median = (values[static_cast<size_t>(mid) - 1] + values[static_cast<size_t>(mid)]) / 2;
  }
  i64 index = ((stats.n - 1) * 95) / 100;
  stats.p95 = values[static_cast<size_t>(index)];
  for (i64 value : values) {
    if (value > stats.median * 2) {
      stats.outliers += 1;
    }
  }
  return stats;
}

string render_job(const Job &job) {
  return "JOB id=" + job.id + " freq=" + job.freq + " dest=" + job.dest +
         " size=" + to_string(job.size) + " status=" + job.status +
         " priority=" + to_string(job.priority);
}

string render_rank(i64 position, const Job &job) {
  return "RANK n=" + to_string(position) + " id=" + job.id +
         " score=" + to_string(job_score(job));
}

string render_inspect(const Job &job) {
  return "INSPECT id=" + job.id + " src=" + job.src + " dest=" + job.dest +
         " freq=" + job.freq + " size=" + to_string(job.size) +
         " priority=" + to_string(job.priority) + " status=" + job.status +
         " runs=" + to_string(job.runs) + " failures=" + to_string(job.failures) +
         " bytes=" + to_string(job.bytes) + " score=" + to_string(job_score(job));
}

vector<string> render_report(const Registry &registry, const JournalLog &journal) {
  Stats stats = evaluate_metrics(registry.all());
  map<string, i64> buckets = registry.count_status();
  return {
      "REPORT jobs=" + to_string(stats.n),
      "STATUS READY=" + to_string(buckets["READY"]) + " DEGRADED=" +
          to_string(buckets["DEGRADED"]) + " SUSPENDED=" + to_string(buckets["SUSPENDED"]),
      "BYTES total=" + to_string(stats.total),
      "SIZE mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
          " p95=" + to_string(stats.p95) + " outliers=" + to_string(stats.outliers),
      "JOURNAL depth=" + to_string(journal.depth()) + " last=" + journal.last_op(),
  };
}

}  // namespace engine
