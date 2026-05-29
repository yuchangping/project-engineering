from __future__ import annotations

import json
import math
import urllib.request
from pathlib import Path

import matplotlib.colors as mcolors
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import seaborn as sns
from matplotlib.patches import Polygon, Rectangle
from mpl_toolkits.mplot3d import Axes3D  # noqa: F401

from project_config import CLEAN_DATA_FILE, FIGURES_DIR, REPRESENTATIVE_COUNTRIES, ensure_directories


GEOJSON_URL = "https://raw.githubusercontent.com/datasets/geo-countries/master/data/countries.geojson"
GEOJSON_FILE = Path("data/raw/countries.geojson")

FIGURE_INFO = [
    ("07_各国人均CO2排放空间分布.png", "图7 各国人均 CO2 排放空间分布"),
    ("08_各国人均GDP空间分布.png", "图8 各国人均 GDP 空间分布"),
    ("09_代表国家GDP与CO2双轴趋势.png", "图9 代表国家人均 GDP 与人均 CO2 排放变化趋势"),
    ("10_不同地区人均CO2长期变化.png", "图10 不同地区人均 CO2 排放长期变化"),
    ("11_不同地区CO2排放贡献变化.png", "图11 不同地区 CO2 排放贡献变化"),
    ("12_CO2_GDP_人口相关性热力图.png", "图12 CO2 排放、GDP 与人口变量相关性热力图"),
    ("13_不同GDP水平国家人均CO2分布.png", "图13 不同 GDP 水平国家的人均 CO2 排放分布"),
    ("14_不同人口规模国家人均CO2对比.png", "图14 不同人口规模国家的人均 CO2 排放对比"),
    ("15_主要国家1990与2022人均CO2对比.png", "图15 主要国家 1990 年与 2022 年人均 CO2 排放对比"),
    ("16_主要国家CO2与人口气泡对比.png", "图16 主要国家人均 CO2 排放与人口规模对比"),
    ("17_CO2排放数据可视化分析流程.png", "图17 CO2 排放数据可视化分析流程"),
    ("18_分析问题与可视化方法对应关系.png", "图18 分析问题与可视化方法对应关系"),
    ("19_3D_GDP_CO2_人口散点图.png", "图19 人均 GDP、人均 CO2 排放与人口规模三维关系"),
    ("20_3D_主要国家CO2时序曲面.png", "图20 主要国家人均 CO2 排放时序曲面"),
    ("21_3D_地区人均CO2柱状对比.png", "图21 不同地区人均 CO2 排放均值三维对比"),
    ("22_3D_全球人均CO2空间分布.png", "图22 全球人均 CO2 排放三维空间分布"),
    ("23_3D_代表国家GDP与CO2轨迹.png", "图23 代表国家经济发展与人均 CO2 排放三维轨迹"),
    ("24_3D_2022年GDP_CO2_人口气泡图.png", "图24 2022 年各国 GDP、CO2 排放与人口规模三维气泡图"),
]


def setup_style() -> None:
    ensure_directories()
    plt.rcParams["font.sans-serif"] = ["Microsoft YaHei", "SimHei", "Arial Unicode MS", "DejaVu Sans"]
    plt.rcParams["font.family"] = "sans-serif"
    plt.rcParams["axes.unicode_minus"] = False
    plt.rcParams["figure.dpi"] = 120
    plt.rcParams["savefig.dpi"] = 220
    sns.set_theme(style="whitegrid", font="Microsoft YaHei")


def savefig(name: str) -> None:
    target = FIGURES_DIR / name
    plt.tight_layout()
    plt.savefig(target, bbox_inches="tight", dpi=220)
    plt.close()
    print(f"saved: {target}")


def load_data() -> pd.DataFrame:
    df = pd.read_csv(CLEAN_DATA_FILE)
    df["is_country"] = df["is_country"].astype(str).str.lower().eq("true")
    return df


def latest_complete(df: pd.DataFrame) -> pd.DataFrame:
    countries = df[df["is_country"]].dropna(subset=["co2_per_capita", "gdp_per_capita", "population", "region"])
    latest_year = int(countries["year"].max())
    return countries[countries["year"] == latest_year].copy()


