#!/usr/bin/env python3
"""
Unified 4-Language (C, C++, Python, JavaScript) Smoke-Test & Experiment Eval Runner.

Capabilities:
  1. --record-oracle --project <dir>:
       Execute Python reference implementation on all test `.in` files and record
       deterministic golden `.out` files + expected exit codes.
  2. Single-project production gate (--project <dir> --all-langs):
       Static ACM/zero-dependency gate -> compile/syntax check -> run all cases ->
       return compact JSON diagnostics + exit code 0 iff 100% AC.
  3. Batch dataset / post-experiment evaluation (--root <dir> --out <report_dir>):
       Parallel build + test across all projects x languages -> generates:
       - summary.json (full micro/macro/project/verdict/perf/code metrics)
       - summary.md   (ready-to-use Markdown statistical report)
       - per_project.csv
       - per_case.jsonl
       Optional `--baseline <baseline_dir_or_summary.json>` computes deltas & regressions.

Zero external dependencies (Python 3.10+ stdlib only). Portable across macOS & Linux.
"""

from __future__ import annotations

import argparse
import csv
import difflib
import json
import math
import os
import re
import resource
import shutil
import statistics
import subprocess
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

# Optional sibling module for CLLMark-aligned transformable-node density audit
_INFRA_DIR = Path(__file__).resolve().parent
if str(_INFRA_DIR) not in sys.path:
    sys.path.insert(0, str(_INFRA_DIR))
try:
    import watermark_audit as _wm_audit
except Exception:
    _wm_audit = None

ALL_LANGS = ("py", "js", "cpp", "c")

# Banned third-party / UI / network / non-ACM dependencies per language
BANNED_PATTERNS: dict[str, list[tuple[str, re.Pattern[str]]]] = {
    "py": [
        ("GUI/Media", re.compile(r"^\s*(?:import|from)\s+(?:tkinter|pygame|PyQt\d*|PySide\d*|wx|kivy|cv2|PIL|matplotlib|seaborn)\b", re.M)),
        ("Network/Web", re.compile(r"^\s*(?:import|from)\s+(?:requests|urllib|http|socket|aiohttp|httpx|flask|django|fastapi|tornado|websocket)\b", re.M)),
        ("Heavy3rdParty", re.compile(r"^\s*(?:import|from)\s+(?:numpy|pandas|scipy|torch|tensorflow|sklearn|sqlalchemy|sqlite3)\b", re.M)),
    ],
    "js": [
        ("Network/Web", re.compile(r"""(?:require\(\s*['"](?:http|https|net|dgram|tls|dns|axios|node-fetch|express|ws|socket\.io)['"]\s*\)|\bfetch\s*\()""")),
        ("GUI/DOM", re.compile(r"""(?:require\(\s*['"](?:electron|canvas|puppeteer|playwright)['"]\s*\)|\bdocument\.|\bwindow\.)""")),
        ("Heavy3rdParty", re.compile(r"""require\(\s*['"](?:lodash|ramda|moment|sqlite3|better-sqlite3|mysql|pg|mongodb)['"]\s*\)""")),
    ],
    "cpp": [
        ("GUI/Media", re.compile(r"""^\s*#\s*include\s*[<"](?:SDL|GL/|GLFW|Qt|gtk|ncurses|curses|windows\.h)""", re.M)),
        ("Network", re.compile(r"""^\s*#\s*include\s*[<"](?:sys/socket\.h|arpa/inet\.h|netdb\.h|curl/|winsock)""", re.M)),
        ("Heavy3rdParty", re.compile(r"""^\s*#\s*include\s*[<"](?:boost/|eigen|Eigen/|nlohmann/|sqlite3\.h|opencv)""", re.M)),
    ],
    "c": [
        ("GUI/Media", re.compile(r"""^\s*#\s*include\s*[<"](?:SDL|GL/|GLFW|gtk|ncurses|curses|windows\.h)""", re.M)),
        ("Network", re.compile(r"""^\s*#\s*include\s*[<"](?:sys/socket\.h|arpa/inet\.h|netdb\.h|curl/|winsock)""", re.M)),
        ("Heavy3rdParty", re.compile(r"""^\s*#\s*include\s*[<"](?:sqlite3\.h|jansson\.h|json-c/|zlib\.h|openssl/)""", re.M)),
    ],
}

SOURCE_EXTS: dict[str, tuple[str, ...]] = {
    "py": (".py",),
    "js": (".js", ".mjs", ".cjs"),
    "cpp": (".cpp", ".cc", ".cxx", ".hpp", ".hh", ".h"),
    "c": (".c", ".h"),
}

# Primary implementation extensions counted toward the >=8 code-file requirement
# (headers .h/.hpp are NOT counted; only actual implementation source files!)
PRIMARY_EXTS: dict[str, tuple[str, ...]] = {
    "py": (".py",),
    "js": (".js",),
    "cpp": (".cpp",),
    "c": (".c",),
}

MIN_PRIMARY_FILES_DEFAULT = 8
MIN_LOC_PER_PRIMARY_FILE = 20


def percentile(values: list[float], p: float) -> float:
    if not values:
        return 0.0
    xs = sorted(values)
    k = (len(xs) - 1) * (p / 100.0)
    f = math.floor(k)
    c = math.ceil(k)
    if f == c:
        return round(xs[int(k)], 3)
    return round(xs[f] + (xs[c] - xs[f]) * (k - f), 3)


def normalize_output(text: str) -> list[str]:
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    lines = [line.rstrip() for line in text.split("\n")]
    while lines and lines[-1] == "":
        lines.pop()
    return lines


def outputs_match(expected: str, actual: str, float_tol: float | None = None) -> bool:
    exp_lines = normalize_output(expected)
    act_lines = normalize_output(actual)
    if exp_lines == act_lines:
        return True
    if float_tol is None or len(exp_lines) != len(act_lines):
        return False
    for el, al in zip(exp_lines, act_lines):
        if el == al:
            continue
        etoks = el.split()
        atoks = al.split()
        if len(etoks) != len(atoks):
            return False
        for et, at in zip(etoks, atoks):
            if et == at:
                continue
            try:
                if abs(float(et) - float(at)) > float_tol:
                    return False
            except ValueError:
                return False
    return True


def make_diff_snippet(expected: str, actual: str, max_lines: int = 12) -> str:
    diff = list(
        difflib.unified_diff(
            normalize_output(expected),
            normalize_output(actual),
            fromfile="expected",
            tofile="actual",
            lineterm="",
            n=1,
        )
    )
    if len(diff) > max_lines:
        diff = diff[:max_lines] + [f"... ({len(diff) - max_lines} more diff lines)"]
    return "\n".join(diff)


