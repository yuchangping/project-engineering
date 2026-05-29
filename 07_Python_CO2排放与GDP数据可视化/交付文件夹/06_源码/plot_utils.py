from __future__ import annotations

import matplotlib.pyplot as plt
import seaborn as sns

from project_config import FIGURES_DIR, ensure_directories


def setup_style() -> None:
    ensure_directories()
    plt.rcParams["font.sans-serif"] = ["Microsoft YaHei", "SimHei", "Arial Unicode MS", "DejaVu Sans"]
    plt.rcParams["axes.unicode_minus"] = False
    plt.rcParams["figure.dpi"] = 120
    plt.rcParams["savefig.dpi"] = 220
    sns.set_theme(style="whitegrid", font="Microsoft YaHei")


def save_figure(filename: str) -> None:
    target = FIGURES_DIR / filename
    plt.tight_layout()
    plt.savefig(target, bbox_inches="tight")
    plt.close()
    print(f"saved: {target}")