def download_geojson() -> dict | None:
    if GEOJSON_FILE.exists() and GEOJSON_FILE.stat().st_size > 0:
        return json.loads(GEOJSON_FILE.read_text(encoding="utf-8"))
    try:
        request = urllib.request.Request(GEOJSON_URL, headers={"User-Agent": "coursework-visualization"})
        with urllib.request.urlopen(request, timeout=60) as response:
            content = response.read().decode("utf-8")
        GEOJSON_FILE.parent.mkdir(parents=True, exist_ok=True)
        GEOJSON_FILE.write_text(content, encoding="utf-8")
        return json.loads(content)
    except Exception as exc:
        print(f"geojson unavailable, map fallback will be used: {exc}")
        return None


def polygon_rings(geometry: dict) -> list[list[tuple[float, float]]]:
    if not geometry:
        return []
    if geometry["type"] == "Polygon":
        return [[tuple(point[:2]) for point in geometry["coordinates"][0]]]
    if geometry["type"] == "MultiPolygon":
        return [[tuple(point[:2]) for point in poly[0]] for poly in geometry["coordinates"]]
    return []


def country_iso(feature: dict) -> str | None:
    props = feature.get("properties", {})
    for key in ["ISO_A3", "ISO3166-1-Alpha-3", "iso_a3", "ADM0_A3"]:
        value = props.get(key)
        if value and value != "-99":
            return str(value)
    return None


def draw_world_map(values: pd.Series, title: str, cmap: str, filename: str, unit: str, use_log: bool = False) -> None:
    geojson = download_geojson()
    if geojson is None:
        draw_tile_fallback(values, title, cmap, filename, unit)
        return

    values = values.dropna()
    norm_values = np.log10(values.clip(lower=1e-9)) if use_log else values
    norm = mcolors.Normalize(vmin=float(norm_values.quantile(0.05)), vmax=float(norm_values.quantile(0.95)))
    colormap = plt.get_cmap(cmap)

    fig, ax = plt.subplots(figsize=(15, 7.5))
    ax.set_facecolor("#f8fafc")
    for feature in geojson.get("features", []):
        iso = country_iso(feature)
        rings = polygon_rings(feature.get("geometry"))
        raw_value = values.get(iso, np.nan)
        if pd.isna(raw_value):
            facecolor = "#e5e7eb"
        else:
            plot_value = math.log10(max(raw_value, 1e-9)) if use_log else raw_value
            facecolor = colormap(norm(plot_value))
        for ring in rings:
            if len(ring) >= 3:
                ax.add_patch(Polygon(ring, closed=True, facecolor=facecolor, edgecolor="white", linewidth=0.25))

    ax.set_xlim(-180, 180)
    ax.set_ylim(-60, 85)
    ax.set_xticks([])
    ax.set_yticks([])
    ax.set_title(title, fontsize=18, weight="bold")
    sm = plt.cm.ScalarMappable(norm=norm, cmap=colormap)
    cbar = fig.colorbar(sm, ax=ax, shrink=0.62, pad=0.02)
    cbar.set_label(unit)
    savefig(filename)


def draw_tile_fallback(values: pd.Series, title: str, cmap: str, filename: str, unit: str) -> None:
    top = values.dropna().sort_values(ascending=False).head(40)
    plt.figure(figsize=(12, 8))
    sns.barplot(x=top.values, y=top.index, hue=top.index, palette=cmap, legend=False)
    plt.title(title + "（排名替代图）")
    plt.xlabel(unit)
    plt.ylabel("国家代码")
    savefig(filename)


def plot_07_08_maps(df: pd.DataFrame) -> None:
    latest = latest_complete(df)
    values_co2 = latest.set_index("iso_code")["co2_per_capita"]
    values_gdp = latest.set_index("iso_code")["gdp_per_capita"]
    draw_world_map(values_co2, "各国人均 CO2 排放空间分布", "Blues", "07_各国人均CO2排放空间分布.png", "吨/人")
    draw_world_map(values_gdp, "各国人均 GDP 空间分布", "Greens", "08_各国人均GDP空间分布.png", "国际美元", use_log=True)


