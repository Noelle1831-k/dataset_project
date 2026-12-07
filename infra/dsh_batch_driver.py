#!/usr/bin/env python3
"""
Ephemeral Single-Task Multi-Worker DeepSeek Harness (`dsh`) Batch Code-Data Dispatcher.

Runs up to `--concurrency` (e.g. 8) tasks in parallel using strictly ONE-SHOT
ephemeral workers (`worker-001` .. `worker-500`):
  - Every task spawns a brand-new dedicated OS thread + fresh cold-start `dsh --profile headless` process.
  - Once that single task completes, the worker retires permanently (`workers_retired += 1`),
    its `dsh` process group is terminated, and it is NEVER reused for any other task.

Key engineering guarantees:
  1. Max `--concurrency` (default 8) parallel tasks via `BoundedSemaphore` with zero cross-language barriers.
  2. Strict 1-task-per-worker lifecycle: zero worker reuse across tasks, zero context rot.
  3. Byte-identical KV-cache-optimized IMMUTABLE_PREFIX piped via stdin.
  4. Independent post-generation verification via `infra/smoke_runner.py --all-langs --audit-wm`
     (never trusts LLM self-reporting alone!).
  5. Optional automatic targeted repair pass (`--max-retries`) feeding exact failure
     JSON from `smoke_runner.py` into a brand-new cold-start `dsh` invocation.
  6. 100% crash-safe checkpointing (`--status-file`), per-task logs (`--log-dir`),
     and real-time progress JSON (`--progress-file`).
"""

from __future__ import annotations

import argparse
import json
import os
import re
import signal
import subprocess
import sys
import threading
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

DEFAULT_DSH_BIN = "/Applications/DeepSeek Harness.app/Contents/Resources/runtime/cli/bin/dsh"


def extract_immutable_prefix(prompt_md_path: Path) -> str:
    text = prompt_md_path.read_text(encoding="utf-8")
    m = re.search(r"## PART 1: `IMMUTABLE_PREFIX`.*?```text\n(.*?)\n```", text, flags=re.S)
    if not m:
        raise ValueError(f"Could not locate IMMUTABLE_PREFIX ```text block in {prompt_md_path}")
    return m.group(1).strip()


def load_queue(queue_path: Path) -> list[dict[str, Any]]:
    tasks: list[dict[str, Any]] = []
    with queue_path.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line:
                tasks.append(json.loads(line))
    return tasks


def load_completed_ids(status_path: Path, min_primary_files: int = 8) -> set[str]:
    done: set[str] = set()
    if not status_path.is_file():
        return done
    with status_path.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            try:
                row = json.loads(line)
                if row.get("status") == "PASS":
                    pf = row.get("substantive_primary_files") or {}
                    if len(pf) == 4 and all(int(v) >= min_primary_files for v in pf.values()):
                        done.add(str(row["task_id"]))
            except json.JSONDecodeError:
                continue
    return done


def build_worker_prompt(
    prefix: str,
    workspace_root: Path,
    task: dict[str, Any],
    projects_rel: str = "projects",
    repair_context: str = "",
) -> str:
    payload = {
        "task_id": task["task_id"],
        "source": task.get("source", "SRDD"),
        "category": task.get("category", "General"),
        "subcategory": task.get("subcategory", "General"),
        "name": task.get("name", task["task_id"]),
        "raw_description": task.get("raw_description", ""),
        "cli_adaptation_hint": task.get("cli_adaptation_hint", ""),
        "tier": task.get("tier", 1),
    }
    target_rel = f"{projects_rel}/{task['task_id']}"
    parts = [
        prefix,
        "",
        "[TASK PAYLOAD]",
        f"WORKSPACE_ROOT: {workspace_root}",
        f"TARGET_DIR: {target_rel}",
        f"IMPORTANT ISOLATION RULE: ONLY create or modify files inside `{target_rel}/`. Never read or touch any other project directory (especially `projects/` or `projects_model_b/`) or `infra/` scripts.",
        "TASK_JSON:",
        json.dumps(payload, ensure_ascii=False, indent=2),
    ]
    if repair_context:
        parts += [
            "",
            "[TARGETED REPAIR MODE]",
            "An existing partial implementation is already in TARGET_DIR, but independent verification failed.",
            "Fix ONLY the failing language(s) / missing files / <8 substantive primary files / low case count (< 18 cases) shown below, WITHOUT weakening tests:",
            repair_context,
            f"Re-run `python3 infra/smoke_runner.py --project {target_rel} --all-langs --audit-wm` until `all_passed: true`, then return the strict JSON result.",
        ]
    else:
        parts.append("Execute the Phases A–F Protocol now and return the strict JSON result.")
    return "\n".join(parts)


