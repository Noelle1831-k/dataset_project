#!/usr/bin/env python3
"""
Watermark Transformable-Site & AST Construct Richness Auditor (CLLMark-Aligned).

Dual-mode analyzer:
  1. Zero-dependency Structural Audit (default, always works with stdlib Python 3):
     Measures rich, natural AST/syntax construct density across C, C++, Python, and JS
     aligned with BOTH current `CLLMark-legacy` (legacy + extended 110 pairs) AND
     future extensible code-watermarking rule families (loops, conditionals, guards,
     comparisons, assignments, expressions, declarations, member/array ops, functions).
  2. Exact Live CLLMark Capacity Mode (optional `--cllmark-path <repo_dir>`):
     When run in a Python environment with `cllmark` + `tree-sitter` installed,
     invokes CLLMark's exact `StyleTransformer`, file-level `watermark.analyze`, and
     node-level `nodes.analyze` across `legacy` and `extended` rule sets!

Advisory by design (never rejects natural code for missing a specific rule — respects
soft, extensible constraints).
"""

from __future__ import annotations

import argparse
import ast
import json
import re
import sys
from pathlib import Path
from typing import Any

LANG_EXTS = {
    "py": (".py",),
    "js": (".js", ".mjs", ".cjs"),
    "cpp": (".cpp", ".cc", ".cxx", ".hpp", ".hh", ".h"),
    "c": (".c", ".h"),
}

CLLMARK_LANG_MAP = {"py": "python", "js": "javascript", "cpp": "cpp", "c": "c"}


def collect_src_files(lang_dir: Path, lang: str) -> list[Path]:
    src = lang_dir / "src"
    root = src if src.is_dir() else lang_dir
    exts = LANG_EXTS[lang]
    return [p for p in sorted(root.iterdir()) if p.is_file() and p.suffix in exts]


def audit_python_ast(files: list[Path]) -> dict[str, int]:
    counts: dict[str, int] = {
        "print_calls": 0,
        "list_dict_literals": 0,
        "range_calls": 0,
        "slice_neg_index": 0,
        "strings_and_fstrings": 0,
        "aug_assign": 0,
        "eq_neq_cmp": 0,
        "rel_cmp": 0,
        "membership_identity_neg": 0,
        "if_else_branch": 0,
        "ternary_expr": 0,
        "sum_calls": 0,
        "while_loops": 0,
        "for_loops": 0,
        "early_return_if": 0,
        "value_returns": 0,
        "arith_bitwise_assign": 0,
        "functions": 0,
    }
    for fp in files:
        try:
            tree = ast.parse(fp.read_text(encoding="utf-8", errors="replace"), filename=str(fp))
        except SyntaxError:
            continue
        for node in ast.walk(tree):
            if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef)):
                counts["functions"] += 1
            elif isinstance(node, ast.Call) and isinstance(node.func, ast.Name):
                if node.func.id == "print":
                    counts["print_calls"] += 1
                elif node.func.id == "range":
                    counts["range_calls"] += 1
                elif node.func.id == "sum":
                    counts["sum_calls"] += 1
            elif isinstance(node, (ast.List, ast.Dict, ast.Set)):
                counts["list_dict_literals"] += 1
            elif isinstance(node, ast.Slice):
                if isinstance(node.upper, ast.UnaryOp) and isinstance(node.upper.op, ast.USub):
                    counts["slice_neg_index"] += 1
            elif isinstance(node, (ast.JoinedStr,)) or (isinstance(node, ast.Constant) and isinstance(node.value, str)):
                counts["strings_and_fstrings"] += 1
            elif isinstance(node, ast.AugAssign):
                counts["aug_assign"] += 1
            elif isinstance(node, ast.Compare):
                for op in node.ops:
                    if isinstance(op, (ast.Eq, ast.NotEq)):
                        counts["eq_neq_cmp"] += 1
                    elif isinstance(op, (ast.Lt, ast.LtE, ast.Gt, ast.GtE)):
                        counts["rel_cmp"] += 1
                    elif isinstance(op, (ast.NotIn, ast.IsNot)):
                        counts["membership_identity_neg"] += 1
            elif isinstance(node, ast.If):
                if node.orelse:
                    counts["if_else_branch"] += 1
                elif any(isinstance(s, ast.Return) for s in node.body):
                    counts["early_return_if"] += 1
            elif isinstance(node, ast.IfExp):
                counts["ternary_expr"] += 1
            elif isinstance(node, ast.While):
                counts["while_loops"] += 1
            elif isinstance(node, ast.For):
                counts["for_loops"] += 1
            elif isinstance(node, ast.Return) and node.value is not None:
                counts["value_returns"] += 1
            elif isinstance(node, ast.Assign) and isinstance(node.value, ast.BinOp):
                counts["arith_bitwise_assign"] += 1
    return counts