def plot_09_dual_axis(df: pd.DataFrame) -> None:
    countries = ["China", "United States", "India", "Germany"]
    plot_df = df[df["country"].isin(countries) & (df["year"] >= 1960)].dropna(subset=["gdp_per_capita", "co2_per_capita"])
    fig, axes = plt.subplots(2, 2, figsize=(14, 9), sharex=True)
    colors = {"gdp": "#1d4ed8", "co2": "#ea580c"}
    for ax, country in zip(axes.flat, countries):
        sub = plot_df[plot_df["country"] == country]
        ax2 = ax.twinx()
        ax.plot(sub["year"], sub["gdp_per_capita"], color=colors["gdp"], linewidth=2, label="人均 GDP")
        ax2.plot(sub["year"], sub["co2_per_capita"], color=colors["co2"], linewidth=2, label="人均 CO2")
        ax.set_title(country)
        ax.set_ylabel("人均 GDP")
        ax2.set_ylabel("吨/人")
        ax.grid(alpha=0.25)
    fig.suptitle("代表国家人均 GDP 与人均 CO2 排放变化趋势", fontsize=18, weight="bold")
    savefig("09_代表国家GDP与CO2双轴趋势.png")


def plot_10_region_facet(df: pd.DataFrame) -> None:
    countries = df[df["is_country"] & (df["year"] >= 1950)].dropna(subset=["region", "co2_per_capita"])
    trend = countries.groupby(["year", "region"], as_index=False)["co2_per_capita"].median()
    g = sns.FacetGrid(trend, col="region", col_wrap=3, height=3.2, aspect=1.45, sharey=False)
    g.map_dataframe(sns.lineplot, x="year", y="co2_per_capita", color="#1d4ed8", linewidth=2)
    g.set_axis_labels("年份", "吨/人")
    g.set_titles("{col_name}")
    g.fig.suptitle("不同地区人均 CO2 排放长期变化", y=1.03, fontsize=18, weight="bold")
    plt.savefig(FIGURES_DIR / "10_不同地区人均CO2长期变化.png", bbox_inches="tight", dpi=220)
    plt.close()
    print(f"saved: {FIGURES_DIR / '10_不同地区人均CO2长期变化.png'}")


def plot_11_stacked_area(df: pd.DataFrame) -> None:
    countries = df[df["is_country"] & (df["year"] >= 1950)].dropna(subset=["region", "co2_per_capita", "population"])
    countries["estimated_total_co2"] = countries["co2_per_capita"] * countries["population"] / 1e9
    area = countries.groupby(["year", "region"], as_index=False)["estimated_total_co2"].sum()
    pivot = area.pivot(index="year", columns="region", values="estimated_total_co2").fillna(0)
    pivot = pivot[pivot.sum().sort_values(ascending=False).index]
    fig, ax = plt.subplots(figsize=(13, 7))
    ax.stackplot(pivot.index, pivot.T.values, labels=pivot.columns, alpha=0.9)
    ax.set_title("不同地区 CO2 排放贡献变化", fontsize=18, weight="bold")
    ax.set_xlabel("年份")
    ax.set_ylabel("估算 CO2 排放量（十亿吨）")
    ax.legend(loc="upper left", bbox_to_anchor=(1.01, 1))
    savefig("11_不同地区CO2排放贡献变化.png")


def plot_12_correlation(df: pd.DataFrame) -> None:
    cols = ["year", "co2_per_capita", "gdp_per_capita", "population"]
    labels = ["年份", "人均 CO2", "人均 GDP", "人口"]
    corr = df[df["is_country"]][cols].corr(numeric_only=True)
    corr.index = labels
    corr.columns = labels
    plt.figure(figsize=(8, 7))
    sns.heatmap(corr, annot=True, fmt=".2f", cmap="vlag", center=0, linewidths=0.8, cbar_kws={"label": "相关系数"})
    plt.title("CO2 排放、GDP 与人口变量相关性", fontsize=16, weight="bold")
    savefig("12_CO2_GDP_人口相关性热力图.png")