def run_independent_gate(
    workspace_root: Path,
    task_id: str,
    min_cases: int,
    min_primary_files: int = 8,
    projects_rel: str = "projects",
) -> dict[str, Any]:
    proj_dir = workspace_root / projects_rel / task_id
    if not proj_dir.is_dir():
        return {"verified_pass": False, "reason": "missing_project_dir", "gate": None}

    proc = subprocess.run(
        [
            sys.executable,
            str(workspace_root / "infra" / "smoke_runner.py"),
            "--project",
            str(proj_dir),
            "--all-langs",
            "--audit-wm",
            "--min-primary-files",
            str(min_primary_files),
        ],
        cwd=workspace_root,
        capture_output=True,
        text=True,
        timeout=120,
    )
    try:
        gate = json.loads(proc.stdout)
    except json.JSONDecodeError:
        return {
            "verified_pass": False,
            "reason": f"runner_output_not_json: {(proc.stderr or proc.stdout)[:400]}",
            "gate": None,
        }

    langs = gate.get("languages") or {}
    cases_per_lang = int(gate.get("cases_total", 0)) // max(1, len(langs))
    all_passed = bool(gate.get("all_passed"))
    langs_passed = [lg for lg, info in langs.items() if info.get("verdict") == "AC"]
    langs_failed = [lg for lg, info in langs.items() if info.get("verdict") != "AC"]
    wm_sites = {lg: info.get("wm_candidate_sites", 0) for lg, info in langs.items()}
    wm_fams = {lg: info.get("wm_active_families", 0) for lg, info in langs.items()}
    locs = {lg: info.get("loc", 0) for lg, info in langs.items()}
    prim_files = {lg: info.get("substantive_primary_files", 0) for lg, info in langs.items()}

    if all_passed and len(langs_passed) == 4 and cases_per_lang >= min_cases:
        return {
            "verified_pass": True,
            "reason": "ok",
            "cases_per_lang": cases_per_lang,
            "langs_passed": langs_passed,
            "langs_failed": langs_failed,
            "wm_sites": wm_sites,
            "wm_families": wm_fams,
            "locs": locs,
            "substantive_primary_files": prim_files,
            "gate": gate,
        }

    reason_parts = []
    if not all_passed:
        reason_parts.append(f"failed_langs={langs_failed}")
    if cases_per_lang < min_cases:
        reason_parts.append(f"cases_per_lang={cases_per_lang}<{min_cases}")
    return {
        "verified_pass": False,
        "reason": "; ".join(reason_parts) or "gate_failed",
        "cases_per_lang": cases_per_lang,
        "langs_passed": langs_passed,
        "langs_failed": langs_failed,
        "wm_sites": wm_sites,
        "wm_families": wm_fams,
        "locs": locs,
        "substantive_primary_files": prim_files,
        "gate": gate,
    }


