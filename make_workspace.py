#!/usr/bin/env python3
"""Create a standard set of workspace subdirectories in the current folder."""
# [260618] v0.0.1: add gitignore, add mdk folder 


from __future__ import annotations

import argparse
from pathlib import Path

DEFAULT_DIRS = [
    "00_docs",
    "01_app",
    "02_bsp",
    "03_config",
    "03_drv",
    "03_utils",
    "04_lib",
    "05_test",
    "06_hex",
    "mdk"
]

APP_PLACEHOLDER_FILES = [
    "app.c",
    "app.h",
    "app_main.c",
    "app_main.h",
    "app_input.c",
    "app_input.h",
    "app_output.c",
    "app_output.h",
    "app_ctrl.c",
    "app_ctrl.h",
]

BSP_PLACEHOLDER_FILES = [
    "bsp.c",
    "bsp.h",
    "bsp_key.c",
    "bsp_key.h",
    "bsp_led.c",
    "bsp_led.h",
]

DRV_PLACEHOLDER_FILES = [
    "drv.c",
    "drv.h",
    "drv_adc.c",
    "drv_adc.h",
    "drv_gpio.c",
    "drv_gpio.h",
    "drv_printf.c",
    "drv_printf.h",
    "drv_timestamp.c",
    "drv_timestamp.h",
    "drv_wdt.c",
    "drv_wdt.h",
]

CONFIG_PLACEHOLDER_FILES = [
    "user_ctrl.h",
    "user_board.h",
    "user_param.h",
    "user_protect.h",
]

GITIGNORE_LINES = [
    "04_lib/",
    "05_test/",
    "mdk/",
    ".vscode/"
]


def create_directories(base_dir: Path, names: list[str], dry_run: bool = False) -> list[Path]:
    created: list[Path] = []
    for name in names:
        target = base_dir / name
        if target.exists():
            continue
        if not dry_run:
            target.mkdir(parents=True, exist_ok=True)
        created.append(target)
    return created


def create_empty_files(directory: Path, filenames: list[str], dry_run: bool = False) -> list[Path]:
    created: list[Path] = []
    for filename in filenames:
        path = directory / filename
        if path.exists():
            continue
        if not dry_run:
            path.write_text("", encoding="utf-8")
        created.append(path)
    return created


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Create subdirectories in the current working directory."
    )
    parser.add_argument(
        "names",
        nargs="*",
        help="Subdirectory names to create. If omitted, creates the default workspace folders.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Show which directories and files would be created without actually creating them.",
    )
    args = parser.parse_args()

    base_dir = Path.cwd()
    names = args.names if args.names else DEFAULT_DIRS

    created_dirs = create_directories(base_dir, names, dry_run=args.dry_run)

    created_app_files: list[Path] = []
    app_dir = base_dir / "01_app"
    if app_dir.exists() and app_dir.is_dir():
        created_app_files = create_empty_files(app_dir, APP_PLACEHOLDER_FILES, dry_run=args.dry_run)

    created_bsp_files: list[Path] = []
    bsp_dir = base_dir / "02_bsp"
    if bsp_dir.exists() and bsp_dir.is_dir():
        created_bsp_files = create_empty_files(bsp_dir, BSP_PLACEHOLDER_FILES, dry_run=args.dry_run)

    created_drv_files: list[Path] = []
    drv_dir = base_dir / "03_drv"
    if drv_dir.exists() and drv_dir.is_dir():
        created_drv_files = create_empty_files(drv_dir, DRV_PLACEHOLDER_FILES, dry_run=args.dry_run)

    created_config_files: list[Path] = []
    config_dir = base_dir / "03_config"
    if config_dir.exists() and config_dir.is_dir():
        created_config_files = create_empty_files(config_dir, CONFIG_PLACEHOLDER_FILES, dry_run=args.dry_run)

    # Generate .gitignore
    gitignore_path = base_dir / ".gitignore"
    gitignore_content = "\n".join(GITIGNORE_LINES) + "\n"
    if args.dry_run:
        print("\nDry run: .gitignore would be created/overwritten with content:")
        print(gitignore_content)
    else:
        gitignore_path.write_text(gitignore_content, encoding="utf-8")
        print("\nCreated .gitignore with content:")
        print(gitignore_content)

    if args.dry_run:
        print("Dry run: the following directories would be created:")
    else:
        print("Created directories:")
    if created_dirs:
        for path in created_dirs:
            print(path)
    else:
        print("No new directories were created.")

    if args.dry_run:
        print("\nDry run: the following files would be created in 03_drv:")
    else:
        print("\nCreated files in 03_drv:")
    if created_drv_files:
        for path in created_drv_files:
            print(path)
    else:
        print("No new files were created in 03_drv.")

    if args.dry_run:
        print("\nDry run: the following files would be created in 03_config:")
    else:
        print("\nCreated files in 03_config:")
    if created_config_files:
        for path in created_config_files:
            print(path)
    else:
        print("No new files were created in 03_config.")


if __name__ == "__main__":
    main()
