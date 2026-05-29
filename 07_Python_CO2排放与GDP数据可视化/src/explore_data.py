from __future__ import annotations

import pandas as pd

from project_config import (
    CLEAN_DATA_FILE,
    REPRESENTATIVE_COUNTRIES,
    REPRESENTATIVE_COUNTRIES_FILE,
    SUMMARY_BY_REGION_FILE,
    TOP_EMITTERS_FILE,
    ensure_directories,
)


def main() -> None:
    ensure_directories()
    df = pd.read_csv(CLEAN_DATA_FILE)
    countries = df[df["is_country"] == True].copy()

    usable = countries.dropna(subset=["region", "co2_per_capita", "gdp_per_capita"])
    summary = (
        usable.groupby(["year", "region"], as_index=False)
        .agg(
            country_count=("country", "nunique"),
            co2_per_capita_mean=("co2_per_capita", "mean"),
            co2_per_capita_median=("co2_per_capita", "median"),
            gdp_per_capita_median=("gdp_per_capita", "median"),
            population_sum=("population", "sum"),
        )
        .sort_values(["year", "region"])
    )
    summary.to_csv(SUMMARY_BY_REGION_FILE, index=False, encoding="utf-8-sig")

    latest_year = int(usable["year"].max())
    latest = usable[usable["year"] == latest_year].copy()
    top = latest.sort_values("co2_per_capita", ascending=False).head(30)
    top.to_csv(TOP_EMITTERS_FILE, index=False, encoding="utf-8-sig")

    reps = latest[latest["country"].isin(REPRESENTATIVE_COUNTRIES)].sort_values("country")
    reps.to_csv(REPRESENTATIVE_COUNTRIES_FILE, index=False, encoding="utf-8-sig")

    corr = usable[["co2_per_capita", "gdp_per_capita", "population"]].corr(numeric_only=True)
    print(f"year range: {int(countries['year'].min())}-{int(countries['year'].max())}")
    print(f"country count: {countries['country'].nunique()}")
    print(f"latest complete analysis year: {latest_year}")
    print("correlation:")
    print(corr.round(3))
    print(f"saved: {SUMMARY_BY_REGION_FILE}")
    print(f"saved: {TOP_EMITTERS_FILE}")
    print(f"saved: {REPRESENTATIVE_COUNTRIES_FILE}")


if __name__ == "__main__":
    main()