def invoke_dsh_once(
    dsh_bin: str,
    patch_path: Path,
    workspace_root: Path,
    prompt_text: str,
    timeout_sec: int,
    log_path: Path,
    append_log: bool = False,
    on_event: Any = None,
    max_steps: int = 35,
    step_idle_timeout_sec: int = 240,
) -> dict[str, Any]:
    cmd = [
        dsh_bin,
        "--profile",
        "headless",
        "--patch",
        str(patch_path),
        "--permission-mode",
        "workspace-write",
        "--approval-policy",
        "never",
        "--json",
        "-",
    ]
    t0 = time.perf_counter()
    mode = "a" if append_log else "w"
    timed_out = False
    idle_timed_out = False
    step_capped = False
    steps = 0
    cache_read_total = 0
    output_tokens_total = 0
    session_id = ""
    last_activity = [time.perf_counter()]
    stop_monitor = threading.Event()

    try:
        proc = subprocess.Popen(
            cmd,
            cwd=workspace_root,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            bufsize=1,
            start_new_session=True,
        )
        assert proc.stdin is not None and proc.stdout is not None
        proc.stdin.write(prompt_text)
        proc.stdin.close()

        def _kill_proc() -> None:
            try:
                os.killpg(proc.pid, signal.SIGKILL)
            except OSError:
                try:
                    proc.kill()
                except OSError:
                    pass

        def _watchdog() -> None:
            nonlocal timed_out
            timed_out = True
            _kill_proc()

        def _idle_watchdog() -> None:
            nonlocal idle_timed_out
            while not stop_monitor.wait(5.0):
                if step_idle_timeout_sec > 0 and (time.perf_counter() - last_activity[0]) >= step_idle_timeout_sec:
                    idle_timed_out = True
                    _kill_proc()
                    return

        timer = threading.Timer(timeout_sec, _watchdog)
        timer.daemon = True
        timer.start()
        idle_thread = threading.Thread(target=_idle_watchdog, daemon=True)
        idle_thread.start()
        try:
            with log_path.open(mode, encoding="utf-8") as lf:
                lf.write(f"=== DSH STREAM START ({datetime.now(timezone.utc).isoformat()}) ===\n")
                lf.flush()
                for line in proc.stdout:
                    lf.write(line)
                    lf.flush()
                    s = line.strip()
                    if s.startswith("{") and s.endswith("}"):
                        try:
                            ev = json.loads(s)
                            et = ev.get("type")
                            if et == "session" and ev.get("sessionId"):
                                session_id = str(ev.get("sessionId"))
                            elif et == "status" and ev.get("phase") == "step_end":
                                last_activity[0] = time.perf_counter()
                                steps = int(ev.get("step", steps))
                                usage = ev.get("usage") or {}
                                cache_read_total += int(usage.get("cacheReadTokens", 0))
                                output_tokens_total += int(usage.get("outputTokens", 0))
                                if on_event:
                                    on_event(steps=steps, last_tool="step_end", cache_read=cache_read_total, session_id=session_id)
                                if max_steps > 0 and steps >= max_steps:
                                    step_capped = True
                                    lf.write(f"=== DSH MAX_STEPS CAP HIT ({steps} >= {max_steps}) ===\n")
                                    lf.flush()
                                    _kill_proc()
                                    break
                            elif et == "tool_call":
                                last_activity[0] = time.perf_counter()
                                if on_event:
                                    on_event(steps=steps + 1, last_tool=str(ev.get("tool", "?")), cache_read=cache_read_total, session_id=session_id)
                        except json.JSONDecodeError:
                            pass
            proc.wait(timeout=10)
        finally:
            stop_monitor.set()
            timer.cancel()
            # Ensure ephemeral process group is completely terminated after single use
            _kill_proc()

        elapsed = round(time.perf_counter() - t0, 2)
        with log_path.open("a", encoding="utf-8") as lf:
            lf.write(
                f"=== DSH STREAM END (rc={proc.returncode}, session={session_id}, timed_out={timed_out}, idle_timed_out={idle_timed_out}, step_capped={step_capped}, "
                f"elapsed={elapsed}s, steps={steps}, out_tok={output_tokens_total}, cache_read={cache_read_total}) ===\n"
            )
        return {
            "timed_out": timed_out,
            "idle_timed_out": idle_timed_out,
            "step_capped": step_capped,
            "returncode": proc.returncode,
            "session_id": session_id,
            "elapsed_sec": elapsed,
            "steps": steps,
            "output_tokens": output_tokens_total,
            "cache_read_tokens": cache_read_total,
        }
    except Exception as exc:
        stop_monitor.set()
        elapsed = round(time.perf_counter() - t0, 2)
        with log_path.open("a", encoding="utf-8") as lf:
            lf.write(f"\n=== DSH LAUNCH EXCEPTION: {exc} ===\n")
        return {
            "timed_out": timed_out,
            "idle_timed_out": idle_timed_out,
            "step_capped": step_capped,
            "returncode": -1,
            "session_id": session_id,
            "elapsed_sec": elapsed,
            "steps": steps,
            "output_tokens": output_tokens_total,
            "cache_read_tokens": cache_read_total,
        }


