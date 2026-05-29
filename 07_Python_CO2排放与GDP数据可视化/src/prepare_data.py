from __future__ import annotations

import pandas as pd

from project_config import CLEAN_DATA_FILE, RAW_DATA_FILE, ensure_directories


RENAME_COLUMNS = {
    "Entity": "country",
    "Code": "iso_code",
    "Year": "year",
    "Per capita emissions": "co2_per_capita",
    "GDP per capita": "gdp_per_capita",
    "Population": "population",
    "World region according to OWID": "region",
}


def main() -> None:
    ensure_directories()
    if not RAW_DATA_FILE.exists():
        raise FileNotFoundError(f"run download_data.py first: {RAW_DATA_FILE}")

    df = pd.read_csv(RAW_DATA_FILE)
    df = df.rename(columns=RENAME_COLUMNS)

    keep_columns = [col for col in RENAME_COLUMNS.values() if col in df.columns]
    df = df[keep_columns].copy()

    df["year"] = pd.to_numeric(df["year"], errors="coerce").astype("Int64")
    for col in ["co2_per_capita", "gdp_per_capita", "population"]:
        if col in df.columns:
            df[col] = pd.to_numeric(df[col], errors="coerce")

    df["is_country"] = df["iso_code"].astype("string").str.len().eq(3)
    df["decade"] = (df["year"] // 10) * 10
    df["gdp_group"] = pd.cut(
        df["gdp_per_capita"],
        bins=[0, 5000, 15000, 30000, float("inf")],
        labels=["low", "lower_middle", "upper_middle", "high"],
    )

    df = df.dropna(subset=["country", "year"])
    df = df.sort_values(["country", "year"]).reset_index(drop=True)
    df.to_csv(CLEAN_DATA_FILE, index=False, encoding="utf-8-sig")

    print(f"processed shape: {df.shape}")
    print(f"saved: {CLEAN_DATA_FILE}")
    print("missing ratio:")
    print(df[["co2_per_capita", "gdp_per_capita", "population", "region"]].isna().mean().round(3))


if __name__ == "__main__":
    main()