def collect_source_files(lang_dir: Path, lang: str) -> list[Path]:
    src_dir = lang_dir / "src"
    search_root = src_dir if src_dir.is_dir() else lang_dir
    exts = SOURCE_EXTS[lang]
    files = [
        p for p in sorted(search_root.rglob("*"))
        if p.is_file() and p.suffix in exts and "build" not in p.parts and "node_modules" not in p.parts
    ]
    return files


def count_loc(files: list[Path], lang: str) -> int:
    loc = 0
    for fp in files:
        try:
            content = fp.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for line in content.splitlines():
            s = line.strip()
            if not s:
                continue
            if lang == "py" and s.startswith("#"):
                continue
            if lang in ("c", "cpp", "js") and (s.startswith("//") or s.startswith("/*") or s.startswith("*")):
                continue
            loc += 1
    return loc


def _strip_c_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return text


def _count_file_loc(fp: Path, lang: str) -> int:
    return count_loc([fp], lang)


def _has_real_implementation(fp: Path, lang: str) -> tuple[bool, int]:
    """Verify a primary file contains real executable logic (not an empty stub/re-export)."""
    try:
        raw = fp.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return False, 0
    loc = _count_file_loc(fp, lang)
    if loc < MIN_LOC_PER_PRIMARY_FILE:
        return False, loc

    if lang == "py":
        import ast
        try:
            tree = ast.parse(raw, filename=str(fp))
        except SyntaxError:
            return False, loc
        func_or_cls = [
            n for n in ast.walk(tree)
            if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef))
        ]
        # Must define at least 1 non-trivial function/class (not just `pass` / `...`)
        real_defs = 0
        for node in func_or_cls:
            body = getattr(node, "body", [])
            non_stub = [
                s for s in body
                if not isinstance(s, ast.Pass)
                and not (isinstance(s, ast.Expr) and isinstance(s.value, ast.Constant))
            ]
            if non_stub:
                real_defs += 1
        return real_defs >= 1, loc

    stripped = _strip_c_comments(raw)
    if lang == "js":
        has_fn = bool(
            re.search(r"\bfunction\s+\w+\s*\(", stripped)
            or re.search(r"\bclass\s+\w+\s*\{", stripped)
            or re.search(r"\b(?:const|let)\s+\w+\s*=\s*(?:\([^)]*\)|\w+)\s*=>", stripped)
        )
        return has_fn, loc

    if lang in ("c", "cpp"):
        # Look for at least one real function definition with a body `{ ... }`
        has_fn = bool(
            re.search(
                r"\b(?:[A-Za-z_]\w*(?:::[A-Za-z_]\w*)?(?:\s*<[^>{};]+>)?[\s*&]+)+[A-Za-z_]\w*(?:::[A-Za-z_]\w*)?\s*\([^;{}]*\)\s*(?:const\s*)?\{",
                stripped,
            )
        )
        return has_fn, loc

    return False, loc


def _check_module_wiring(primary_files: list[Path], lang: str) -> list[str]:
    """Verify every non-main primary module is actually imported/called (no dead orphan files)."""
    if len(primary_files) < 2:
        return []
    contents = {
        fp.stem: fp.read_text(encoding="utf-8", errors="replace")
        for fp in primary_files
    }
    orphans: list[str] = []
    for fp in primary_files:
        stem = fp.stem
        if stem == "main":
            continue
        used = False
        if lang in ("py", "js"):
            for other_stem, text in contents.items():
                if other_stem == stem:
                    continue
                if lang == "py":
                    if re.search(rf"\b(?:from|import)\s+(?:\.\s*)?{re.escape(stem)}\b", text):
                        used = True
                        break
                elif lang == "js":
                    if re.search(rf"""require\(\s*['"]\.\/{re.escape(stem)}(?:\.js)?['"]\s*\)""", text):
                        used = True
                        break
        elif lang in ("c", "cpp"):
            stripped_self = _strip_c_comments(contents[stem])
            # Collect defined non-static function or method names in this translation unit
            defs = re.findall(
                r"(?:^|\n)\s*(?!static\b)(?:[A-Za-z_]\w*(?:::[A-Za-z_]\w*)?(?:\s*<[^>{};]+>)?[\s*&]+)+([A-Za-z_]\w*(?:::[A-Za-z_]\w*)?)\s*\([^;{}]*\)\s*(?:const\s*)?\{",
                stripped_self,
            )
            call_names = {d.split("::")[-1] for d in defs if d.split("::")[-1] not in ("main", "if", "for", "while", "switch")}
            if not call_names:
                used = False
            else:
                other_blob = "\n".join(_strip_c_comments(text) for ost, text in contents.items() if ost != stem)
                for fn in call_names:
                    if re.search(rf"\b{re.escape(fn)}\s*\(", other_blob):
                        used = True
                        break
        if not used:
            orphans.append(fp.name)
    return orphans


def check_static_compliance(
    lang_dir: Path,
    lang: str,
    strict_multifile: bool = True,
    min_primary_files: int = MIN_PRIMARY_FILES_DEFAULT,
) -> dict[str, Any]:
    violations: list[str] = []
    if not lang_dir.is_dir():
        return {
            "ok": False,
            "file_count": 0,
            "primary_file_count": 0,
            "substantive_primary_files": 0,
            "loc": 0,
            "violations": [f"Missing language directory: {lang_dir}"],
        }

    files = collect_source_files(lang_dir, lang)
    primary_files = [p for p in files if p.suffix in PRIMARY_EXTS[lang] and p.name != "__init__.py"]
    loc = count_loc(files, lang)

    substantive_count = 0
    weak_files: list[str] = []
    for pf in primary_files:
        ok_impl, pf_loc = _has_real_implementation(pf, lang)
        if ok_impl:
            substantive_count += 1
        else:
            weak_files.append(f"{pf.name}({pf_loc} LOC)")

    if strict_multifile:
        if len(primary_files) < min_primary_files:
            violations.append(
                f"Expected >= {min_primary_files} primary {PRIMARY_EXTS[lang][0]} files, found {len(primary_files)}"
            )
        elif substantive_count < min_primary_files:
            violations.append(
                f"Expected >= {min_primary_files} substantive {PRIMARY_EXTS[lang][0]} files "
                f"(>={MIN_LOC_PER_PRIMARY_FILE} LOC + real function impl), found {substantive_count}; "
                f"weak/stub files: {', '.join(weak_files[:6])}"
            )
        orphans = _check_module_wiring(primary_files, lang)
        if orphans:
            violations.append(f"Unused/unimported primary modules (must be wired into app): {', '.join(orphans)}")
    if loc == 0:
        violations.append("Zero non-empty lines of code")

    if lang == "js":
        pkg_json = lang_dir / "package.json"
        if pkg_json.is_file():
            try:
                pkg = json.loads(pkg_json.read_text(encoding="utf-8"))
                deps = pkg.get("dependencies") or {}
                if deps:
                    violations.append(f"External npm dependencies forbidden: {list(deps.keys())}")
            except json.JSONDecodeError:
                violations.append("Malformed package.json")

    for fp in files:
        content = fp.read_text(encoding="utf-8", errors="replace")
        for label, pat in BANNED_PATTERNS[lang]:
            m = pat.search(content)
            if m:
                violations.append(f"{fp.name}: banned {label} dependency ({m.group(0).strip()})")

    return {
        "ok": len(violations) == 0,
        "file_count": len(files),
        "primary_file_count": len(primary_files),
        "substantive_primary_files": substantive_count,
        "loc": loc,
        "violations": violations,
    }