def plot_13_gdp_group_box(df: pd.DataFrame) -> None:
    latest = latest_complete(df).dropna(subset=["gdp_group"])
    order = ["low", "lower_middle", "upper_middle", "high"]
    labels = ["低收入", "中低收入", "中高收入", "高收入"]
    latest["gdp_group_cn"] = latest["gdp_group"].map(dict(zip(order, labels)))
    plt.figure(figsize=(11, 7))
    sns.boxplot(data=latest, x="gdp_group_cn", y="co2_per_capita", hue="gdp_group_cn", palette="Set2", legend=False)
    sns.stripplot(data=latest, x="gdp_group_cn", y="co2_per_capita", color="#111827", alpha=0.35, size=3)
    plt.title("不同 GDP 水平国家的人均 CO2 排放分布", fontsize=16, weight="bold")
    plt.xlabel("GDP 分组")
    plt.ylabel("人均 CO2 排放（吨/人）")
    savefig("13_不同GDP水平国家人均CO2分布.png")


def plot_14_population_group(df: pd.DataFrame) -> None:
    latest = latest_complete(df)
    latest["population_group"] = pd.cut(
        latest["population"],
        bins=[0, 5_000_000, 30_000_000, 100_000_000, float("inf")],
        labels=["小人口国家", "中等人口国家", "大人口国家", "超大人口国家"],
    )
    summary = latest.groupby("population_group", observed=True, as_index=False)["co2_per_capita"].mean()
    plt.figure(figsize=(10, 7))
    ax = sns.barplot(data=summary, x="population_group", y="co2_per_capita", hue="population_group", palette="viridis", legend=False)
    for container in ax.containers:
        ax.bar_label(container, fmt="%.2f")
    plt.title("不同人口规模国家的人均 CO2 排放对比", fontsize=16, weight="bold")
    plt.xlabel("人口规模分组")
    plt.ylabel("人均 CO2 排放均值（吨/人）")
    savefig("14_不同人口规模国家人均CO2对比.png")


def plot_15_slope(df: pd.DataFrame) -> None:
    countries = REPRESENTATIVE_COUNTRIES
    sub = df[df["country"].isin(countries) & df["year"].isin([1990, 2022])].dropna(subset=["co2_per_capita"])
    pivot = sub.pivot_table(index="country", columns="year", values="co2_per_capita", aggfunc="mean").dropna()
    fig, ax = plt.subplots(figsize=(9, 7))
    for country, row in pivot.iterrows():
        color = "#ea580c" if row[2022] > row[1990] else "#1d4ed8"
        ax.plot([1990, 2022], [row[1990], row[2022]], marker="o", linewidth=2.5, color=color)
        ax.text(1988.5, row[1990], country, ha="right", va="center", fontsize=9)
        ax.text(2023.5, row[2022], f"{country} {row[2022]:.1f}", ha="left", va="center", fontsize=9)
    ax.set_xlim(1983, 2030)
    ax.set_xticks([1990, 2022])
    ax.set_ylabel("人均 CO2 排放（吨/人）")
    ax.set_title("主要国家 1990 年与 2022 年人均 CO2 排放对比", fontsize=16, weight="bold")
    savefig("15_主要国家1990与2022人均CO2对比.png")


def plot_16_bubble_ranking(df: pd.DataFrame) -> None:
    countries = REPRESENTATIVE_COUNTRIES + ["Brazil", "Russia", "Canada"]
    latest = latest_complete(df)
    plot_df = latest[latest["country"].isin(countries)].sort_values("co2_per_capita", ascending=False)
    sizes = (plot_df["population"] / plot_df["population"].max()) * 1800 + 100
    plt.figure(figsize=(12, 7))
    sns.scatterplot(data=plot_df, x="country", y="co2_per_capita", hue="region", size=sizes, sizes=(100, 1800), alpha=0.7)
    plt.xticks(rotation=30, ha="right")
    plt.title("主要国家人均 CO2 排放与人口规模对比", fontsize=16, weight="bold")
    plt.xlabel("国家")
    plt.ylabel("人均 CO2 排放（吨/人）")
    plt.legend(bbox_to_anchor=(1.02, 1), loc="upper left")
    savefig("16_主要国家CO2与人口气泡对比.png")


