#include "app.hpp"

namespace app {

Record build_record(const std::string &cmd, const std::string &jid, bool present,
                    const Job &snap) {
    Record record;
    record.cmd = cmd;
    record.id = jid;
    record.has_snap = present;
    record.snap = snap;
    return record;
}

std::string cmd_add(Store &store, History &hist, const std::vector<std::string> &args) {
    expect_args(args, 5);
    std::string jid = validate_id(args[0]);
    std::string src;
    std::string dst;
    resolve_conversion(args[1], args[2], src, dst);
    long long nbytes = parse_int_token(args[3], 1, MAX_BYTES);
    long long pages = parse_int_token(args[4], 1, MAX_PAGES);
    if (store.has(jid)) {
        throw AppError("DUP");
    }
    Job job;
    job.id = jid;
    job.src = src;
    job.dst = dst;
    job.bytes = nbytes;
    job.pages = pages;
    store.put(job);
    Job blank;
    push_record(hist, build_record("ADD", jid, false, blank));
    return "OK ADD " + jid + " PENDING";
}

std::string cmd_set(Store &store, History &hist, const std::vector<std::string> &args) {
    expect_args(args, 2);
    std::string jid = validate_id(args[0]);
    long long priority = parse_int_token(args[1], 0, 100);
    Job &job = store.must_get(jid);
    Job snap;
    store.snapshot(jid, snap);
    job.priority = priority;
    push_record(hist, build_record("SET", jid, true, snap));
    return "OK SET " + jid + " " + std::to_string(priority);
}

std::string cmd_run(Store &store, History &hist, const std::vector<std::string> &args) {
    expect_args(args, 1);
    std::string jid = validate_id(args[0]);
    Job &job = store.must_get(jid);
    if (job.status == "DONE") {
        throw AppError("STATE");
    }
    Job snap;
    store.snapshot(jid, snap);
    long long cost = cost_of(job.src, job.dst, job.bytes, job.pages);
    long long quality = quality_of(job.dst, job.bytes);
    job.status = "DONE";
    job.cost = cost;
    job.quality = quality;
    push_record(hist, build_record("RUN", jid, true, snap));
    return "OK RUN " + jid + " " + std::to_string(cost) + " " + std::to_string(quality);
}

std::string cmd_del(Store &store, History &hist, const std::vector<std::string> &args) {
    expect_args(args, 1);
    std::string jid = validate_id(args[0]);
    store.must_get(jid);
    Job snap;
    store.snapshot(jid, snap);
    store.drop(jid);
    push_record(hist, build_record("DEL", jid, true, snap));
    return "OK DEL " + jid;
}

}  // namespace app
