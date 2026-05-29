from __future__ import annotations

import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

from plot_utils import save_figure, setup_style
from project_config import CLEAN_DATA_FILE, REPRESENTATIVE_COUNTRIES


def main() -> None:
    setup_style()
    df = pd.read_csv(CLEAN_DATA_FILE)
    plot_df = df[
        (df["country"].isin(REPRESENTATIVE_COUNTRIES))
        & (df["year"] >= 1990)
        & (df["year"] % 5 == 0)
        & df["co2_per_capita"].notna()
    ].copy()
    pivot = plot_df.pivot_table(
        index="country",
        columns="year",
        values="co2_per_capita",
        aggfunc="mean",
    )

    plt.figure(figsize=(13, 5.8))
    sns.heatmap(pivot, cmap="YlGnBu", linewidths=0.4, linecolor="white", cbar_kws={"label": "吨/人"})
    plt.title("主要国家人均 CO2 排放五年间隔热力图")
    plt.xlabel("年份")
    plt.ylabel("国家")
    save_figure("05_country_heatmap.png")


if __name__ == "__main__":
    main()