def plot_17_pipeline() -> None:
    steps = ["数据下载", "原始数据检查", "字段标准化", "缺失值处理", "探索性分析", "图表绘制", "结果讨论", "复现验证"]
    fig, ax = plt.subplots(figsize=(15, 4.5))
    ax.axis("off")
    for i, step in enumerate(steps):
        x = i * 1.75
        rect = Rectangle((x, 0.45), 1.35, 0.65, facecolor="#dbeafe", edgecolor="#1d4ed8", linewidth=1.5)
        ax.add_patch(rect)
        ax.text(x + 0.675, 0.775, step, ha="center", va="center", fontsize=11)
        if i < len(steps) - 1:
            ax.annotate("", xy=(x + 1.62, 0.775), xytext=(x + 1.38, 0.775), arrowprops=dict(arrowstyle="->", color="#1d4ed8", lw=2))
    ax.set_xlim(-0.2, len(steps) * 1.75 - 0.2)
    ax.set_ylim(0, 1.6)
    ax.set_title("CO2 排放数据可视化分析流程", fontsize=17, weight="bold")
    savefig("17_CO2排放数据可视化分析流程.png")


def plot_18_method_matrix() -> None:
    rows = [
        ["时间趋势", "year, co2_per_capita", "折线图", "观察长期变化"],
        ["变量关系", "gdp, co2, population", "散点气泡图", "表达多变量关系"],
        ["地区分布", "region, co2", "箱线图", "比较分布差异"],
        ["国家排名", "country, co2", "条形图", "展示高低排序"],
        ["二维变化", "country, year, co2", "热力图", "展示矩阵模式"],
        ["综合展示", "多字段", "综合图", "汇总核心发现"],
    ]
    columns = ["分析问题", "数据字段", "图表类型", "表达目的"]
    fig, ax = plt.subplots(figsize=(13, 5.5))
    ax.axis("off")
    table = ax.table(cellText=rows, colLabels=columns, loc="center", cellLoc="center", colColours=["#dbeafe"] * 4)
    table.auto_set_font_size(False)
    table.set_fontsize(11)
    table.scale(1, 1.7)
    for key, cell in table.get_celld().items():
        cell.set_edgecolor("#9ca3af")
        if key[0] == 0:
            cell.set_text_props(weight="bold")
    ax.set_title("分析问题与可视化方法对应关系", fontsize=17, weight="bold", pad=18)
    savefig("18_分析问题与可视化方法对应关系.png")


def plot_19_3d_scatter(df: pd.DataFrame) -> None:
    latest = latest_complete(df)
    fig = plt.figure(figsize=(12, 8))
    ax = fig.add_subplot(111, projection="3d")
    regions = latest["region"].dropna().unique()
    palette = dict(zip(regions, sns.color_palette("tab10", len(regions))))
    for region, sub in latest.groupby("region"):
        sizes = np.sqrt(sub["population"] / sub["population"].max()) * 90 + 10
        ax.scatter(np.log10(sub["gdp_per_capita"]), sub["co2_per_capita"], np.log10(sub["population"]), s=sizes, alpha=0.62, color=palette[region], label=region)
    reps = latest[latest["country"].isin(REPRESENTATIVE_COUNTRIES)]
    for _, row in reps.iterrows():
        ax.text(np.log10(row["gdp_per_capita"]), row["co2_per_capita"], np.log10(row["population"]), row["country"], fontsize=8)
    ax.set_title("人均 GDP、人均 CO2 排放与人口规模三维关系", fontsize=16, weight="bold")
    ax.set_xlabel("log10(人均 GDP)")
    ax.set_ylabel("人均 CO2（吨/人）")
    ax.set_zlabel("log10(人口)")
    ax.legend(loc="upper left", bbox_to_anchor=(1.02, 1))
    savefig("19_3D_GDP_CO2_人口散点图.png")


