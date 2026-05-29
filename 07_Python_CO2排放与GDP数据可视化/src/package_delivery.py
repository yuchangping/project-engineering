from __future__ import annotations

import shutil
import zipfile
from pathlib import Path


ROOT = Path.cwd()
DELIVERY = ROOT / "交付文件夹"
ZIP_PATH = ROOT / "数据可视化大作业_交付文件夹.zip"


def copy_tree(src: Path, dst: Path, patterns: tuple[str, ...] | None = None) -> None:
    dst.mkdir(parents=True, exist_ok=True)
    files = []
    if patterns:
        for pattern in patterns:
            files.extend(src.glob(pattern))
    else:
        files = [p for p in src.rglob("*") if p.is_file()]
    for file in files:
        if file.is_file():
            rel = file.relative_to(src)
            target = dst / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(file, target)


def write_readme() -> None:
    readme = DELIVERY / "文件夹梳理.md"
    text = """# 数据可视化大作业交付文件夹梳理

## 1. 文件夹说明

本交付文件夹整理了本次数据可视化大作业的完整成果，包括数据集、处理后数据、可视化图片、实验报告、调研报告、PPT 制作提示词、作图提示词与 Python 源码。

## 2. 目录结构

```text
交付文件夹/
├── 01_数据集/
│   ├── raw/
│   └── processed/
├── 02_可视化图片/
├── 03_实验报告/
├── 04_调研报告/
├── 05_PPT与作图提示词/
├── 06_项目文档/
└── 07_源码/
```

## 3. 重点文件

- `03_实验报告/数据可视化实验报告_全图版_Times_单倍行距.docx`：最终实验报告，已插入 24 张图。
- `04_调研报告/数据可视化调研报告_指定结构_Times_单倍行距.docx`：按指定结构整理的调研报告。
- `02_可视化图片/`：全部输出图片，共 24 张。
- `01_数据集/raw/co2_emissions_vs_gdp.csv`：原始主数据集。
- `01_数据集/processed/co2_clean.csv`：清洗后分析数据。
- `05_PPT与作图提示词/PPT制作思路与逐页提示词.md`：PPT 制作提示词。
- `05_PPT与作图提示词/扩展可视化作图提示词与3D图设计.md`：扩展图与 3D 图提示词。

## 4. 图表清单

1. 主要国家人均 CO2 排放变化趋势
2. 各国人均 GDP 与人均 CO2 排放关系
3. 不同地区人均 CO2 排放分布
4. 人口超过 500 万国家的人均 CO2 排放排名
5. 主要国家人均 CO2 排放五年间隔热力图
6. 全球 CO2 排放、GDP 与人口关系可视化摘要
7. 各国人均 CO2 排放空间分布
8. 各国人均 GDP 空间分布
9. 代表国家人均 GDP 与人均 CO2 排放变化趋势
10. 不同地区人均 CO2 排放长期变化
11. 不同地区 CO2 排放贡献变化
12. CO2 排放、GDP 与人口变量相关性热力图
13. 不同 GDP 水平国家的人均 CO2 排放分布
14. 不同人口规模国家的人均 CO2 排放对比
15. 主要国家 1990 年与 2022 年人均 CO2 排放对比
16. 主要国家人均 CO2 排放与人口规模对比
17. CO2 排放数据可视化分析流程
18. 分析问题与可视化方法对应关系
19. 人均 GDP、人均 CO2 排放与人口规模三维关系
20. 主要国家人均 CO2 排放时序曲面
21. 不同地区人均 CO2 排放均值三维对比
22. 全球人均 CO2 排放三维空间分布
23. 代表国家经济发展与人均 CO2 排放三维轨迹
24. 2022 年各国 GDP、CO2 排放与人口规模三维气泡图

## 5. 复现方式

在项目根目录运行：

```powershell
python .\\src\\run_all.py
python .\\src\\generate_extended_figures.py
python .\\src\\generate_final_report_with_all_figures.py
```

说明：图7、图8、图22 原计划使用在线国家边界 GeoJSON 绘制地图。生成时在线边界数据连接不稳定，脚本自动使用可复现的替代图输出。若后续网络稳定，可重新运行 `generate_extended_figures.py` 尝试生成完整地图。

## 6. 数据来源

- Our World in Data. CO2 emissions per capita vs. GDP per capita. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv
- Our World in Data. CO2 emissions vs GDP metadata. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json
"""
    readme.write_text(text, encoding="utf-8")


