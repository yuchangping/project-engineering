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
        & (df["year"] >= 1960)
        & df["co2_per_capita"].notna()
    ].copy()

    plt.figure(figsize=(12, 7))
    sns.lineplot(data=plot_df, x="year", y="co2_per_capita", hue="country", linewidth=2.2)
    plt.title("主要国家人均 CO2 排放变化趋势")
    plt.xlabel("年份")
    plt.ylabel("人均 CO2 排放（吨/人）")
    plt.legend(title="国家", ncol=2)
    save_figure("01_country_trends.png")


if __name__ == "__main__":
    main()