def _strip_c_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return text


def audit_c_family(files: list[Path], lang: str) -> dict[str, int]:
    blob = "\n".join(_strip_c_comments(f.read_text(encoding="utf-8", errors="replace")) for f in files)
    counts: dict[str, int] = {
        "aug_assign": len(re.findall(r"\b\w+\s*(?:\+=|-=|\*=|/=|%=|&=|\|=|\^=)\s*", blob)),
        "eq_neq_cmp": len(re.findall(r"(?<![=!<>])(?:==|!=)(?!=)", blob)),
        "rel_cmp": len(re.findall(r"(?<!-)(?<![<>])(?:<=|>=|<|>)(?![<>=])", blob)),
        "inc_dec_update": len(re.findall(r"(?:\+\+|--)\s*\w+|\w+\s*(?:\+\+|--)", blob)),
        "for_loops": len(re.findall(r"\bfor\s*\(", blob)),
        "while_loops": len(re.findall(r"\bwhile\s*\(", blob)),
        "if_else_branch": len(re.findall(r"\}\s*else\s*\{", blob)),
        "ternary_expr": len(re.findall(r"\?[^?:;\n]+:", blob)),
        "conjunction_if": len(re.findall(r"\bif\s*\([^;\n]*&&[^;\n]*\)", blob)),
        "early_return_if": len(re.findall(r"\bif\s*\([^;\n]+\)\s*\{[^{}]{0,180}\breturn\b", blob)),
        "void_functions": len(re.findall(r"\bvoid\s+\w+\s*\(", blob)),
        "value_returns": len(re.findall(r"\breturn\s+[^;\s][^;]*;", blob)),
        "arith_assign": len(re.findall(r"\b\w+\s*=\s*[^=;\n]+(?:\+|-|\*|/|&|\||\^)[^;\n]+;", blob)),
        "local_decls": len(re.findall(r"^\s*(?:int|long|ll|int64_t|uint64_t|size_t|double|float|char|bool)\s+\w+", blob, re.M)),
        "array_or_ptr_param": len(re.findall(r"\([^)]*?\b(?:int|long|ll|double|char|int64_t|size_t)\s*(?:\*\s*\w+|\w+\s*\[\])", blob)),
    }
    if lang == "c":
        counts["member_arrow"] = len(re.findall(r"\b\w+\s*->\s*\w+", blob))
        counts["array_subscript"] = len(re.findall(r"\b\w+\s*\[[^\]\n]+\]", blob))
        counts["main_void"] = len(re.findall(r"\bint\s+main\s*\(\s*(?:void)?\s*\)", blob))
    else:
        counts["cout_cin_io"] = len(re.findall(r"\b(?:cout\s*<<|cin\s*>>)", blob))
        counts["type_alias"] = len(re.findall(r"\b(?:using\s+\w+\s*=|typedef\s+)", blob))
        counts["numeric_cast"] = len(re.findall(r"(?:\(\s*(?:double|int|long|float)\s*\)|\b(?:double|int|float)\s*\()", blob))
        counts["range_for"] = len(re.findall(r"\bfor\s*\([^;:]+:\s*[^)]+\)", blob))
    return counts


