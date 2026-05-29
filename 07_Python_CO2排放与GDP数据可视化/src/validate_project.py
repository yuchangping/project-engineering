from __future__ import annotations

import pandas as pd

from project_config import (
    CHECKLIST_MD,
    CLEAN_DATA_FILE,
    FIGURES_DIR,
    METADATA_FILE,
    RAW_DATA_FILE,
    SUMMARY_BY_REGION_FILE,
    TOP_EMITTERS_FILE,
)


REQUIRED_FIGURES = [
    "01_country_trends.png",
    "02_gdp_co2_bubble.png",
    "03_region_distribution.png",
    "04_latest_ranking.png",
    "05_country_heatmap.png",
    "06_dashboard.png",
]


def assert_exists(path) -> None:
    if not path.exists() or path.stat().st_size == 0:
        raise AssertionError(f"missing or empty: {path}")


def main() -> None:
    for path in [RAW_DATA_FILE, METADATA_FILE, CLEAN_DATA_FILE, SUMMARY_BY_REGION_FILE, TOP_EMITTERS_FILE, CHECKLIST_MD]:
        assert_exists(path)
    for name in REQUIRED_FIGURES:
        assert_exists(FIGURES_DIR / name)

    raw = pd.read_csv(RAW_DATA_FILE)
    clean = pd.read_csv(CLEAN_DATA_FILE)
    if len(raw) < 1000:
        raise AssertionError("raw data has too few rows")
    required = {"country", "iso_code", "year", "co2_per_capita", "gdp_per_capita", "population"}
    if not required.issubset(clean.columns):
        raise AssertionError(f"clean data missing columns: {sorted(required - set(clean.columns))}")

    print("validation ok")
    print(f"raw rows: {len(raw)}")
    print(f"clean rows: {len(clean)}")
    print(f"figures: {len(REQUIRED_FIGURES)}")


if __name__ == "__main__":
    main()
