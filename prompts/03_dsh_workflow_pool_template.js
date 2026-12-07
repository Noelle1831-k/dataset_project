/**
 * DeepSeek Harness (`@deepseek-ai/dsh-tool-workflow`) 8-Way Ephemeral Single-Task Worker Dispatcher
 *
 * Strictly enforces:
 *   - Max 8 tasks running concurrently at any instant (semaphore-throttled).
 *   - 1 ephemeral worker = strictly 1 task (brand-new cold-start `agent()`, retired permanently after 1 task, NEVER reused).
 *   - Byte-identical `args.prefix` across all calls (maximizes DeepSeek automatic KV-cache hit rate).
 */

const tasks = Array.isArray(args.tasks) ? args.tasks : [];
const maxConcurrency = Math.max(1, Math.min(Number(args.concurrency || 8), tasks.length || 1));
const workspaceRoot = args.workspaceRoot;
const projectsDir = args.projectsDir || "projects_model_b";
const prefix = args.prefix;
const resultSchema = args.resultSchema || {
  type: "object",
  properties: {
    task_id: { type: "string" },
    status: { type: "string", enum: ["PASS", "PARTIAL_FAIL", "ERROR"] },
    target_dir: { type: "string" },
    cases_total: { type: "integer" },
    langs_passed: { type: "array", items: { type: "string" } },
    langs_failed: { type: "array", items: { type: "string" } },
    wm_candidate_sites: { type: "object" },
    repair_rounds: { type: "integer" },
    notes: { type: "string" }
  },
  required: ["task_id", "status", "target_dir", "langs_passed", "langs_failed"]
};

await phase(`Ephemeral 1-task-per-worker wave: ${tasks.length} tasks, max ${maxConcurrency} concurrent`);

function buildTaskPrompt(task) {
  return [
    prefix,
    "",
    "[TASK PAYLOAD]",
    `WORKSPACE_ROOT: ${workspaceRoot}`,
    `TARGET_DIR: ${projectsDir}/${task.task_id}`,
    "TASK_JSON:",
    JSON.stringify(task, null, 2),
    "Execute the Phases A–F Protocol now and return the strict JSON result."
  ].join("\n");
}

async function runSingleUseWorker(idx, task) {
  const workerId = `worker-${String(idx + 1).padStart(3, "0")}`;
  const t0 = Date.now();
  log(`[${workerId}] SPAWN (${idx + 1}/${tasks.length}) ${task.task_id}`);
  const res = await agent(buildTaskPrompt(task), { schema: resultSchema });
  const elapsedSec = Number(((Date.now() - t0) / 1000).toFixed(1));
  const out = res
    ? { ...res, worker: workerId, elapsed_sec: elapsedSec }
    : {
        task_id: task.task_id,
        worker: workerId,
        status: "ERROR",
        target_dir: `${projectsDir}/${task.task_id}`,
        cases_total: 0,
        langs_passed: [],
        langs_failed: ["py", "js", "cpp", "c"],
        repair_rounds: 0,
        elapsed_sec: elapsedSec,
        notes: "Ephemeral worker terminated without valid structured result"
      };
  log(`[${workerId}] RETIRE ${task.task_id} -> ${out.status} (${elapsedSec}s)`);
  return out;
}

// Launch 1 ephemeral single-task worker per task, keeping at most `maxConcurrency` active simultaneously
let nextIdx = 0;
const results = new Array(tasks.length);

async function dispatchSlot() {
  while (nextIdx < tasks.length) {
    const idx = nextIdx++;
    results[idx] = await runSingleUseWorker(idx, tasks[idx]);
  }
}

await parallel(Array.from({ length: maxConcurrency }, () => () => dispatchSlot()));

const passCount = results.filter((r) => r && r.status === "PASS").length;
const partialCount = results.filter((r) => r && r.status === "PARTIAL_FAIL").length;
const errorCount = results.filter((r) => !r || r.status === "ERROR").length;

await phase(`Wave completed: ${tasks.length} ephemeral workers retired | PASS=${passCount}, PARTIAL_FAIL=${partialCount}, ERROR=${errorCount}`);

return {
  worker_mode: "ephemeral_single_task",
  wave_total: tasks.length,
  pass_count: passCount,
  partial_fail_count: partialCount,
  error_count: errorCount,
  results
};