def audit_js(files: list[Path]) -> dict[str, int]:
    blob = "\n".join(_strip_c_comments(f.read_text(encoding="utf-8", errors="replace")) for f in files)
    has_bigint = bool(re.search(r"\bBigInt\b|\b\d+n\b", blob))
    return {
        "aug_assign": len(re.findall(r"\b\w+\s*(?:\+=|-=|\*=|/=|%=)\s*", blob)),
        "eq_neq_cmp": len(re.findall(r"(?:===|!==|(?<![=!])==(?!=)|(?<![=!])!=(?!=))", blob)),
        "rel_cmp": len(re.findall(r"(?<!=)(?<![<>])(?:<=|>=|<|>)(?![<>=])", blob)),
        "inc_dec_update": len(re.findall(r"(?:\+\+|--)\s*\w+|\w+\s*(?:\+\+|--)", blob)),
        "const_let_decls": len(re.findall(r"\b(?:const|let)\s+\w+\s*=", blob)),
        "for_loops": len(re.findall(r"\bfor\s*\(", blob)),
        "while_loops": len(re.findall(r"\bwhile\s*\(", blob)),
        "if_else_branch": len(re.findall(r"\}\s*else\s*\{", blob)),
        "ternary_expr": len(re.findall(r"\?[^?:;\n]+:", blob)),
        "conjunction_if": len(re.findall(r"\bif\s*\([^;\n]*&&[^;\n]*\)", blob)),
        "early_return_if": len(re.findall(r"\bif\s*\([^;\n]+\)\s*\{[^{}]{0,180}\breturn\b", blob)),
        "member_dot": len(re.findall(r"\b\w+\.[A-Za-z_]\w*", blob)),
        "arrow_callbacks": len(re.findall(r"=>", blob)),
        "empty_array_obj": len(re.findall(r"(?:\[\s*\]|\{\s*\})", blob)),
        "parse_num_alias": len(re.findall(r"\b(?:Number\.)?parse(?:Int|Float)\s*\(", blob)),
        "undefined_or_logical_assign": len(re.findall(r"\bundefined\b|\|\|=|&&=|\?\?=", blob)),
        "power_expr": 0 if has_bigint else len(re.findall(r"\bMath\.pow\s*\(|\*\*", blob)),
        "value_returns": len(re.findall(r"\breturn\s+[^;\s][^;]*;", blob)),
        "arith_assign": len(re.findall(r"\b\w+\s*=\s*[^=;\n]+(?:\+|-|\*|/)[^;\n]+;", blob)),
        "string_literals": len(re.findall(r"""(?:'[^'\\\n]*'|"[^"\\\n]*")""", blob)),
        "bigint_present": 1 if has_bigint else 0,
    }


def heuristic_audit_unit(lang_dir: Path, lang: str) -> dict[str, Any]:
    files = collect_src_files(lang_dir, lang)
    if not files:
        return {
            "mode": "heuristic",
            "lang": lang,
            "src_files": 0,
            "active_families": 0,
            "total_candidate_sites": 0,
            "likely_hamming7_eligible": False,
            "families": {},
        }
    if lang == "py":
        fam = audit_python_ast(files)
    elif lang in ("c", "cpp"):
        fam = audit_c_family(files, lang)
    elif lang == "js":
        fam = audit_js(files)
    else:
        raise ValueError(f"Unsupported lang: {lang}")

    metric_items = {k: v for k, v in fam.items() if k != "bigint_present"}
    active_families = sum(1 for v in metric_items.values() if v > 0)
    total_sites = sum(metric_items.values())
    # Hamming(7,4) needs >=7 slots; active_families>=9 & total_sites>=35 gives strong margin in both file & node mode
    return {
        "mode": "heuristic",
        "lang": lang,
        "src_files": len(files),
        "active_families": active_families,
        "total_families_checked": len(metric_items),
        "total_candidate_sites": total_sites,
        "likely_hamming7_eligible": active_families >= 7 and total_sites >= 20,
        "high_richness": active_families >= 10 and total_sites >= 45,
        "families": fam,
    }


