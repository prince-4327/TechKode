#!/usr/bin/env python3
"""Generate C++ module stubs for new engine features."""

from __future__ import annotations

import argparse
from pathlib import Path


def write_file(path: Path, content: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


def create_module(name: str) -> None:
    safe = name.strip().lower().replace("-", "_").replace(" ", "_")
    include_path = Path("engine/modules") / safe / "include" / f"{safe}.hpp"
    source_path = Path("engine/modules") / safe / "src" / f"{safe}.cpp"

    header = f"""#pragma once

namespace techkode::{safe} {{

void initialize();

}} // namespace techkode::{safe}
"""

    source = f"""#include \"{safe}.hpp\"

namespace techkode::{safe} {{

void initialize() {{
    // TODO: implement {safe} module initialization
}}

}} // namespace techkode::{safe}
"""

    write_file(include_path, header)
    write_file(source_path, source)
    print(f"Created: {include_path}")
    print(f"Created: {source_path}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Create a new TechKode engine feature module")
    parser.add_argument("--name", required=True, help="Feature/module name")
    args = parser.parse_args()
    create_module(args.name)


if __name__ == "__main__":
    main()
