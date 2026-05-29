from __future__ import annotations

import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

from plot_utils import setup_style
from project_config import CLEAN_DATA_FILE, FIGURES_DIR, REPRESENTATIVE_COUNTRIES


def main() -> None:
    setup_style()
    df = pd.read_csv(CLEAN_DATA_FILE)
    countries = df[df["is_country"] == True].copy()
    usable = countries.dropna(subset=["co2_per_capita", "gdp_per_capita", "population", "region"])
    latest_year = int(usable["year"].max())
    latest = usable[usable["year"] == latest_year].copy()

    fig, axes = plt.subplots(2, 2, figsize=(16, 11))

    trend = df[
        (df["country"].isin(REPRESENTATIVE_COUNTRIES))
        & (df["year"] >= 1990)
        & df["co2_per_capita"].notna()
    ]
    sns.lineplot(data=trend, x="year", y="co2_per_capita", hue="country", ax=axes[0, 0], linewidth=2)
    axes[0, 0].set_title("主要国家趋势")
    axes[0, 0].set_xlabel("年份")
    axes[0, 0].set_ylabel("吨/人")
    axes[0, 0].legend(title="国家", fontsize=8)

    sns.scatterplot(data=latest, x="gdp_per_capita", y="co2_per_capita", hue="region", ax=axes[0, 1], alpha=0.65)
    axes[0, 1].set_xscale("log")
    axes[0, 1].set_title(f"{latest_year} 年 GDP 与人均排放")
    axes[0, 1].set_xlabel("人均 GDP（对数）")
    axes[0, 1].set_ylabel("吨/人")
    axes[0, 1].legend(title="地区", fontsize=7)

    region_order = latest.groupby("region")["co2_per_capita"].median().sort_values(ascending=False).index
    sns.boxplot(data=latest, x="co2_per_capita", y="region", order=region_order, ax=axes[1, 0], color="#90be6d")
    axes[1, 0].set_title("地区分布")
    axes[1, 0].set_xlabel("吨/人")
    axes[1, 0].set_ylabel("地区")

    ranking = latest[latest["population"] >= 5_000_000].sort_values("co2_per_capita", ascending=False).head(10)
    ranking = ranking.sort_values("co2_per_capita")
    sns.barplot(data=ranking, x="co2_per_capita", y="country", ax=axes[1, 1], color="#f4a261")
    axes[1, 1].set_title("人口超过 500 万国家 Top 10")
    axes[1, 1].set_xlabel("吨/人")
    axes[1, 1].set_ylabel("国家")

    fig.suptitle("全球 CO2 排放、GDP 与人口关系可视化摘要", fontsize=18)
    plt.tight_layout(rect=[0, 0, 1, 0.97])
    target = FIGURES_DIR / "06_dashboard.png"
    plt.savefig(target, bbox_inches="tight", dpi=220)
    plt.close()
    print(f"saved: {target}")


if __name__ == "__main__":
    main()
