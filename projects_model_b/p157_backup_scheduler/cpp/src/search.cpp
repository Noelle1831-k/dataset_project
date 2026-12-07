#include "common.hpp"

using namespace std;

namespace engine {

bool match_job(const Job &job, const Bounds &bounds) {
  if (bounds.has_freq && job.freq != bounds.freq) {
    return false;
  }
  if (bounds.has_dest && job.dest != bounds.dest) {
    return false;
  }
  if (bounds.has_status && job.status != bounds.status) {
    return false;
  }
  if (bounds.has_min && job.size < bounds.min_size) {
    return false;
  }
  if (bounds.has_max && job.size > bounds.max_size) {
    return false;
  }
  return true;
}

vector<Job> filter_jobs(const Registry &registry, const Bounds &bounds) {
  vector<Job> rows;
  for (const Job &job : registry.all()) {
    if (match_job(job, bounds)) {
      rows.push_back(job);
    }
  }
  return rows;
}

bool rank_before(const Job &left, const Job &right) {
  i64 a = job_score(left);
  i64 b = job_score(right);
  if (a != b) {
    return a > b;
  }
  if (left.priority != right.priority) {
    return left.priority > right.priority;
  }
  return left.id < right.id;
}

vector<Job> leaderboard(const Registry &registry, i64 top) {
  vector<Job> rows = registry.all();
  sort(rows.begin(), rows.end(), rank_before);
  if (top < static_cast<i64>(rows.size())) {
    rows.resize(static_cast<size_t>(top));
  }
  return rows;
}

vector<Job> sort_by_size(const Registry &registry) {
  vector<Job> rows = registry.all();
  sort(rows.begin(), rows.end(), [](const Job &left, const Job &right) {
    if (left.size != right.size) {
      return left.size > right.size;
    }
    return left.id < right.id;
  });
  return rows;
}

}  // namespace engine
