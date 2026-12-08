const domain = require("./domain");
const lexer = require("./lexer");

function failure(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}

function success(lines) {
  return { ok: true, lines };
}

function createOperations(registry, journal) {
  function register(args) {
    if (lexer.rejectExtra(args, ["id", "lang", "segments", "chars"]) ||
        lexer.requireKeys(args, ["id", "lang", "segments", "chars"])) {
      return failure("ARG");
    }
    const jobId = lexer.parseId(args.id);
    const lang = lexer.parseLang(args.lang);
    const segments = lexer.parseUint(args.segments, 100000);
    const chars = lexer.parseUint(args.chars, 10000000);
    if (jobId === undefined || lang === undefined || segments === undefined ||
        chars === undefined || segments < 1) {
      return failure("ARG");
    }
    if (registry.has(jobId)) {
      return failure("EXISTS");
    }
    const job = domain.createJob(jobId, lang, segments, chars);
    registry.add(job);
    journal.record(jobId, null, "REGISTER");
    return success([`OK REGISTER id=${jobId} lang=${lang} status=PENDING total=${segments}`]);
  }

  function update(args) {
    if (lexer.rejectExtra(args, ["id", "progress", "quality"]) ||
        lexer.requireKeys(args, ["id"])) {
      return failure("ARG");
    }
    const jobId = lexer.parseId(args.id);
    if (jobId === undefined) {
      return failure("ARG");
    }
    if (args.progress === undefined && args.quality === undefined) {
      return failure("ARG");
    }
    const job = registry.get(jobId);
    if (job === undefined) {
      return failure("NOTFOUND");
    }
    if (job.status === domain.FINALIZED) {
      return failure("STATE");
    }
    let progress = job.translated;
    let quality = job.quality;
    if (args.progress !== undefined) {
      const parsedProgress = lexer.parseUint(args.progress, job.total);
      if (parsedProgress === undefined || parsedProgress > job.total) {
        return failure("ARG");
      }
      progress = parsedProgress;
    }
    if (args.quality !== undefined) {
      const parsedQuality = lexer.parseUint(args.quality, 10000);
      if (parsedQuality === undefined) {
        return failure("ARG");
      }
      quality = parsedQuality;
    }
    journal.record(jobId, domain.snapshotJob(job), "UPDATE");
    job.translated = progress;
    job.quality = quality;
    job.attempts += 1;
    job.status = domain.deriveStatus(progress, quality, job.total);
    return success([
      `OK UPDATE id=${job.id} status=${job.status} progress=${progress} quality=${quality} attempts=${job.attempts}`,
    ]);
  }

  function finalize(args) {
    if (lexer.rejectExtra(args, ["id"]) || lexer.requireKeys(args, ["id"])) {
      return failure("ARG");
    }
    const jobId = lexer.parseId(args.id);
    if (jobId === undefined) {
      return failure("ARG");
    }
    const job = registry.get(jobId);
    if (job === undefined) {
      return failure("NOTFOUND");
    }
    if (job.status !== domain.READY) {
      return failure("STATE");
    }
    journal.record(jobId, domain.snapshotJob(job), "FINALIZE");
    job.finalScore = domain.projectedScore(job);
    job.status = domain.FINALIZED;
    return success([`OK FINALIZE id=${job.id} status=FINALIZED score=${job.finalScore}`]);
  }

  function remove(args) {
    if (lexer.rejectExtra(args, ["id"]) || lexer.requireKeys(args, ["id"])) {
      return failure("ARG");
    }
    const jobId = lexer.parseId(args.id);
    if (jobId === undefined) {
      return failure("ARG");
    }
    const job = registry.get(jobId);
    if (job === undefined) {
      return failure("NOTFOUND");
    }
    journal.record(jobId, domain.snapshotJob(job), "REMOVE");
    registry.remove(jobId);
    return success([`OK REMOVE id=${jobId} status=REMOVED`]);
  }

  function rollback(args) {
    if (lexer.rejectExtra(args, ["id", "steps"]) ||
        lexer.requireKeys(args, ["id", "steps"])) {
      return failure("ARG");
    }
    const jobId = lexer.parseId(args.id);
    const steps = lexer.parseUint(args.steps, 10);
    if (jobId === undefined || steps === undefined || steps < 1) {
      return failure("ARG");
    }
    const taken = journal.take(jobId, steps);
    if (!taken.ok) {
      return failure("HISTORY");
    }
    registry.restore(jobId, taken.before);
    const job = registry.get(jobId);
    const status = job === undefined ? "REMOVED" : job.status;
    return success([`OK ROLLBACK id=${jobId} steps=${steps} status=${status}`]);
  }

  return { register, update, finalize, remove, rollback };
}

module.exports = { createOperations };
