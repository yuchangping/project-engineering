from __future__ import annotations

import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

from plot_utils import save_figure, setup_style
from project_config import CLEAN_DATA_FILE


def main() -> None:
    setup_style()
    df = pd.read_csv(CLEAN_DATA_FILE)
    countries = df[df["is_country"] == True].dropna(subset=["co2_per_capita", "population"])
    latest_year = int(countries["year"].max())
    latest = countries[(countries["year"] == latest_year) & (countries["population"] >= 5_000_000)]
    plot_df = latest.sort_values("co2_per_capita", ascending=False).head(20).sort_values("co2_per_capita")

    plt.figure(figsize=(11, 8))
    sns.barplot(data=plot_df, x="co2_per_capita", y="country", hue="region", dodge=False)
    plt.title(f"{latest_year} 年人口超过 500 万国家的人均 CO2 排放排名 Top 20")
    plt.xlabel("人均 CO2 排放（吨/人）")
    plt.ylabel("国家")
    plt.legend(title="地区", bbox_to_anchor=(1.02, 1), loc="upper left")
    save_figure("04_latest_ranking.png")


if __name__ == "__main__":
    main()