def process_one_task(
    worker_id: str,
    task: dict[str, Any],
    prefix: str,
    workspace_root: Path,
    dsh_bin: str,
    patch_path: Path,
    log_dir: Path,
    timeout_sec: int,
    max_retries: int,
    min_cases: int,
    on_event: Any = None,
    max_steps: int = 35,
    min_primary_files: int = 8,
    projects_rel: str = "projects",
    step_idle_timeout_sec: int = 240,
) -> dict[str, Any]:
    task_id = task["task_id"]
    log_path = log_dir / f"{task_id}.jsonl"
    t_start = time.perf_counter()

    # Fast check: if directory already exists and passes gate, skip invoking LLM!
    pre = run_independent_gate(workspace_root, task_id, min_cases, min_primary_files, projects_rel=projects_rel)
    if pre["verified_pass"]:
        return {
            "task_id": task_id,
            "category": task.get("category", "Unknown"),
            "status": "PASS",
            "worker": worker_id,
            "session_ids": [],
            "attempts": 0,
            "elapsed_sec": round(time.perf_counter() - t_start, 2),
            "cases_per_lang": pre["cases_per_lang"],
            "langs_passed": pre["langs_passed"],
            "langs_failed": [],
            "wm_sites": pre["wm_sites"],
            "wm_families": pre["wm_families"],
            "locs": pre["locs"],
            "substantive_primary_files": pre["substantive_primary_files"],
            "notes": "already_verified_on_disk",
            "timestamp_utc": datetime.now(timezone.utc).isoformat(),
        }

    repair_context = ""
    if pre.get("gate") is not None and (pre.get("cases_per_lang", 0) >= min_cases or (pre.get("langs_passed") or [])):
        gate_json = json.dumps(pre["gate"], ensure_ascii=False, indent=2)
        repair_context = f"Reason: {pre.get('reason')}\nSmoke runner output:\n{gate_json[:3000]}"

    attempts = 0
    session_ids: list[str] = []
    last_gate: dict[str, Any] = {}
    last_dsh: dict[str, Any] = {}

    for attempt in range(max_retries + 1):
        attempts = attempt + 1
        prompt = build_worker_prompt(
            prefix, workspace_root, task, projects_rel=projects_rel, repair_context=repair_context
        )
        last_dsh = invoke_dsh_once(
            dsh_bin=dsh_bin,
            patch_path=patch_path,
            workspace_root=workspace_root,
            prompt_text=prompt,
            timeout_sec=timeout_sec,
            log_path=log_path,
            append_log=(attempt > 0),
            on_event=on_event,
            max_steps=max_steps,
            step_idle_timeout_sec=step_idle_timeout_sec,
        )
        if last_dsh.get("session_id"):
            session_ids.append(str(last_dsh["session_id"]))
        last_gate = run_independent_gate(
            workspace_root, task_id, min_cases, min_primary_files, projects_rel=projects_rel
        )
        if last_gate["verified_pass"]:
            return {
                "task_id": task_id,
                "category": task.get("category", "Unknown"),
                "status": "PASS",
                "worker": worker_id,
                "session_ids": session_ids,
                "attempts": attempts,
                "elapsed_sec": round(time.perf_counter() - t_start, 2),
                "cases_per_lang": last_gate["cases_per_lang"],
                "langs_passed": last_gate["langs_passed"],
                "langs_failed": [],
                "wm_sites": last_gate["wm_sites"],
                "wm_families": last_gate["wm_families"],
                "locs": last_gate["locs"],
                "substantive_primary_files": last_gate["substantive_primary_files"],
                "notes": "verified_ok",
                "timestamp_utc": datetime.now(timezone.utc).isoformat(),
            }
        # Prepare concise targeted repair context for retry
        gate_json = json.dumps(last_gate.get("gate"), ensure_ascii=False, indent=2) if last_gate.get("gate") else last_gate.get("reason", "")
        repair_context = f"Reason: {last_gate.get('reason')}\nSmoke runner output:\n{gate_json[:3000]}"

    status = "PARTIAL_FAIL" if (last_gate.get("langs_passed") or []) else "ERROR"
    return {
        "task_id": task_id,
        "category": task.get("category", "Unknown"),
        "status": status,
        "worker": worker_id,
        "session_ids": session_ids,
        "attempts": attempts,
        "elapsed_sec": round(time.perf_counter() - t_start, 2),
        "cases_per_lang": last_gate.get("cases_per_lang", 0),
        "langs_passed": last_gate.get("langs_passed", []),
        "langs_failed": last_gate.get("langs_failed", ["py", "js", "cpp", "c"]),
        "wm_sites": last_gate.get("wm_sites", {}),
        "wm_families": last_gate.get("wm_families", {}),
        "locs": last_gate.get("locs", {}),
        "substantive_primary_files": last_gate.get("substantive_primary_files", {}),
        "notes": f"{last_gate.get('reason', 'unknown')} | dsh_rc={last_dsh.get('returncode')} timeout={last_dsh.get('timed_out')}",
        "timestamp_utc": datetime.now(timezone.utc).isoformat(),
    }


