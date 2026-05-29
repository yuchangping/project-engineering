from __future__ import annotations

import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

from plot_utils import save_figure, setup_style
from project_config import CLEAN_DATA_FILE


def main() -> None:
    setup_style()
    df = pd.read_csv(CLEAN_DATA_FILE)
    countries = df[df["is_country"] == True].dropna(subset=["co2_per_capita", "region"])
    latest_year = int(countries["year"].max())
    plot_df = countries[countries["year"] == latest_year].copy()

    order = (
        plot_df.groupby("region")["co2_per_capita"]
        .median()
        .sort_values(ascending=False)
        .index.tolist()
    )
    plt.figure(figsize=(12, 7))
    sns.boxplot(data=plot_df, x="co2_per_capita", y="region", order=order, color="#8ecae6")
    sns.stripplot(data=plot_df, x="co2_per_capita", y="region", order=order, color="#1d3557", alpha=0.45, size=3)
    plt.title(f"{latest_year} 年不同地区人均 CO2 排放分布")
    plt.xlabel("人均 CO2 排放（吨/人）")
    plt.ylabel("地区")
    save_figure("03_region_distribution.png")


if __name__ == "__main__":
    main()
