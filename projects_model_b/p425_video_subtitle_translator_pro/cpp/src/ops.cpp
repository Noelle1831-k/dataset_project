#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Result fail(const string &code) {
    return {false, {"ERR " + code}};
}

Result success(const vector<string> &lines) {
    return {true, lines};
}

} // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {
}

Result OperationEngine::register_job(const Parsed &parsed) {
    if (reject_extra(parsed, {"id", "lang", "segments", "chars"}) ||
        !require_keys(parsed, {"id", "lang", "segments", "chars"})) {
        return fail("ARG");
    }
    string job_id;
    string lang;
    i64 segments = 0;
    i64 chars = 0;
    if (!parse_id(parsed.args.at("id"), job_id) ||
        !parse_lang(parsed.args.at("lang"), lang) ||
        !parse_uint(parsed.args.at("segments"), 100000, segments) ||
        !parse_uint(parsed.args.at("chars"), 10000000, chars) ||
        segments < 1) {
        return fail("ARG");
    }
    if (registry_.has(job_id)) {
        return fail("EXISTS");
    }
    registry_.add(make_job(job_id, lang, segments, chars));
    journal_.record(job_id, Snapshot{}, "REGISTER");
    return success({"OK REGISTER id=" + job_id + " lang=" + lang +
                    " status=PENDING total=" + to_string(segments)});
}

Result OperationEngine::update(const Parsed &parsed) {
    if (reject_extra(parsed, {"id", "progress", "quality"}) ||
        !require_keys(parsed, {"id"})) {
        return fail("ARG");
    }
    string job_id;
    if (!parse_id(parsed.args.at("id"), job_id)) {
        return fail("ARG");
    }
    if (parsed.args.count("progress") == 0 && parsed.args.count("quality") == 0) {
        return fail("ARG");
    }
    Job *job = registry_.get(job_id);
    if (job == nullptr) {
        return fail("NOTFOUND");
    }
    if (job->status == FINALIZED) {
        return fail("STATE");
    }
    i64 progress = job->translated;
    i64 quality = job->quality;
    if (parsed.args.count("progress") != 0 &&
        (!parse_uint(parsed.args.at("progress"), job->total, progress) ||
         progress > job->total)) {
        return fail("ARG");
    }
    if (parsed.args.count("quality") != 0 &&
        !parse_uint(parsed.args.at("quality"), 10000, quality)) {
        return fail("ARG");
    }
    journal_.record(job_id, make_snapshot(*job), "UPDATE");
    job->translated = progress;
    job->quality = quality;
    job->attempts += 1;
    job->status = derive_status(progress, quality, job->total);
    return success({"OK UPDATE id=" + job->id + " status=" + job->status +
                    " progress=" + to_string(progress) + " quality=" + to_string(quality) +
                    " attempts=" + to_string(job->attempts)});
}

Result OperationEngine::finalize(const Parsed &parsed) {
    if (reject_extra(parsed, {"id"}) || !require_keys(parsed, {"id"})) {
        return fail("ARG");
    }
    string job_id;
    if (!parse_id(parsed.args.at("id"), job_id)) {
        return fail("ARG");
    }
    Job *job = registry_.get(job_id);
    if (job == nullptr) {
        return fail("NOTFOUND");
    }
    if (job->status != READY) {
        return fail("STATE");
    }
    journal_.record(job_id, make_snapshot(*job), "FINALIZE");
    job->final_score = projected_score(*job);
    job->status = FINALIZED;
    return success({"OK FINALIZE id=" + job->id + " status=FINALIZED score=" +
                    to_string(job->final_score)});
}

Result OperationEngine::remove_job(const Parsed &parsed) {
    if (reject_extra(parsed, {"id"}) || !require_keys(parsed, {"id"})) {
        return fail("ARG");
    }
    string job_id;
    if (!parse_id(parsed.args.at("id"), job_id)) {
        return fail("ARG");
    }
    Job *job = registry_.get(job_id);
    if (job == nullptr) {
        return fail("NOTFOUND");
    }
    journal_.record(job_id, make_snapshot(*job), "REMOVE");
    registry_.remove(job_id);
    return success({"OK REMOVE id=" + job_id + " status=REMOVED"});
}

Result OperationEngine::rollback(const Parsed &parsed) {
    if (reject_extra(parsed, {"id", "steps"}) ||
        !require_keys(parsed, {"id", "steps"})) {
        return fail("ARG");
    }
    string job_id;
    i64 steps = 0;
    if (!parse_id(parsed.args.at("id"), job_id) ||
        !parse_uint(parsed.args.at("steps"), 10, steps) || steps < 1) {
        return fail("ARG");
    }
    Snapshot before;
    if (!journal_.take(job_id, steps, before)) {
        return fail("HISTORY");
    }
    registry_.restore(job_id, before);
    const Job *job = registry_.get(job_id);
    const string status = job == nullptr ? "REMOVED" : job->status;
    return success({"OK ROLLBACK id=" + job_id + " steps=" + to_string(steps) +
                    " status=" + status});
}