def build_or_check_lang(lang_dir: Path, lang: str, clean_build: bool = True) -> dict[str, Any]:
    t0 = time.perf_counter()
    if lang in ("c", "cpp"):
        makefile = lang_dir / "Makefile"
        if not makefile.is_file():
            return {
                "ok": False,
                "build_ms": 0.0,
                "warnings": 0,
                "binary_bytes": 0,
                "error": f"Missing Makefile in {lang_dir}",
            }
        cmd = ["make", "clean"] if clean_build else None
        if cmd:
            subprocess.run(cmd, cwd=lang_dir, capture_output=True, text=True, timeout=30)
        proc = subprocess.run(["make"], cwd=lang_dir, capture_output=True, text=True, timeout=60)
        elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
        combined = (proc.stdout or "") + "\n" + (proc.stderr or "")
        warnings = len(re.findall(r"\bwarning:", combined))
        binary = lang_dir / "build" / "app"
        if proc.returncode != 0 or not binary.is_file():
            return {
                "ok": False,
                "build_ms": elapsed_ms,
                "warnings": warnings,
                "binary_bytes": 0,
                "error": (proc.stderr or proc.stdout or "Build failed or ./build/app missing")[-1500:],
            }
        return {
            "ok": True,
            "build_ms": elapsed_ms,
            "warnings": warnings,
            "binary_bytes": binary.stat().st_size,
            "error": "",
        }

    if lang == "py":
        py_files = [str(p.resolve()) for p in collect_source_files(lang_dir, "py")]
        main_py = lang_dir / "src" / "main.py"
        if not main_py.is_file():
            return {"ok": False, "build_ms": 0.0, "warnings": 0, "binary_bytes": 0, "error": "Missing src/main.py"}
        proc = subprocess.run(
            [sys.executable, "-m", "py_compile", *py_files],
            cwd=lang_dir,
            capture_output=True,
            text=True,
            timeout=30,
        )
        elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
        return {
            "ok": proc.returncode == 0,
            "build_ms": elapsed_ms,
            "warnings": 0,
            "binary_bytes": 0,
            "error": "" if proc.returncode == 0 else (proc.stderr or proc.stdout)[-1500:],
        }

    if lang == "js":
        js_files = [p.resolve() for p in collect_source_files(lang_dir, "js")]
        main_js = lang_dir / "src" / "main.js"
        if not main_js.is_file():
            return {"ok": False, "build_ms": 0.0, "warnings": 0, "binary_bytes": 0, "error": "Missing src/main.js"}
        for jf in js_files:
            proc = subprocess.run(["node", "--check", str(jf)], cwd=lang_dir, capture_output=True, text=True, timeout=30)
            if proc.returncode != 0:
                elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
                return {
                    "ok": False,
                    "build_ms": elapsed_ms,
                    "warnings": 0,
                    "binary_bytes": 0,
                    "error": (proc.stderr or proc.stdout)[-1500:],
                }
        elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
        return {"ok": True, "build_ms": elapsed_ms, "warnings": 0, "binary_bytes": 0, "error": ""}

    raise ValueError(f"Unsupported language: {lang}")


def get_run_command(lang_dir: Path, lang: str) -> list[str]:
    if lang in ("c", "cpp"):
        return [str((lang_dir / "build" / "app").resolve())]
    if lang == "py":
        return [sys.executable, str((lang_dir / "src" / "main.py").resolve())]
    if lang == "js":
        return ["node", str((lang_dir / "src" / "main.js").resolve())]
    raise ValueError(f"Unsupported language: {lang}")


def execute_command(
    cmd: list[str],
    cwd: Path,
    stdin_text: str,
    timeout_ms: int,
    mem_limit_mb: int | None = None,
    lang: str = "",
) -> dict[str, Any]:
    preexec_fn = None
    # Enforce RLIMIT_AS only for native C/C++ on Linux to avoid macOS/V8 virtual-memory false MLE
    if mem_limit_mb and sys.platform.startswith("linux") and lang in ("c", "cpp"):
        limit_bytes = mem_limit_mb * 1024 * 1024

        def _set_limits() -> None:
            resource.setrlimit(resource.RLIMIT_AS, (limit_bytes, limit_bytes))

        preexec_fn = _set_limits

    t0 = time.perf_counter()
    try:
        proc = subprocess.Popen(
            cmd,
            cwd=cwd,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            preexec_fn=preexec_fn,
        )
        try:
            stdout, stderr = proc.communicate(input=stdin_text, timeout=timeout_ms / 1000.0)
            elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
            # Note: os.wait4 is not available after communicate(); approximate cleanly via elapsed_ms
            return {
                "timed_out": False,
                "returncode": proc.returncode,
                "stdout": stdout or "",
                "stderr": stderr or "",
                "exec_ms": elapsed_ms,
            }
        except subprocess.TimeoutExpired:
            proc.kill()
            stdout, stderr = proc.communicate()
            elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
            return {
                "timed_out": True,
                "returncode": -9,
                "stdout": stdout or "",
                "stderr": stderr or "",
                "exec_ms": elapsed_ms,
            }
    except OSError as exc:
        elapsed_ms = round((time.perf_counter() - t0) * 1000.0, 2)
        return {
            "timed_out": False,
            "returncode": -1,
            "stdout": "",
            "stderr": str(exc),
            "exec_ms": elapsed_ms,
        }


