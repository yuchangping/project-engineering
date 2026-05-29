from __future__ import annotations

import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

from plot_utils import save_figure, setup_style
from project_config import CLEAN_DATA_FILE, REPRESENTATIVE_COUNTRIES


def main() -> None:
    setup_style()
    df = pd.read_csv(CLEAN_DATA_FILE)
    countries = df[df["is_country"] == True].dropna(
        subset=["co2_per_capita", "gdp_per_capita", "population", "region"]
    )
    latest_year = int(countries["year"].max())
    plot_df = countries[countries["year"] == latest_year].copy()
    plot_df["bubble_size"] = (plot_df["population"] / plot_df["population"].max()) * 1800 + 30

    plt.figure(figsize=(12, 7))
    ax = sns.scatterplot(
        data=plot_df,
        x="gdp_per_capita",
        y="co2_per_capita",
        hue="region",
        size="bubble_size",
        sizes=(30, 1400),
        alpha=0.65,
        edgecolor="white",
        linewidth=0.5,
    )
    ax.set_xscale("log")
    for _, row in plot_df[plot_df["country"].isin(REPRESENTATIVE_COUNTRIES)].iterrows():
        ax.text(row["gdp_per_capita"], row["co2_per_capita"], row["country"], fontsize=8)

    plt.title(f"{latest_year} 年各国人均 GDP 与人均 CO2 排放关系")
    plt.xlabel("人均 GDP（对数刻度）")
    plt.ylabel("人均 CO2 排放（吨/人）")
    plt.legend(title="地区/人口规模", bbox_to_anchor=(1.02, 1), loc="upper left")
    save_figure("02_gdp_co2_bubble.png")


if __name__ == "__main__":
    main()