def git_sync_verified_batch(
    workspace_root: Path,
    task_ids: list[str],
    total_pass: int,
    projects_rel: str = "projects",
    status_rel: str = "reports/generation_status.jsonl",
    progress_rel: str = "reports/live_progress.json",
    cohort_label: str = "dataset",
    extra_paths: list[str] | None = None,
) -> bool:
    if not (workspace_root / ".git").is_dir():
        return False
    paths_to_add = [f"{projects_rel}/{tid}" for tid in task_ids if (workspace_root / projects_rel / tid).is_dir()]
    paths_to_add += [status_rel, progress_rel]
    if extra_paths:
        paths_to_add += extra_paths
    existing = [p for p in paths_to_add if (workspace_root / p).exists()]
    if not existing:
        return False
    try:
        subprocess.run(["git", "add", "--", *existing], cwd=workspace_root, check=True, capture_output=True, text=True, timeout=60)
        diff_check = subprocess.run(["git", "diff", "--cached", "--quiet"], cwd=workspace_root, timeout=30)
        if diff_check.returncode == 0:
            return True
        msg = f"feat({cohort_label}): add {len(task_ids)} verified 4-lang projects (total {total_pass}/500 PASS)"
        if extra_paths and not task_ids:
            msg = f"chore({cohort_label}): update global baseline evaluation report ({total_pass}/500 PASS)"
        subprocess.run(["git", "commit", "-m", msg], cwd=workspace_root, check=True, capture_output=True, text=True, timeout=60)
        push = subprocess.run(["git", "push", "origin", "main"], cwd=workspace_root, capture_output=True, text=True, timeout=180)
        if push.returncode != 0:
            print(f"[GIT-SYNC] push warning: {(push.stderr or push.stdout)[:300]}", flush=True)
            return False
        print(f"[GIT-SYNC] pushed {cohort_label} batch ({len(task_ids)} projects, total_pass={total_pass}) -> origin/main", flush=True)
        return True
    except Exception as exc:
        print(f"[GIT-SYNC] error: {exc}", flush=True)
        return False