def load_manifest(project_dir: Path) -> dict[str, Any]:
    manifest_path = project_dir / "tests" / "manifest.json"
    if manifest_path.is_file():
        return json.loads(manifest_path.read_text(encoding="utf-8"))
    # Fallback: auto-discover tests/cases/*.in
    cases_dir = project_dir / "tests" / "cases"
    cases = []
    for in_file in sorted(cases_dir.glob("*.in")):
        stem = in_file.stem
        tag = "functional"
        for cand in ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress"):
            if (
                cand in stem
                or (cand == "boundary" and "edge" in stem)
                or (cand == "control_flow" and ("cf_" in stem or "ctrl" in stem))
                or (cand == "error_handling" and "err" in stem)
            ):
                tag = cand
                break
        cases.append({
            "id": stem,
            "tag": tag,
            "in_file": f"cases/{in_file.name}",
            "out_file": f"cases/{stem}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
        })
    return {
        "schema_version": "1.0",
        "task_id": project_dir.name,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }


def load_meta(project_dir: Path) -> dict[str, Any]:
    meta_path = project_dir / "meta.json"
    if meta_path.is_file():
        try:
            return json.loads(meta_path.read_text(encoding="utf-8"))
        except json.JSONDecodeError:
            pass
    return {"task_id": project_dir.name, "category": "Unknown", "subcategory": "Unknown", "name": project_dir.name}


def record_oracle(project_dir: Path, min_primary_files: int = MIN_PRIMARY_FILES_DEFAULT) -> dict[str, Any]:
    tests_dir = project_dir / "tests"
    manifest = load_manifest(project_dir)
    py_dir = project_dir / "py"

    static_res = check_static_compliance(py_dir, "py", strict_multifile=True, min_primary_files=min_primary_files)
    if not static_res["ok"]:
        return {"ok": False, "stage": "static", "errors": static_res["violations"]}

    build_res = build_or_check_lang(py_dir, "py")
    if not build_res["ok"]:
        return {"ok": False, "stage": "syntax", "error": build_res["error"]}

    cmd = get_run_command(py_dir, "py")
    default_timeout = int(manifest.get("default_timeout_ms") or 2000)
    previews: list[dict[str, Any]] = []

    for case in manifest["cases"]:
        in_path = tests_dir / case["in_file"]
        out_path = tests_dir / case["out_file"]
        if not in_path.is_file():
            return {"ok": False, "stage": "missing_input", "error": f"Missing {in_path}"}
        stdin_text = in_path.read_text(encoding="utf-8")
        timeout_ms = int(case.get("timeout_ms") or default_timeout)
        res = execute_command(cmd, py_dir, stdin_text, timeout_ms, lang="py")
        if res["timed_out"]:
            return {"ok": False, "stage": "oracle_tle", "case_id": case["id"], "timeout_ms": timeout_ms}
        if res["returncode"] != int(case.get("expected_exit_code", 0)):
            return {
                "ok": False,
                "stage": "oracle_re",
                "case_id": case["id"],
                "returncode": res["returncode"],
                "stderr": res["stderr"][-800:],
            }
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_text(res["stdout"], encoding="utf-8")
        lines = normalize_output(res["stdout"])
        previews.append({
            "case_id": case["id"],
            "tag": case.get("tag", "functional"),
            "exec_ms": res["exec_ms"],
            "out_lines": len(lines),
            "sample_head": lines[:3],
            "sample_tail": lines[-2:] if len(lines) > 3 else [],
        })

    manifest_path = tests_dir / "manifest.json"
    if not manifest_path.is_file():
        manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    return {"ok": True, "task_id": project_dir.name, "recorded_cases": len(previews), "previews": previews}