def exact_cllmark_audit_unit(lang_dir: Path, lang: str, cllmark_path: Path) -> dict[str, Any] | None:
    """Optional live audit using CLLMark-legacy's real tree-sitter engine if importable."""
    repo_str = str(cllmark_path.resolve())
    if repo_str not in sys.path:
        sys.path.insert(0, repo_str)
    try:
        from cllmark import directories, nodes, watermark  # type: ignore
        from cllmark.transform import StyleTransformer  # type: ignore
    except Exception:
        return None

    cll_lang = CLLMARK_LANG_MAP[lang]
    src_dir = lang_dir / "src"
    if not src_dir.is_dir():
        return None
    files = directories.load_project(src_dir)
    out: dict[str, Any] = {"mode": "exact_cllmark", "lang": lang, "src_files": len(files)}
    for rset in ("legacy", "extended"):
        tr = StyleTransformer(cll_lang, rule_set=rset)
        file_sup = watermark.analyze(tr, cll_lang, files)
        file_slots = sum(len(pairs) for pairs in file_sup.values())
        distinct_pairs = sorted({p for pairs in file_sup.values() for p in pairs})
        node_sup = nodes.analyze(tr, cll_lang, files)
        node_slots = len(node_sup.get("slots", []))
        out[rset] = {
            "file_slots": file_slots,
            "file_eligible_7": file_slots >= 7,
            "node_slots": node_slots,
            "node_eligible_7": node_slots >= 7,
            "distinct_pairs_count": len(distinct_pairs),
            "distinct_pairs": distinct_pairs,
        }
    return out


def audit_project(project_dir: Path, langs: list[str], cllmark_path: Path | None = None) -> dict[str, Any]:
    res: dict[str, Any] = {"task_id": project_dir.name, "languages": {}}
    for lg in langs:
        ldir = project_dir / lg
        h = heuristic_audit_unit(ldir, lg)
        if cllmark_path:
            ex = exact_cllmark_audit_unit(ldir, lg, cllmark_path)
            if ex is not None:
                h["exact_cllmark"] = ex
        res["languages"][lg] = h
    return res


def main() -> int:
    parser = argparse.ArgumentParser(description="Audit watermark transformable-node density across projects.")
    parser.add_argument("--project", type=Path, help="Single project directory")
    parser.add_argument("--root", type=Path, help="Root directory containing project subdirectories")
    parser.add_argument("--langs", type=str, default="py,js,cpp,c", help="Comma-separated languages")
    parser.add_argument("--cllmark-path", type=Path, default=None, help="Optional path to CLLMark-legacy repo for exact capacity")
    parser.add_argument("--out", type=Path, default=None, help="Optional JSON report path")
    args = parser.parse_args()

    langs = [x.strip() for x in args.langs.split(",") if x.strip()]
    if args.project:
        projects = [args.project]
    elif args.root:
        projects = sorted(p for p in args.root.iterdir() if p.is_dir() and not p.name.startswith("."))
    else:
        parser.error("Provide --project or --root")

    reports = [audit_project(p, langs, args.cllmark_path) for p in projects]
    agg: dict[str, Any] = {"projects_audited": len(reports), "by_language": {}}
    for lg in langs:
        units = [r["languages"][lg] for r in reports]
        n = len(units) or 1
        agg["by_language"][lg] = {
            "units": len(units),
            "avg_active_families": round(sum(u["active_families"] for u in units) / n, 2),
            "avg_candidate_sites": round(sum(u["total_candidate_sites"] for u in units) / n, 1),
            "likely_hamming7_rate": round(sum(1 for u in units if u["likely_hamming7_eligible"]) / n, 4),
            "high_richness_rate": round(sum(1 for u in units if u["high_richness"]) / n, 4),
        }

    payload = {"summary": agg, "projects": reports if len(reports) <= 50 else reports[:50]}
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps({"summary": agg, "projects": reports}, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(payload, ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
