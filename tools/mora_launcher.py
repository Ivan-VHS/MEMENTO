"""Mora launcher for the native MEMENTO desktop application.

The launcher finds a previously built CMake target and starts it without a shell.
It deliberately does not build software or download dependencies at launch time.
"""
from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path


def executable_candidates(root: Path) -> list[Path]:
    names = ("memento-desktop.exe", "memento-desktop")
    build_dirs = (
        root / "build",
        root / "build" / "Release",
        root / "build" / "Debug",
        root / "build" / "memento-desktop",
        root / "apps" / "desktop" / "build",
        root / "apps" / "desktop" / "build" / "Release",
        root / "apps" / "desktop" / "build" / "Debug",
    )
    return [directory / name for directory in build_dirs for name in names]


def resolve_executable(root: Path) -> Path | None:
    override = os.environ.get("MEMENTO_DESKTOP_BIN", "").strip()
    if override:
        candidate = Path(override).expanduser()
        if not candidate.is_absolute():
            candidate = root / candidate
        if candidate.is_file():
            return candidate.resolve()
        raise FileNotFoundError(f"MEMENTO_DESKTOP_BIN does not point to a file: {candidate}")

    for candidate in executable_candidates(root):
        if candidate.is_file():
            return candidate.resolve()
    return None


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    try:
        executable = resolve_executable(root)
    except FileNotFoundError as error:
        print(f"MEMENTO launcher: {error}", file=sys.stderr)
        return 2

    if executable is None:
        print("MEMENTO Desktop is not built yet.", file=sys.stderr)
        print("Build it with:", file=sys.stderr)
        print("  cmake -S apps/desktop -B build/memento-desktop", file=sys.stderr)
        print("  cmake --build build/memento-desktop --config Release", file=sys.stderr)
        print("Alternatively set MEMENTO_DESKTOP_BIN to the built executable.", file=sys.stderr)
        return 2

    environment = os.environ.copy()
    environment.setdefault("MORA_THEME_MODE", "dark")
    try:
        completed = subprocess.run(
            [str(executable), *sys.argv[1:]],
            cwd=root,
            env=environment,
            check=False,
        )
    except OSError as error:
        print(f"MEMENTO launcher: unable to start {executable}: {error}", file=sys.stderr)
        return 3
    return completed.returncode


if __name__ == "__main__":
    raise SystemExit(main())