def evaluate_unit(
    project_dir: Path,
    lang: str,
    tag_filter: set[str] | None = None,
    clean_build: bool = True,
    mem_limit_mb: int | None = None,
    strict_multifile: bool = True,
    audit_wm: bool = False,
    cllmark_path: Path | None = None,
    min_primary_files: int = MIN_PRIMARY_FILES_DEFAULT,
) -> dict[str, Any]:
    meta = load_meta(project_dir)
    manifest = load_manifest(project_dir)
    tests_dir = project_dir / "tests"
    lang_dir = project_dir / lang
    task_id = meta.get("task_id") or project_dir.name
    category = meta.get("category") or "Unknown"

    cases = manifest.get("cases") or []
    if tag_filter:
        cases = [c for c in cases if c.get("tag") in tag_filter]

    default_timeout = int(manifest.get("default_timeout_ms") or 2000)
    float_tol = manifest.get("float_tol")

    static_res = check_static_compliance(
        lang_dir, lang, strict_multifile=strict_multifile, min_primary_files=min_primary_files
    )
    wm_info: dict[str, Any] = {}
    if audit_wm and _wm_audit is not None:
        wm_info = _wm_audit.heuristic_audit_unit(lang_dir, lang)
        if cllmark_path:
            exact = _wm_audit.exact_cllmark_audit_unit(lang_dir, lang, cllmark_path)
            if exact is not None:
                wm_info["exact_cllmark"] = exact

    base_unit = {
        "task_id": task_id,
        "category": category,
        "lang": lang,
        "file_count": static_res["file_count"],
        "primary_file_count": static_res["primary_file_count"],
        "substantive_primary_files": static_res["substantive_primary_files"],
        "loc": static_res["loc"],
        "static_ok": static_res["ok"],
        "static_violations": static_res["violations"],
        "build_ok": False,
        "build_ms": 0.0,
        "warnings": 0,
        "binary_bytes": 0,
        "build_error": "",
        "total_cases": len(cases),
        "passed_cases": 0,
        "pass_rate": 0.0,
        "unit_verdict": "DEP_VIOLATION",
        "avg_exec_ms": 0.0,
        "p95_exec_ms": 0.0,
        "max_exec_ms": 0.0,
        "wm_active_families": wm_info.get("active_families", 0),
        "wm_candidate_sites": wm_info.get("total_candidate_sites", 0),
        "wm_likely_eligible": bool(wm_info.get("likely_hamming7_eligible", False)),
        "wm_exact": wm_info.get("exact_cllmark"),
        "case_results": [],
    }

    if not static_res["ok"]:
        for c in cases:
            base_unit["case_results"].append({
                "task_id": task_id,
                "category": category,
                "lang": lang,
                "case_id": c["id"],
                "tag": c.get("tag", "functional"),
                "verdict": "DEP_VIOLATION",
                "passed": False,
                "exec_ms": 0.0,
                "detail": "; ".join(static_res["violations"]),
            })
        return base_unit

    build_res = build_or_check_lang(lang_dir, lang, clean_build=clean_build)
    base_unit["build_ok"] = build_res["ok"]
    base_unit["build_ms"] = build_res["build_ms"]
    base_unit["warnings"] = build_res["warnings"]
    base_unit["binary_bytes"] = build_res["binary_bytes"]
    base_unit["build_error"] = build_res["error"]

    if not build_res["ok"]:
        base_unit["unit_verdict"] = "CE"
        for c in cases:
            base_unit["case_results"].append({
                "task_id": task_id,
                "category": category,
                "lang": lang,
                "case_id": c["id"],
                "tag": c.get("tag", "functional"),
                "verdict": "CE",
                "passed": False,
                "exec_ms": 0.0,
                "detail": build_res["error"][:400],
            })
        return base_unit

    cmd = get_run_command(lang_dir, lang)
    exec_times: list[float] = []
    verdict_counts: Counter[str] = Counter()

    for c in cases:
        in_path = tests_dir / c["in_file"]
        out_path = tests_dir / c["out_file"]
        if not in_path.is_file() or not out_path.is_file():
            verdict = "RE"
            detail = f"Missing test file: {in_path if not in_path.is_file() else out_path}"
            exec_ms = 0.0
        else:
            stdin_text = in_path.read_text(encoding="utf-8")
            expected_out = out_path.read_text(encoding="utf-8")
            timeout_ms = int(c.get("timeout_ms") or default_timeout)
            expected_rc = int(c.get("expected_exit_code", 0))
            run = execute_command(cmd, lang_dir, stdin_text, timeout_ms, mem_limit_mb=mem_limit_mb, lang=lang)
            exec_ms = run["exec_ms"]
            exec_times.append(exec_ms)

            if run["timed_out"]:
                verdict = "TLE"
                detail = f"Exceeded {timeout_ms}ms"
            elif run["returncode"] != expected_rc:
                # Detect OOM/MLE heuristics if killed with SIGKILL/MemoryError
                if mem_limit_mb and ("MemoryError" in run["stderr"] or "bad_alloc" in run["stderr"]):
                    verdict = "MLE"
                else:
                    verdict = "RE"
                detail = f"exit={run['returncode']} (expected {expected_rc}); stderr={run['stderr'][:300]}"
            elif not outputs_match(expected_out, run["stdout"], float_tol=float_tol):
                verdict = "WA"
                detail = make_diff_snippet(expected_out, run["stdout"])
            else:
                verdict = "AC"
                detail = ""

        verdict_counts[verdict] += 1
        passed = verdict == "AC"
        base_unit["case_results"].append({
            "task_id": task_id,
            "category": category,
            "lang": lang,
            "case_id": c["id"],
            "tag": c.get("tag", "functional"),
            "verdict": verdict,
            "passed": passed,
            "exec_ms": exec_ms,
            "detail": detail,
        })

    passed_n = verdict_counts["AC"]
    total_n = len(cases)
    base_unit["passed_cases"] = passed_n
    base_unit["pass_rate"] = round(passed_n / total_n, 6) if total_n else 0.0
    if total_n > 0 and passed_n == total_n:
        base_unit["unit_verdict"] = "AC"
    else:
        for priority_v in ("TLE", "MLE", "RE", "WA"):
            if verdict_counts[priority_v] > 0:
                base_unit["unit_verdict"] = priority_v
                break
    if exec_times:
        base_unit["avg_exec_ms"] = round(statistics.mean(exec_times), 3)
        base_unit["p95_exec_ms"] = percentile(exec_times, 95)
        base_unit["max_exec_ms"] = round(max(exec_times), 3)

    return base_unit


def aggregate_metrics(units: list[dict[str, Any]], langs: list[str]) -> dict[str, Any]:
    all_cases = [cr for u in units for cr in u["case_results"]]

    def _summarize_slice(slice_units: list[dict[str, Any]], slice_cases: list[dict[str, Any]]) -> dict[str, Any]:
        total_cases = len(slice_cases)
        passed_cases = sum(1 for c in slice_cases if c["passed"])
        total_units = len(slice_units)
        full_pass_units = sum(1 for u in slice_units if u["total_cases"] > 0 and u["passed_cases"] == u["total_cases"])
        build_ok_units = sum(1 for u in slice_units if u["build_ok"])
        static_ok_units = sum(1 for u in slice_units if u["static_ok"])
        zero_warn_units = sum(1 for u in slice_units if u["build_ok"] and u["warnings"] == 0)

        verdict_dist = dict(sorted(Counter(c["verdict"] for c in slice_cases).items()))
        exec_ms = [c["exec_ms"] for c in slice_cases if c["exec_ms"] > 0]
        build_ms = [u["build_ms"] for u in slice_units if u["build_ok"]]
        locs = [u["loc"] for u in slice_units if u["loc"] > 0]
        files = [u["file_count"] for u in slice_units if u["file_count"] > 0]

        smoke_cases = [c for c in slice_cases if c["tag"] == "smoke"]
        non_smoke_cases = [c for c in slice_cases if c["tag"] != "smoke"]

        return {
            "units": total_units,
            "cases_passed": passed_cases,
            "cases_total": total_cases,
            "micro_case_pass_rate": round(passed_cases / total_cases, 6) if total_cases else 0.0,
            "macro_case_pass_rate": round(statistics.mean(u["pass_rate"] for u in slice_units), 6) if slice_units else 0.0,
            "project_full_pass_rate": round(full_pass_units / total_units, 6) if total_units else 0.0,
            "smoke_case_pass_rate": round(sum(1 for c in smoke_cases if c["passed"]) / len(smoke_cases), 6) if smoke_cases else 0.0,
            "non_smoke_case_pass_rate": round(sum(1 for c in non_smoke_cases if c["passed"]) / len(non_smoke_cases), 6) if non_smoke_cases else 0.0,
            "build_success_rate": round(build_ok_units / total_units, 6) if total_units else 0.0,
            "static_compliance_rate": round(static_ok_units / total_units, 6) if total_units else 0.0,
            "zero_warning_rate": round(zero_warn_units / total_units, 6) if total_units else 0.0,
            "verdict_distribution": verdict_dist,
            "exec_ms_mean": round(statistics.mean(exec_ms), 3) if exec_ms else 0.0,
            "exec_ms_p50": percentile(exec_ms, 50),
            "exec_ms_p95": percentile(exec_ms, 95),
            "exec_ms_max": round(max(exec_ms), 3) if exec_ms else 0.0,
            "build_ms_mean": round(statistics.mean(build_ms), 3) if build_ms else 0.0,
            "loc_mean": round(statistics.mean(locs), 1) if locs else 0.0,
            "files_mean": round(statistics.mean(files), 2) if files else 0.0,
            "wm_active_families_mean": round(statistics.mean(u.get("wm_active_families", 0) for u in slice_units), 2) if slice_units else 0.0,
            "wm_candidate_sites_mean": round(statistics.mean(u.get("wm_candidate_sites", 0) for u in slice_units), 1) if slice_units else 0.0,
            "wm_likely_eligible_rate": round(sum(1 for u in slice_units if u.get("wm_likely_eligible")) / total_units, 6) if total_units else 0.0,
        }

    overall = _summarize_slice(units, all_cases)

    # Cross-language parity (tasks where every requested language passes 100%)
    by_task: dict[str, list[dict[str, Any]]] = defaultdict(list)
    for u in units:
        by_task[u["task_id"]].append(u)
    parity_tasks = sum(
        1 for _, t_units in by_task.items()
        if len(t_units) == len(langs) and all(u["unit_verdict"] == "AC" for u in t_units)
    )
    overall["unique_tasks"] = len(by_task)
    overall["cross_lang_full_parity_tasks"] = parity_tasks
    overall["cross_lang_full_parity_rate"] = round(parity_tasks / len(by_task), 6) if by_task else 0.0

    by_lang = {
        lg: _summarize_slice([u for u in units if u["lang"] == lg], [c for c in all_cases if c["lang"] == lg])
        for lg in langs
    }

    categories = sorted({u["category"] for u in units})
    by_category = {
        cat: _summarize_slice([u for u in units if u["category"] == cat], [c for c in all_cases if c["category"] == cat])
        for cat in categories
    }

    tags = sorted({c["tag"] for c in all_cases})
    by_tag = {}
    for tg in tags:
        tc = [c for c in all_cases if c["tag"] == tg]
        passed_tc = sum(1 for c in tc if c["passed"])
        by_tag[tg] = {
            "cases_passed": passed_tc,
            "cases_total": len(tc),
            "pass_rate": round(passed_tc / len(tc), 6) if tc else 0.0,
            "verdict_distribution": dict(sorted(Counter(c["verdict"] for c in tc).items())),
        }

    return {
        "schema_version": "1.0",
        "generated_at_utc": datetime.now(timezone.utc).isoformat(),
        "languages": langs,
        "overall": overall,
        "by_language": by_lang,
        "by_category": by_category,
        "by_tag": by_tag,
    }


