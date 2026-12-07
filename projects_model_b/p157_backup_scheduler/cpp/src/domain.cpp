#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const i64 MAX_SIZE = 1000000;
const i64 MAX_PRIORITY = 100;
const i64 SUSTAIN_LIMIT = 3;

i64 weight_of(const string &freq) {
  if (freq == "daily") {
    return 30;
  }
  if (freq == "weekly") {
    return 20;
  }
  if (freq == "monthly") {
    return 10;
  }
  return -1;
}

}  // namespace

void check_freq(const string &freq) {
  if (weight_of(freq) < 0) {
    throw ProtocolError("BAD_FREQ");
  }
}

i64 check_size(i64 value) {
  if (value < 0 || value > MAX_SIZE) {
    throw ProtocolError("BAD_SIZE");
  }
  return value;
}

i64 check_priority(i64 value) {
  if (value < 0 || value > MAX_PRIORITY) {
    throw ProtocolError("BAD_PRIORITY");
  }
  return value;
}

bool valid_status(const string &status) {
  return status == "READY" || status == "DEGRADED" || status == "SUSPENDED";
}

i64 freq_weight(const string &freq) {
  i64 weight = weight_of(freq);
  if (weight < 0) {
    throw ProtocolError("BAD_FREQ");
  }
  return weight;
}

i64 job_score(const Job &job) {
  return (job.size * freq_weight(job.freq)) / 10 + job.priority * 100;
}

Job make_job(const string &id, const string &src, const string &dest,
             const string &freq, i64 size, i64 priority) {
  check_freq(freq);
  Job job;
  job.id = id;
  job.src = src;
  job.dest = dest;
  job.freq = freq;
  job.size = check_size(size);
  job.priority = check_priority(priority);
  job.status = "READY";
  job.runs = 0;
  job.failures = 0;
  job.bytes = 0;
  job.last = "none";
  return job;
}

void settle_success(Job &job) {
  job.failures = 0;
  job.status = "READY";
}

void bump_failure(Job &job) {
  job.failures += 1;
  job.status = job.failures >= SUSTAIN_LIMIT ? "SUSPENDED" : "DEGRADED";
}

}  // namespace engine
