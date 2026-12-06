/**
 * DeepSeek Harness (`@deepseek-ai/dsh-tool-workflow`) 4-Worker Sliding-Window Pool Script (v2 — 500 Projects)
 *
 * Passed as the `script` body to the `workflow` tool by the Master Orchestrator per wave (25 tasks/wave).
 * Expects `args`:
 *   - workspaceRoot: string
 *   - prefix: string          (verbatim IMMUTABLE_PREFIX from prompts/02_dsh_subagent_worker_prompt.md)
 *   - tasks: Array<object>    (pending wave tasks, recommended 25 per wave -> 20 waves for 500 projects)
 *   - concurrency: number     (4)
 *   - resultSchema: object    (optional JSON Schema override)
 *
 * Throughput guarantees:
 *   1. Exact 4-worker sliding window: ZERO cross-language or cross-task barrier idle time.
 *   2. Fresh cold-start `agent()` per task: ZERO context rot across 500 projects.
 *   3. Byte-identical `args.prefix`: maximizes DeepSeek API automatic prefix KV-cache hit rate.
 *   4. Sandbox-safe pure JS: no host fs dependency inside the workflow VM.
 */

const tasks = Array.isArray(args.tasks) ? args.tasks : [];
const concurrency = Math.max(1, Math.min(Number(args.concurrency || 4), tasks.length || 1));
const workspaceRoot = args.workspaceRoot;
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
    wm_candidate_sites: {
      type: "object",
      properties: {
        py: { type: "integer" },
        js: { type: "integer" },
        cpp: { type: "integer" },
        c: { type: "integer" }
      }
    },
    repair_rounds: { type: "integer" },
    notes: { type: "string" }
  },
  required: ["task_id", "status", "target_dir", "langs_passed", "langs_failed"]
};

await phase(`Wave execution: ${tasks.length} tasks across ${concurrency} concurrent subagents`);

let cursor = 0;
const results = new Array(tasks.length);

function buildTaskPrompt(task) {
  return [
    prefix,
    "",
    "[TASK PAYLOAD]",
    `WORKSPACE_ROOT: ${workspaceRoot}`,
    `TARGET_DIR: projects/${task.task_id}`,
    "TASK_JSON:",
    JSON.stringify(task, null, 2),
    "Execute the 4-Turn Protocol now and return the strict JSON result."
  ].join("\n");
}

async function runWorker(workerId) {
  while (cursor < tasks.length) {
    const idx = cursor++;
    const task = tasks[idx];
    const t0 = Date.now();
    log(`[W${workerId}] (${idx + 1}/${tasks.length}) START ${task.task_id}`);

    const res = await agent(buildTaskPrompt(task), { schema: resultSchema });
    const elapsedSec = Number(((Date.now() - t0) / 1000).toFixed(1));

    if (!res) {
      results[idx] = {
        task_id: task.task_id,
        status: "ERROR",
        target_dir: `projects/${task.task_id}`,
        cases_total: 0,
        langs_passed: [],
        langs_failed: ["py", "js", "cpp", "c"],
        wm_candidate_sites: { py: 0, js: 0, cpp: 0, c: 0 },
        repair_rounds: 0,
        elapsed_sec: elapsedSec,
        notes: "Subagent terminated without returning a valid structured result"
      };
    } else {
      results[idx] = { ...res, elapsed_sec: elapsedSec };
    }

    log(
      `[W${workerId}] (${idx + 1}/${tasks.length}) DONE ${task.task_id} -> ` +
      `${results[idx].status} (${elapsedSec}s, cases=${results[idx].cases_total || 0}, ` +
      `passed=${(results[idx].langs_passed || []).join(",")})`
    );
  }
}

await parallel(
  Array.from({ length: concurrency }, (_, workerId) => () => runWorker(workerId))
);

const passCount = results.filter((r) => r && r.status === "PASS").length;
const partialCount = results.filter((r) => r && r.status === "PARTIAL_FAIL").length;
const errorCount = results.filter((r) => !r || r.status === "ERROR").length;

await phase(`Wave completed: PASS=${passCount}, PARTIAL_FAIL=${partialCount}, ERROR=${errorCount}`);

return {
  wave_total: tasks.length,
  pass_count: passCount,
  partial_fail_count: partialCount,
  error_count: errorCount,
  results
};