def compute_baseline_diff(
    baseline_path: Path,
    current_summary: dict[str, Any],
    current_units: list[dict[str, Any]],
    current_cases: list[dict[str, Any]],
) -> dict[str, Any]:
    base_dir = baseline_path if baseline_path.is_dir() else baseline_path.parent
    base_summary_file = base_dir / "summary.json" if baseline_path.is_dir() else baseline_path
    base_summary = json.loads(base_summary_file.read_text(encoding="utf-8"))

    bo = base_summary["overall"]
    co = current_summary["overall"]
    diff: dict[str, Any] = {
        "baseline_source": str(base_summary_file),
        "delta_micro_case_pass_rate": round(co["micro_case_pass_rate"] - bo["micro_case_pass_rate"], 6),
        "delta_macro_case_pass_rate": round(co["macro_case_pass_rate"] - bo["macro_case_pass_rate"], 6),
        "delta_project_full_pass_rate": round(co["project_full_pass_rate"] - bo["project_full_pass_rate"], 6),
        "delta_build_success_rate": round(co["build_success_rate"] - bo["build_success_rate"], 6),
        "delta_cross_lang_parity_rate": round(
            co.get("cross_lang_full_parity_rate", 0.0) - bo.get("cross_lang_full_parity_rate", 0.0), 6
        ),
        "exec_speedup_ratio": round(bo["exec_ms_mean"] / co["exec_ms_mean"], 4) if co["exec_ms_mean"] > 0 else 0.0,
    }

    # Unit-level retention (matches CLLMark utility_retention & build_retention definitions)
    base_proj_csv = base_dir / "per_project.csv"
    if base_proj_csv.is_file():
        base_units: dict[tuple[str, str], dict[str, str]] = {}
        with base_proj_csv.open("r", encoding="utf-8", newline="") as cf:
            for row in csv.DictReader(cf):
                base_units[(row["task_id"], row["lang"])] = row
        before_pass_n = 0
        retained_pass_n = 0
        before_build_n = 0
        retained_build_n = 0
        unit_regressions: list[dict[str, Any]] = []
        for u in current_units:
            key = (u["task_id"], u["lang"])
            if key not in base_units:
                continue
            bu = base_units[key]
            b_pass = bu.get("unit_verdict") == "AC"
            c_pass = u["unit_verdict"] == "AC"
            b_build = str(bu.get("build_ok")).lower() == "true"
            c_build = bool(u["build_ok"])
            if b_build:
                before_build_n += 1
                if c_build:
                    retained_build_n += 1
            if b_pass:
                before_pass_n += 1
                if c_pass:
                    retained_pass_n += 1
                else:
                    unit_regressions.append({
                        "task_id": u["task_id"],
                        "lang": u["lang"],
                        "after_verdict": u["unit_verdict"],
                        "after_passed": f"{u['passed_cases']}/{u['total_cases']}",
                    })
        diff["project_utility_retention"] = round(retained_pass_n / before_pass_n, 6) if before_pass_n else 0.0
        diff["project_utility_denominator"] = before_pass_n
        diff["build_retention"] = round(retained_build_n / before_build_n, 6) if before_build_n else 0.0
        diff["project_regressions_count"] = len(unit_regressions)
        diff["project_regressions_sample"] = unit_regressions[:30]

    base_cases_file = base_dir / "per_case.jsonl"
    if base_cases_file.is_file():
        base_map: dict[tuple[str, str, str], bool] = {}
        with base_cases_file.open("r", encoding="utf-8") as f:
            for line in f:
                if not line.strip():
                    continue
                row = json.loads(line)
                base_map[(row["task_id"], row["lang"], row["case_id"])] = bool(row["passed"])

        transitions = Counter()
        regressions: list[dict[str, Any]] = []
        fixes: list[dict[str, Any]] = []
        for cr in current_cases:
            key = (cr["task_id"], cr["lang"], cr["case_id"])
            if key not in base_map:
                continue
            bp = base_map[key]
            cp = bool(cr["passed"])
            if bp and cp:
                transitions["PASS->PASS"] += 1
            elif bp and not cp:
                transitions["PASS->FAIL"] += 1
                if len(regressions) < 30:
                    regressions.append({"task_id": cr["task_id"], "lang": cr["lang"], "case_id": cr["case_id"], "verdict": cr["verdict"]})
            elif not bp and cp:
                transitions["FAIL->PASS"] += 1
                if len(fixes) < 30:
                    fixes.append({"task_id": cr["task_id"], "lang": cr["lang"], "case_id": cr["case_id"]})
            else:
                transitions["FAIL->FAIL"] += 1

        p2p = transitions["PASS->PASS"]
        p2f = transitions["PASS->FAIL"]
        diff["case_retention"] = round(p2p / (p2p + p2f), 6) if (p2p + p2f) else 0.0
        diff["case_transitions"] = dict(transitions)
        diff["sample_regressions"] = regressions
        diff["sample_fixes"] = fixes

    return diff