def plot_20_3d_surface(df: pd.DataFrame) -> None:
    sub = df[df["country"].isin(REPRESENTATIVE_COUNTRIES) & (df["year"] >= 1990) & (df["year"] % 5 == 0)].dropna(subset=["co2_per_capita"])
    pivot = sub.pivot_table(index="country", columns="year", values="co2_per_capita", aggfunc="mean").reindex(REPRESENTATIVE_COUNTRIES).dropna()
    x = np.arange(len(pivot.columns))
    y = np.arange(len(pivot.index))
    X, Y = np.meshgrid(x, y)
    Z = pivot.values
    fig = plt.figure(figsize=(13, 8))
    ax = fig.add_subplot(111, projection="3d")
    surf = ax.plot_surface(X, Y, Z, cmap="YlGnBu", edgecolor="white", linewidth=0.35, alpha=0.95)
    ax.set_xticks(x[::2])
    ax.set_xticklabels(pivot.columns[::2], rotation=25)
    ax.set_yticks(y)
    ax.set_yticklabels(pivot.index)
    ax.set_xlabel("年份")
    ax.set_ylabel("国家")
    ax.set_zlabel("吨/人")
    ax.set_title("主要国家人均 CO2 排放时序曲面", fontsize=16, weight="bold")
    fig.colorbar(surf, shrink=0.55, pad=0.1, label="吨/人")
    savefig("20_3D_主要国家CO2时序曲面.png")


def plot_21_3d_region_bars(df: pd.DataFrame) -> None:
    countries = df[df["is_country"] & (df["year"] >= 1990)].dropna(subset=["region", "co2_per_capita"])
    countries["period"] = pd.cut(countries["year"], bins=[1989, 1999, 2009, 2019, 2025], labels=["1990s", "2000s", "2010s", "2020s"])
    summary = countries.groupby(["region", "period"], observed=True)["co2_per_capita"].mean().reset_index()
    regions = list(summary["region"].unique())
    periods = ["1990s", "2000s", "2010s", "2020s"]
    fig = plt.figure(figsize=(13, 8))
    ax = fig.add_subplot(111, projection="3d")
    cmap = plt.get_cmap("viridis")
    for i, region in enumerate(regions):
        for j, period in enumerate(periods):
            value = summary[(summary["region"] == region) & (summary["period"] == period)]["co2_per_capita"]
            if not value.empty:
                ax.bar3d(i, j, 0, 0.55, 0.55, float(value.iloc[0]), color=cmap(i / max(len(regions) - 1, 1)), alpha=0.88)
    ax.set_xticks(np.arange(len(regions)) + 0.25)
    ax.set_xticklabels(regions, rotation=25, ha="right")
    ax.set_yticks(np.arange(len(periods)) + 0.25)
    ax.set_yticklabels(periods)
    ax.set_zlabel("吨/人")
    ax.set_title("不同地区人均 CO2 排放均值三维对比", fontsize=16, weight="bold")
    savefig("21_3D_地区人均CO2柱状对比.png")