def main() -> int:
    parser = argparse.ArgumentParser(description="Multi-Worker DeepSeek Harness Batch Code-Data Driver")
    parser.add_argument("--workspace", type=Path, default=Path.cwd(), help="dsh-code-factory root directory")
    parser.add_argument("--queue", type=Path, default=Path("tasks/tasks_queue_500.jsonl"), help="Task queue JSONL")
    parser.add_argument("--projects-dir", type=str, default="projects", help="Relative output projects dir (e.g. projects or projects_model_b)")
    parser.add_argument("--prompt-file", type=Path, default=Path("prompts/02_dsh_subagent_worker_prompt.md"), help="Worker prompt markdown file")
    parser.add_argument("--log-dir", type=Path, default=Path("reports/worker_logs"), help="Streaming worker JSONL logs directory")
    parser.add_argument("--eval-out", type=Path, default=Path("reports/baseline_eval"), help="Final baseline eval report directory")
    parser.add_argument("--cohort-label", type=str, default="dataset", help="Commit scope label (e.g. dataset or model_b)")
    parser.add_argument("--dsh-bin", type=str, default=DEFAULT_DSH_BIN, help="Path to dsh CLI binary")
    parser.add_argument("--patch", type=Path, default=Path("infra/dsh_model_patch.yml"), help="dsh --patch overlay")
    parser.add_argument("--concurrency", type=int, default=4, help="Parallel dsh subagent workers (default: 4)")
    parser.add_argument("--limit", type=int, default=0, help="Process at most N pending tasks (0 = all)")
    parser.add_argument("--task-timeout", type=int, default=480, help="Per-attempt wall timeout in seconds")
    parser.add_argument("--step-idle-timeout", type=int, default=240, help="Kill stalled dsh process if zero step/tool progress for N seconds")
    parser.add_argument("--stagger-sec", type=float, default=2.0, help="Delay in seconds between initial concurrent worker launches to avoid LB bursts")
    parser.add_argument("--max-steps", type=int, default=35, help="Hard cap on LLM steps per attempt (0 = unlimited)")
    parser.add_argument("--max-retries", type=int, default=1, help="Automatic targeted repair retries on failure")
    parser.add_argument("--min-cases", type=int, default=18, help="Minimum verified test cases per language")
    parser.add_argument("--min-primary-files", type=int, default=8, help="Minimum substantive primary (.py/.js/.c/.cpp) files per language")
    parser.add_argument("--git-push-every", type=int, default=10, help="Commit & push verified PASS projects every N passes (0 = off)")
    parser.add_argument("--final-eval", action="store_true", help="Run global smoke_runner.py baseline eval at end and push")
    parser.add_argument("--status-file", type=Path, default=Path("reports/generation_status.jsonl"))
    parser.add_argument("--progress-file", type=Path, default=Path("reports/live_progress.json"))
    args = parser.parse_args()

    ws = args.workspace.resolve()
    projects_rel = args.projects_dir.strip("/")
    queue_path = (ws / args.queue) if not args.queue.is_absolute() else args.queue
    prompt_path = (ws / args.prompt_file) if not args.prompt_file.is_absolute() else args.prompt_file
    patch_path = (ws / args.patch) if not args.patch.is_absolute() else args.patch
    status_path = (ws / args.status_file) if not args.status_file.is_absolute() else args.status_file
    progress_path = (ws / args.progress_file) if not args.progress_file.is_absolute() else args.progress_file
    log_dir = (ws / args.log_dir) if not args.log_dir.is_absolute() else args.log_dir
    eval_out = (ws / args.eval_out) if not args.eval_out.is_absolute() else args.eval_out
    status_rel = str(status_path.relative_to(ws))
    progress_rel = str(progress_path.relative_to(ws))
    eval_rel = str(eval_out.relative_to(ws))

    (ws / projects_rel).mkdir(parents=True, exist_ok=True)
    status_path.parent.mkdir(parents=True, exist_ok=True)
    log_dir.mkdir(parents=True, exist_ok=True)

    prefix = extract_immutable_prefix(prompt_path)
    all_tasks = load_queue(queue_path)
    already_done = load_completed_ids(status_path, min_primary_files=args.min_primary_files)
    pending = [t for t in all_tasks if t["task_id"] not in already_done]
    if args.limit > 0:
        pending = pending[: args.limit]

    print(
        f"[DSH-DRIVER] mode=ephemeral_single_task total_queue={len(all_tasks)} already_pass={len(already_done)} "
        f"pending_this_run={len(pending)} max_concurrency={args.concurrency}",
        flush=True,
    )
    if not pending:
        print("[DSH-DRIVER] Nothing pending — all queued tasks already PASS!", flush=True)
        return 0

    lock = threading.Lock()
    git_lock = threading.Lock()
    pending_git_pass: list[str] = []
    sem = threading.BoundedSemaphore(args.concurrency)
    stats = {
        "started_at_utc": datetime.now(timezone.utc).isoformat(),
        "worker_mode": "ephemeral_single_task",
        "max_concurrency": args.concurrency,
        "workers_spawned": 0,
        "workers_retired": 0,
        "total_queue": len(all_tasks),
        "already_pass_before_run": len(already_done),
        "target_this_run": len(pending),
        "completed_this_run": 0,
        "pass_this_run": 0,
        "partial_fail_this_run": 0,
        "error_this_run": 0,
        "active_tasks": {},
        "avg_sec_per_task": 0.0,
        "eta_minutes": 0.0,
    }
    run_t0 = time.perf_counter()

    def write_progress() -> None:
        elapsed = time.perf_counter() - run_t0
        done_n = stats["completed_this_run"]
        if done_n > 0:
            wall_per_task = elapsed / done_n
            remaining = stats["target_this_run"] - done_n
            stats["avg_sec_per_task"] = round(wall_per_task, 1)
            stats["eta_minutes"] = round((remaining * wall_per_task) / 60.0, 1)
        stats["updated_at_utc"] = datetime.now(timezone.utc).isoformat()
        tmp = progress_path.with_suffix(".tmp")
        tmp.write_text(json.dumps(stats, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
        tmp.replace(progress_path)

    write_progress()

    def run_ephemeral_worker(worker_id: str, seq: int, task: dict[str, Any]) -> None:
        """One-shot ephemeral worker: executes strictly ONE task, then retires permanently."""
        try:
            with lock:
                stats["workers_spawned"] += 1
                stats["active_tasks"][worker_id] = {
                    "task_id": task["task_id"],
                    "seq": f"{seq}/{len(pending)}",
                    "started_at": datetime.now(timezone.utc).isoformat(),
                }
                write_progress()
            print(f"[{worker_id}] SPAWN ({seq}/{len(pending)}) {task['task_id']}", flush=True)

            def _on_ev(steps: int, last_tool: str, cache_read: int, session_id: str = "") -> None:
                with lock:
                    cur = stats["active_tasks"].get(worker_id)
                    if cur:
                        cur["steps"] = steps
                        cur["last_tool"] = last_tool
                        cur["cache_read_tokens"] = cache_read
                        if session_id:
                            cur["session_id"] = session_id
                        write_progress()

            res = process_one_task(
                worker_id=worker_id,
                task=task,
                prefix=prefix,
                workspace_root=ws,
                dsh_bin=args.dsh_bin,
                patch_path=patch_path,
                log_dir=log_dir,
                timeout_sec=args.task_timeout,
                max_retries=args.max_retries,
                min_cases=args.min_cases,
                on_event=_on_ev,
                max_steps=args.max_steps,
                min_primary_files=args.min_primary_files,
                projects_rel=projects_rel,
                step_idle_timeout_sec=args.step_idle_timeout,
            )
            batch_to_push: list[str] = []
            total_pass_now = 0
            with lock:
                with status_path.open("a", encoding="utf-8") as sf:
                    sf.write(json.dumps(res, ensure_ascii=False) + "\n")
                stats["completed_this_run"] += 1
                stats["workers_retired"] += 1
                if res["status"] == "PASS":
                    stats["pass_this_run"] += 1
                    if args.git_push_every > 0:
                        pending_git_pass.append(res["task_id"])
                        if len(pending_git_pass) >= args.git_push_every:
                            batch_to_push = list(pending_git_pass)
                            pending_git_pass.clear()
                            total_pass_now = stats["already_pass_before_run"] + stats["pass_this_run"]
                elif res["status"] == "PARTIAL_FAIL":
                    stats["partial_fail_this_run"] += 1
                else:
                    stats["error_this_run"] += 1
                stats["active_tasks"].pop(worker_id, None)
                write_progress()
            print(
                f"[{worker_id}] RETIRE ({stats['completed_this_run']}/{len(pending)}) {res['task_id']} "
                f"status={res['status']} elapsed={res['elapsed_sec']}s cases={res['cases_per_lang']} "
                f"wm_sites={res['wm_sites']} notes={res['notes'][:80]}",
                flush=True,
            )
            if batch_to_push:
                with git_lock:
                    git_sync_verified_batch(
                        ws,
                        batch_to_push,
                        total_pass_now,
                        projects_rel=projects_rel,
                        status_rel=status_rel,
                        progress_rel=progress_rel,
                        cohort_label=args.cohort_label,
                    )
        finally:
            sem.release()

    # Dispatch 1 dedicated ephemeral OS thread + 1 fresh dsh process per task, capped at `concurrency` in flight
    threads: list[threading.Thread] = []
    for idx, task in enumerate(pending, 1):
        sem.acquire()
        if args.stagger_sec > 0 and idx > 1 and idx <= args.concurrency:
            time.sleep(args.stagger_sec)
        worker_id = f"worker-{idx:03d}"
        t = threading.Thread(
            target=run_ephemeral_worker,
            args=(worker_id, idx, task),
            name=worker_id,
            daemon=False,
        )
        t.start()
        threads.append(t)

    for t in threads:
        t.join()

    total_pass_final = stats["already_pass_before_run"] + stats["pass_this_run"]
    if args.git_push_every > 0 and pending_git_pass:
        with git_lock:
            git_sync_verified_batch(
                ws,
                pending_git_pass,
                total_pass_final,
                projects_rel=projects_rel,
                status_rel=status_rel,
                progress_rel=progress_rel,
                cohort_label=args.cohort_label,
            )
            pending_git_pass.clear()

    if args.final_eval:
        print(f"[DSH-DRIVER] Running final global smoke_runner.py --root {projects_rel} --all-langs --audit-wm ...", flush=True)
        subprocess.run(
            [
                sys.executable,
                str(ws / "infra" / "smoke_runner.py"),
                "--root",
                str(ws / projects_rel),
                "--all-langs",
                "--audit-wm",
                "--workers",
                "8",
                "--min-primary-files",
                str(args.min_primary_files),
                "--out",
                str(eval_out),
            ],
            cwd=ws,
            check=False,
        )
        if args.git_push_every > 0:
            with git_lock:
                git_sync_verified_batch(
                    ws,
                    [],
                    total_pass_final,
                    projects_rel=projects_rel,
                    status_rel=status_rel,
                    progress_rel=progress_rel,
                    cohort_label=args.cohort_label,
                    extra_paths=[
                        f"{eval_rel}/summary.md",
                        f"{eval_rel}/summary.json",
                        f"{eval_rel}/per_project.csv",
                    ],
                )

    total_wall = round(time.perf_counter() - run_t0, 1)
    print(
        f"[DSH-DRIVER] FINISHED in {total_wall}s | PASS={stats['pass_this_run']} "
        f"PARTIAL_FAIL={stats['partial_fail_this_run']} ERROR={stats['error_this_run']}",
        flush=True,
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
