from __future__ import annotations

from pathlib import Path

import pandas as pd

from project_config import CHECKLIST_MD, CLEAN_DATA_FILE, FIGURES_DIR, ensure_directories


REQUIRED_FIGURES = [
    "01_country_trends.png",
    "02_gdp_co2_bubble.png",
    "03_region_distribution.png",
    "04_latest_ranking.png",
    "05_country_heatmap.png",
    "06_dashboard.png",
]


def main() -> None:
    ensure_directories()
    df = pd.read_csv(CLEAN_DATA_FILE)
    missing_figures = [name for name in REQUIRED_FIGURES if not (FIGURES_DIR / name).exists()]
    if missing_figures:
        raise FileNotFoundError(f"missing figures: {missing_figures}")

    lines = [
        "# 报告材料检查清单",
        "",
        "- [x] 数据来源已确定：Our World in Data - CO2 emissions vs GDP。",
        "- [x] 数据下载地址已记录。",
        "- [x] 原始数据保存在 `data/raw/`。",
        "- [x] 清洗后数据保存在 `data/processed/co2_clean.csv`。",
        "- [x] 核心图表已输出到 `outputs/figures/`。",
        "- [x] 图表文件名使用编号前缀，便于报告引用。",
        "- [x] 报告写作注意事项已记录在阶段文档中。",
        "",
        "## 数据摘要",
        "",
        f"- 清洗数据行数：{len(df)}",
        f"- 年份范围：{int(df['year'].min())}-{int(df['year'].max())}",
        f"- 国家或地区数量：{df['country'].nunique()}",
        "",
        "## 图表清单",
        "",
    ]
    lines.extend(f"- [x] `{name}`" for name in REQUIRED_FIGURES)
    CHECKLIST_MD.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"saved: {CHECKLIST_MD}")


if __name__ == "__main__":
    main()