def feature_centroid(feature: dict) -> tuple[float, float] | None:
    points = []
    for ring in polygon_rings(feature.get("geometry")):
        points.extend(ring[:: max(len(ring) // 40, 1)])
    if not points:
        return None
    lon = float(np.mean([p[0] for p in points]))
    lat = float(np.mean([p[1] for p in points]))
    return lon, lat


def lonlat_to_xyz(lon: float, lat: float, radius: float = 1.0) -> tuple[float, float, float]:
    lon_r = math.radians(lon)
    lat_r = math.radians(lat)
    x = radius * math.cos(lat_r) * math.cos(lon_r)
    y = radius * math.cos(lat_r) * math.sin(lon_r)
    z = radius * math.sin(lat_r)
    return x, y, z


def plot_22_3d_globe(df: pd.DataFrame) -> None:
    latest = latest_complete(df)
    geojson = download_geojson()
    fig = plt.figure(figsize=(10, 10))
    ax = fig.add_subplot(111, projection="3d")
    u = np.linspace(0, 2 * np.pi, 80)
    v = np.linspace(0, np.pi, 40)
    xs = np.outer(np.cos(u), np.sin(v))
    ys = np.outer(np.sin(u), np.sin(v))
    zs = np.outer(np.ones_like(u), np.cos(v))
    ax.plot_surface(xs, ys, zs, color="#dbeafe", alpha=0.22, linewidth=0)
    norm = mcolors.Normalize(vmin=latest["co2_per_capita"].quantile(0.05), vmax=latest["co2_per_capita"].quantile(0.95))
    cmap = plt.get_cmap("Blues")
    if geojson:
        rows = latest.set_index("iso_code")
        for feature in geojson.get("features", []):
            iso = country_iso(feature)
            if iso not in rows.index:
                continue
            centroid = feature_centroid(feature)
            if centroid is None:
                continue
            lon, lat = centroid
            x, y, z = lonlat_to_xyz(lon, lat, 1.04)
            value = rows.loc[iso, "co2_per_capita"]
            ax.scatter(x, y, z, s=12 + min(value, 30) * 4, color=cmap(norm(value)), alpha=0.8)
    ax.set_title("全球人均 CO2 排放三维空间分布", fontsize=16, weight="bold")
    ax.set_axis_off()
    ax.view_init(elev=20, azim=120)
    savefig("22_3D_全球人均CO2空间分布.png")


def plot_23_3d_trajectory(df: pd.DataFrame) -> None:
    sub = df[df["country"].isin(REPRESENTATIVE_COUNTRIES) & (df["year"] >= 1990)].dropna(subset=["gdp_per_capita", "co2_per_capita"])
    fig = plt.figure(figsize=(12, 8))
    ax = fig.add_subplot(111, projection="3d")
    palette = sns.color_palette("tab10", len(REPRESENTATIVE_COUNTRIES))
    for color, country in zip(palette, REPRESENTATIVE_COUNTRIES):
        c = sub[sub["country"] == country].sort_values("year")
        ax.plot(c["year"], np.log10(c["gdp_per_capita"]), c["co2_per_capita"], color=color, linewidth=2.4, label=country)
        if not c.empty:
            last = c.iloc[-1]
            ax.text(last["year"], np.log10(last["gdp_per_capita"]), last["co2_per_capita"], country, fontsize=8)
    ax.set_title("代表国家经济发展与人均 CO2 排放三维轨迹", fontsize=16, weight="bold")
    ax.set_xlabel("年份")
    ax.set_ylabel("log10(人均 GDP)")
    ax.set_zlabel("人均 CO2（吨/人）")
    ax.legend(loc="upper left", bbox_to_anchor=(1.02, 1))
    savefig("23_3D_代表国家GDP与CO2轨迹.png")


def plot_24_3d_bubble(df: pd.DataFrame) -> None:
    latest = latest_complete(df)
    fig = plt.figure(figsize=(12, 8))
    ax = fig.add_subplot(111, projection="3d")
    regions = latest["region"].dropna().unique()
    palette = dict(zip(regions, sns.color_palette("Set2", len(regions))))
    for region, sub in latest.groupby("region"):
        sizes = np.sqrt(sub["population"] / latest["population"].max()) * 260 + 12
        ax.scatter(np.log10(sub["gdp_per_capita"]), sub["co2_per_capita"], np.log10(sub["population"]), s=sizes, alpha=0.55, color=palette[region], label=region)
    for _, row in latest[latest["country"].isin(REPRESENTATIVE_COUNTRIES)].iterrows():
        ax.text(np.log10(row["gdp_per_capita"]), row["co2_per_capita"], np.log10(row["population"]), row["country"], fontsize=8)
    ax.set_title("2022 年各国 GDP、CO2 排放与人口规模三维气泡图", fontsize=16, weight="bold")
    ax.set_xlabel("log10(人均 GDP)")
    ax.set_ylabel("人均 CO2（吨/人）")
    ax.set_zlabel("log10(人口)")
    ax.legend(loc="upper left", bbox_to_anchor=(1.02, 1), fontsize=8)
    savefig("24_3D_2022年GDP_CO2_人口气泡图.png")


def main() -> None:
    setup_style()
    df = load_data()
    plot_07_08_maps(df)
    plot_09_dual_axis(df)
    plot_10_region_facet(df)
    plot_11_stacked_area(df)
    plot_12_correlation(df)
    plot_13_gdp_group_box(df)
    plot_14_population_group(df)
    plot_15_slope(df)
    plot_16_bubble_ranking(df)
    plot_17_pipeline()
    plot_18_method_matrix()
    plot_19_3d_scatter(df)
    plot_20_3d_surface(df)
    plot_21_3d_region_bars(df)
    plot_22_3d_globe(df)
    plot_23_3d_trajectory(df)
    plot_24_3d_bubble(df)


if __name__ == "__main__":
    main()