def render_markdown_report(summary: dict[str, Any]) -> str:
    ov = summary["overall"]
    pct = lambda v: f"{v * 100:.2f}%"
    lines = [
        "# Unified Batch Smoke-Test Evaluation Report",
        "",
        f"- **Generated (UTC)**: `{summary['generated_at_utc']}`",
        f"- **Unique Tasks**: `{ov['unique_tasks']}` | **Evaluated Units (`task × lang`)**: `{ov['units']}` | **Total Cases**: `{ov['cases_total']}`",
        f"- **Micro Case Pass Rate (Passed / Total)**: **`{ov['cases_passed']} / {ov['cases_total']} ({pct(ov['micro_case_pass_rate'])})`**",
        f"- **Macro Case Pass Rate**: `{pct(ov['macro_case_pass_rate'])}` | **Project Full-Pass Rate**: `{pct(ov['project_full_pass_rate'])}`",
        f"- **Cross-Language Full Parity (4/4)**: `{ov['cross_lang_full_parity_tasks']} / {ov['unique_tasks']} ({pct(ov['cross_lang_full_parity_rate'])})`",
        f"- **Build Success Rate**: `{pct(ov['build_success_rate'])}` | **Static Compliance**: `{pct(ov['static_compliance_rate'])}` | **Zero-Warning Build**: `{pct(ov['zero_warning_rate'])}`",
        f"- **Verdicts**: `{json.dumps(ov['verdict_distribution'])}`",
        "",
        "## Breakdown by Language",
        "",
        "| Language | Units | Micro Case Pass | Macro Pass | Full-Pass | Build OK | Avg LOC | Exec Mean / P95 (ms) | Verdicts |",
        "| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |",
    ]
    for lg, m in summary["by_language"].items():
        lines.append(
            f"| `{lg}` | {m['units']} | {m['cases_passed']}/{m['cases_total']} ({pct(m['micro_case_pass_rate'])}) | "
            f"{pct(m['macro_case_pass_rate'])} | {pct(m['project_full_pass_rate'])} | {pct(m['build_success_rate'])} | "
            f"{m['loc_mean']} | {m['exec_ms_mean']} / {m['exec_ms_p95']} | `{json.dumps(m['verdict_distribution'])}` |"
        )

    lines += [
        "",
        "## Breakdown by Test Tag",
        "",
        "| Tag | Passed / Total | Pass Rate | Verdicts |",
        "| :--- | :---: | :---: | :--- |",
    ]
    for tg, m in summary["by_tag"].items():
        lines.append(
            f"| `{tg}` | {m['cases_passed']} / {m['cases_total']} | {pct(m['pass_rate'])} | `{json.dumps(m['verdict_distribution'])}` |"
        )

    lines += [
        "",
        "## Breakdown by SRDD Category",
        "",
        "| Category | Units | Micro Case Pass | Full-Pass | Build OK |",
        "| :--- | :---: | :---: | :---: | :---: |",
    ]
    for cat, m in summary["by_category"].items():
        lines.append(
            f"| `{cat}` | {m['units']} | {m['cases_passed']}/{m['cases_total']} ({pct(m['micro_case_pass_rate'])}) | "
            f"{pct(m['project_full_pass_rate'])} | {pct(m['build_success_rate'])} |"
        )

    if "baseline_diff" in summary:
        bd = summary["baseline_diff"]
        fmt_delta = lambda x: f"{x * 100:+.2f} pp"
        lines += [
            "",
            "## Baseline Comparison",
            "",
            f"- **Baseline**: `{bd['baseline_source']}`",
            f"- **Δ Micro Case Pass Rate**: `{fmt_delta(bd['delta_micro_case_pass_rate'])}`",
            f"- **Δ Project Full-Pass Rate**: `{fmt_delta(bd['delta_project_full_pass_rate'])}`",
            f"- **Δ Build Success Rate**: `{fmt_delta(bd['delta_build_success_rate'])}`",
            f"- **Runtime Speedup Ratio (baseline / current)**: `{bd['exec_speedup_ratio']}x`",
        ]
        if "project_utility_retention" in bd:
            lines.append(
                f"- **Project Utility Retention (CLLMark Metric)**: `{pct(bd['project_utility_retention'])}` "
                f"(paired before-pass={bd['project_utility_denominator']}, regressions={bd['project_regressions_count']})"
            )
            lines.append(f"- **Build Retention**: `{pct(bd['build_retention'])}`")
        if "case_retention" in bd:
            lines.append(f"- **Case Retention (`P->P / (P->P + P->F)`)**: `{pct(bd['case_retention'])}`")
        if "case_transitions" in bd:
            lines.append(f"- **Case Transitions**: `{json.dumps(bd['case_transitions'])}`")

    if ov.get("wm_candidate_sites_mean", 0) > 0:
        lines += [
            "",
            "## Watermarkability / AST Construct Richness Audit (Advisory)",
            "",
            "| Language | Avg Active Construct Families | Avg Candidate Sites | Likely Hamming(7,4) Eligible |",
            "| :--- | :---: | :---: | :---: |",
        ]
        for lg, m in summary["by_language"].items():
            lines.append(
                f"| `{lg}` | {m['wm_active_families_mean']} | {m['wm_candidate_sites_mean']} | {pct(m['wm_likely_eligible_rate'])} |"
            )

    return "\n".join(lines) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(description="Unified 4-Language Smoke-Test & Experiment Runner")
    parser.add_argument("--project", type=Path, help="Evaluate or record oracle for a single project directory")
    parser.add_argument("--root", type=Path, help="Batch evaluate all project subdirectories under root")
    parser.add_argument("--record-oracle", action="store_true", help="Record golden .out files using Python implementation")
    parser.add_argument("--langs", type=str, default="py,js,cpp,c", help="Comma-separated languages (default: py,js,cpp,c)")
    parser.add_argument("--all-langs", action="store_true", help="Shorthand for --langs py,js,cpp,c")
    parser.add_argument("--tags", type=str, default="", help="Optional comma-separated test tag filter (e.g. smoke)")
    parser.add_argument("--smoke-only", action="store_true", help="Shorthand for --tags smoke")
    parser.add_argument("--workers", type=int, default=max(4, os.cpu_count() or 4), help="Parallel eval workers")
    parser.add_argument("--no-clean", action="store_true", help="Skip `make clean` before building C/C++")
    parser.add_argument("--mem-limit-mb", type=int, default=None, help="Optional Linux RLIMIT_AS for C/C++ (MB)")
    parser.add_argument("--allow-single-file", action="store_true", help="Relax multi-file static check")
    parser.add_argument("--min-primary-files", type=int, default=MIN_PRIMARY_FILES_DEFAULT, help="Minimum substantive primary (.py/.js/.c/.cpp) files per language (default: 8)")
    parser.add_argument("--out", type=Path, default=None, help="Output directory for batch reports")
    parser.add_argument("--baseline", type=Path, default=None, help="Baseline report dir or summary.json for delta diff")
    parser.add_argument("--audit-wm", action="store_true", help="Include CLLMark-aligned AST construct richness audit")
    parser.add_argument("--cllmark-path", type=Path, default=None, help="Optional CLLMark-legacy repo path for exact capacity audit")
    parser.add_argument("--fail-under", type=float, default=0.0, help="Exit 1 in batch mode if micro pass rate < threshold (0.0-1.0)")
    args = parser.parse_args()

    if args.record_oracle:
        if not args.project:
            parser.error("--record-oracle requires --project <dir>")
        res = record_oracle(args.project, min_primary_files=1 if args.allow_single_file else args.min_primary_files)
        print(json.dumps(res, ensure_ascii=False, indent=2))
        return 0 if res.get("ok") else 1

    langs = list(ALL_LANGS) if args.all_langs else [x.strip() for x in args.langs.split(",") if x.strip()]
    for lg in langs:
        if lg not in ALL_LANGS:
            parser.error(f"Unsupported lang '{lg}'. Allowed: {ALL_LANGS}")

    tag_filter: set[str] | None = None
    if args.smoke_only:
        tag_filter = {"smoke"}
    elif args.tags.strip():
        tag_filter = {t.strip() for t in args.tags.split(",") if t.strip()}

    if args.project:
        project_dirs = [args.project]
    elif args.root:
        project_dirs = sorted(
            p for p in args.root.iterdir()
            if p.is_dir() and not p.name.startswith(".") and (p / "tests").is_dir()
        )
    else:
        parser.error("Provide either --project <dir> or --root <projects_dir>")

    jobs = [(pdir, lg) for pdir in project_dirs for lg in langs]
    units: list[dict[str, Any]] = []
    with ThreadPoolExecutor(max_workers=min(args.workers, max(1, len(jobs)))) as pool:
        futs = [
            pool.submit(
                evaluate_unit,
                pdir,
                lg,
                tag_filter,
                not args.no_clean,
                args.mem_limit_mb,
                not args.allow_single_file,
                args.audit_wm,
                args.cllmark_path,
                args.min_primary_files,
            )
            for pdir, lg in jobs
        ]
        for fut in as_completed(futs):
            units.append(fut.result())

    units.sort(key=lambda u: (u["task_id"], langs.index(u["lang"])))
    summary = aggregate_metrics(units, langs)
    all_cases = [cr for u in units for cr in u["case_results"]]

    if args.baseline:
        summary["baseline_diff"] = compute_baseline_diff(args.baseline, summary, units, all_cases)

    if args.out:
        args.out.mkdir(parents=True, exist_ok=True)
        (args.out / "summary.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
        (args.out / "summary.md").write_text(render_markdown_report(summary), encoding="utf-8")

        csv_fields = [
            "task_id", "category", "lang", "unit_verdict", "passed_cases", "total_cases",
            "pass_rate", "static_ok", "build_ok", "warnings", "build_ms",
            "avg_exec_ms", "p95_exec_ms", "max_exec_ms", "file_count", "primary_file_count",
            "substantive_primary_files", "loc", "binary_bytes",
            "wm_active_families", "wm_candidate_sites", "wm_likely_eligible",
        ]
        with (args.out / "per_project.csv").open("w", encoding="utf-8", newline="") as cf:
            writer = csv.DictWriter(cf, fieldnames=csv_fields)
            writer.writeheader()
            for u in units:
                writer.writerow({k: u[k] for k in csv_fields})

        with (args.out / "per_case.jsonl").open("w", encoding="utf-8") as jf:
            for cr in all_cases:
                jf.write(json.dumps(cr, ensure_ascii=False) + "\n")

    # Single-project gate prints compact, agent-friendly diagnostics
    if args.project and not args.out:
        compact = {
            "task_id": project_dirs[0].name,
            "all_passed": summary["overall"]["project_full_pass_rate"] == 1.0 and summary["overall"]["cases_total"] > 0,
            "micro_case_pass_rate": summary["overall"]["micro_case_pass_rate"],
            "cases_passed": summary["overall"]["cases_passed"],
            "cases_total": summary["overall"]["cases_total"],
            "languages": {},
        }
        for u in units:
            failures = [
                {"case_id": c["case_id"], "verdict": c["verdict"], "detail": c["detail"]}
                for c in u["case_results"]
                if not c["passed"]
            ][:3]
            lang_entry: dict[str, Any] = {
                "verdict": u["unit_verdict"],
                "passed": f"{u['passed_cases']}/{u['total_cases']}",
                "build_ok": u["build_ok"],
                "warnings": u["warnings"],
                "loc": u["loc"],
                "files": u["file_count"],
                "primary_files": u["primary_file_count"],
                "substantive_primary_files": u["substantive_primary_files"],
                "first_failures": failures,
            }
            if args.audit_wm:
                lang_entry["wm_active_families"] = u["wm_active_families"]
                lang_entry["wm_candidate_sites"] = u["wm_candidate_sites"]
                lang_entry["wm_likely_eligible"] = u["wm_likely_eligible"]
            compact["languages"][u["lang"]] = lang_entry
        print(json.dumps(compact, ensure_ascii=False, indent=2))
        return 0 if compact["all_passed"] else 1

    print(render_markdown_report(summary))
    if args.fail_under > 0.0 and summary["overall"]["micro_case_pass_rate"] < args.fail_under:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