def package() -> None:
    if DELIVERY.exists():
        shutil.rmtree(DELIVERY)
    DELIVERY.mkdir()

    copy_tree(ROOT / "data/raw", DELIVERY / "01_数据集/raw", ("*.csv", "*.json", "*.geojson"))
    copy_tree(ROOT / "data/processed", DELIVERY / "01_数据集/processed", ("*.csv",))
    copy_tree(ROOT / "outputs/figures", DELIVERY / "02_可视化图片", ("*.png",))
    copy_tree(ROOT / "docs", DELIVERY / "03_实验报告", ("数据可视化实验报告_全图版*",))
    copy_tree(ROOT / "docs", DELIVERY / "04_调研报告", ("数据可视化调研报告_指定结构*", "数据可视化调研报告_扩充版*"))
    copy_tree(ROOT / "docs", DELIVERY / "05_PPT与作图提示词", ("PPT制作思路与逐页提示词.md", "扩展可视化作图提示词与3D图设计.md"))
    editable_ppt = ROOT / "docs" / "数据可视化答辩PPT_可编辑版.pptx"
    if editable_ppt.exists():
        shutil.copy2(editable_ppt, DELIVERY / "05_PPT与作图提示词" / editable_ppt.name)
    element_ppt = ROOT / "docs" / "数据可视化答辩PPT_图片元素拆解可编辑版.pptx"
    if element_ppt.exists():
        shutil.copy2(element_ppt, DELIVERY / "05_PPT与作图提示词" / element_ppt.name)
    element_dir = ROOT / "docs" / "PPT元素拆解素材"
    if element_dir.exists():
        copy_tree(element_dir, DELIVERY / "05_PPT与作图提示词/PPT元素拆解素材")
    ppt_images = ROOT / "docs" / "GPTImage2生成PPT页面"
    if ppt_images.exists():
        copy_tree(ppt_images, DELIVERY / "05_PPT与作图提示词/GPTImage2生成PPT页面", ("*.png",))
    ppt_jobs = ROOT / "交付文件夹" / "05_PPT与作图提示词"
    if ppt_jobs.exists():
        for name in ["gptimage2_ppt_pages.jsonl", "运行GPTImage2生成命令.md"]:
            src = ppt_jobs / name
            if src.exists():
                shutil.copy2(src, DELIVERY / "05_PPT与作图提示词" / name)
    copy_tree(ROOT / "docs", DELIVERY / "06_项目文档", ("项目工作详细分阶段.md", "分阶段执行计划与测试.md", "架构概览.md", "报告材料检查清单.md", "阶段执行进度记录.docx"))
    copy_tree(ROOT / "src", DELIVERY / "07_源码", ("*.py",))
    shutil.copy2(ROOT / "AGENTS.md", DELIVERY / "AGENTS.md")
    shutil.copy2(ROOT / "requirements.txt", DELIVERY / "requirements.txt")
    write_readme()

    if ZIP_PATH.exists():
        ZIP_PATH.unlink()
    with zipfile.ZipFile(ZIP_PATH, "w", compression=zipfile.ZIP_DEFLATED) as zf:
        for file in DELIVERY.rglob("*"):
            if file.is_file():
                zf.write(file, file.relative_to(DELIVERY.parent))
    print(f"delivery folder: {DELIVERY}")
    print(f"zip package: {ZIP_PATH}")


if __name__ == "__main__":
    package()
