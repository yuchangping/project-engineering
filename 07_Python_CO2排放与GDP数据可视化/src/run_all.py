from __future__ import annotations

import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SCRIPTS = [
    "download_data.py",
    "prepare_data.py",
    "explore_data.py",
    "plot_country_trends.py",
    "plot_gdp_co2_bubble.py",
    "plot_region_distribution.py",
    "plot_latest_ranking.py",
    "plot_country_heatmap.py",
    "make_dashboard.py",
    "report_check.py",
    "validate_project.py",
]


def main() -> None:
    for script in SCRIPTS:
        print(f"\n=== {script} ===")
        subprocess.run([sys.executable, str(ROOT / "src" / script)], check=True, cwd=ROOT)


if __name__ == "__main__":
    main()
