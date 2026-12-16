#!/usr/bin/env python3
"""Turns a CTest JUnit file (ctest --output-junit) into a Markdown summary.

    scripts/ci/junit-summary.py <junit.xml> [title] >> "$GITHUB_STEP_SUMMARY"

Prints totals, a per-test-suite table (the GoogleTest suite is the part of the
test name before the first '.') and the details of any failed test.
"""

import sys
import xml.etree.ElementTree as ET
from collections import OrderedDict


def outcome(case):
    if case.find("failure") is not None or case.find("error") is not None:
        return "failed"
    if case.find("skipped") is not None or case.get("status") in ("notrun", "disabled"):
        return "skipped"
    return "passed"


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    path = sys.argv[1]
    title = sys.argv[2] if len(sys.argv) > 2 else "Test results"

    try:
        cases = ET.parse(path).getroot().iter("testcase")
    except (OSError, ET.ParseError) as e:
        print(f"### {title}\n\n:x: No test results ({e}).\n")
        return

    suites = OrderedDict()
    failures = []
    for case in cases:
        name = case.get("name", "?")
        suite = name.split(".", 1)[0]
        result = outcome(case)
        counts = suites.setdefault(suite, {"passed": 0, "failed": 0, "skipped": 0, "time": 0.0})
        counts[result] += 1
        counts["time"] += float(case.get("time") or 0)
        if result == "failed":
            node = case.find("failure")
            if node is None:
                node = case.find("error")
            out = case.findtext("system-out") or ""
            failures.append((name, node.get("message", ""), out))

    total = {k: sum(s[k] for s in suites.values()) for k in ("passed", "failed", "skipped")}
    count = sum(total.values())
    icon = ":x:" if total["failed"] else (":warning:" if count == 0 else ":white_check_mark:")

    print(f"### {icon} {title}\n")
    print(f"**{count}** tests: **{total['passed']}** passed, "
          f"**{total['failed']}** failed, **{total['skipped']}** skipped\n")
    if suites:
        print("| Suite | Passed | Failed | Skipped | Time (s) |")
        print("|---|---:|---:|---:|---:|")
        for suite, s in suites.items():
            mark = " :x:" if s["failed"] else ""
            print(f"| `{suite}`{mark} | {s['passed']} | {s['failed']} | {s['skipped']} | {s['time']:.2f} |")
        print()
    for name, message, out in failures:
        print(f"<details><summary>:x: <code>{name}</code> {message}</summary>\n")
        print("```")
        # Keep the summary readable; the full output is in the job log.
        print(out[-4000:].rstrip())
        print("```\n</details>\n")


if __name__ == "__main__":
    main()
