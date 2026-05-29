from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.shared import Cm, Pt

from project_config import DOCS_DIR, FIGURES_DIR, ROOT_DIR, ensure_directories


TITLE = "全球 CO2 排放、经济发展与人口规模关系可视化分析"
STUDENT_NAME = "张景涵"
STUDENT_ID = "201011211058"
MAJOR = "计算机科学与技术"
CLASS_NAME = "2012级"
TEACHER = "骆岩林"
TERM = "2012 学年— 2013 学年第 1 学期"

FIGURES = [
    ("01_country_trends.png", "图1 主要国家人均 CO2 排放变化趋势"),
    ("02_gdp_co2_bubble.png", "图2 各国人均 GDP 与人均 CO2 排放关系"),
    ("03_region_distribution.png", "图3 不同地区人均 CO2 排放分布"),
    ("04_latest_ranking.png", "图4 人口超过 500 万国家的人均 CO2 排放排名"),
    ("05_country_heatmap.png", "图5 主要国家人均 CO2 排放五年间隔热力图"),
    ("06_dashboard.png", "图6 全球 CO2 排放、GDP 与人口关系可视化摘要"),
]


def paragraph_text() -> dict[str, list[str]]:
    return {
        "选题背景与意义": [
            "　　全球气候变化和能源消费结构调整使碳排放问题成为社会发展中的重要议题。不同国家在工业化阶段、能源结构、人口规模和经济发展水平方面存在差异，人均 CO2 排放水平也呈现明显差别。单纯观察总量容易受到人口规模影响，单纯观察人均指标又可能忽略经济发展阶段。因此，将人均 CO2 排放、人均 GDP 和人口规模结合起来进行可视化分析，有助于从多维视角理解全球碳排放格局。",
            "　　本实验选择 Our World in Data 提供的 CO2 emissions vs GDP 数据集作为研究对象，围绕国家、年份、地区、人均排放、人均 GDP 和人口等字段开展分析。选题具有较强现实意义，也适合体现数据可视化课程中关于数据预处理、视觉编码、统计图形选择、图表叙事和结果解释等知识点。",
        ],
        "与课程相关的知识点": [
            "　　本实验涉及数据可视化课程中的多个知识点。数据层面包括公开数据获取、字段理解、缺失值检查、数据清洗、分组聚合和派生字段构造。图形层面包括折线图、散点气泡图、箱线图、条形图、热力图和综合组图等常见可视化形式。视觉编码层面包括使用位置表达数值大小，使用颜色表达地区类别，使用点大小表达人口规模，使用排序增强排名可读性。",
            "　　在结果表达方面，实验强调图表标题、坐标轴、单位、图例和图题的规范性。报告撰写遵循图表先引用后展示、图题置于图下方、术语统一、段落精简等要求，使图表不仅具备审美效果，而且能够服务于分析结论。",
        ],
        "实验目的": [
            "　　实验目的包括三个方面。第一，掌握公开数据集的下载、保存和元数据记录方法，形成可复现的数据获取流程。第二，掌握 Python 中 pandas、matplotlib 和 seaborn 等工具的基本使用方法，能够完成数据清洗、统计摘要和多类型图表绘制。第三，通过对 CO2 排放、人均 GDP 和人口规模关系的可视化分析，理解不同图表类型在表达时间变化、变量关系、地区分布和排名对比时的适用场景。",
        ],
        "实验内容": [
            "　　实验内容主要包括数据获取、数据处理、探索性分析、图表设计和结果讨论五个部分。数据获取部分从 Our World in Data 下载 CO2 emissions vs GDP 数据集及其元数据。数据处理部分对字段进行统一命名，对年份、排放、GDP 和人口字段进行数值化处理，并构造国家标记、年代和 GDP 分组字段。探索性分析部分统计年份范围、国家数量、缺失比例、地区汇总和最新年份排名。",
            "　　可视化部分共生成六类图表。折线图用于比较主要国家的人均 CO2 排放长期变化。散点气泡图用于表达人均 GDP、人均 CO2 排放和人口规模之间的关系。箱线图用于展示不同地区的人均排放分布差异。条形图用于表现最新年份的高排放国家排名。热力图用于观察主要国家在不同年份的人均排放变化。综合图用于将核心发现集中呈现，便于报告和 PPT 展示。",
        ],
        "实验方法与步骤": [
            "（1）建立项目目录。项目设置 data/raw、data/processed、outputs/figures、src 和 docs 等目录，分别存放原始数据、处理后数据、输出图表、Python 脚本和说明文档。",
            "（2）下载数据。通过 Python 脚本访问 Our World in Data 的 CSV 接口，将主数据集保存为 data/raw/co2_emissions_vs_gdp.csv，同时保存元数据文件。",
            "（3）清洗数据。使用 pandas 读取原始 CSV，将 Entity、Code、Year、Per capita emissions、GDP per capita、Population 和 World region according to OWID 等字段重命名为统一的英文小写字段，并完成类型转换。",
            "（4）探索分析。筛选国家级记录，统计年份范围、国家数量、关键字段缺失比例，按地区和年份聚合计算人均排放均值、中位数和人均 GDP 中位数，生成汇总表。",
            "（5）绘制图表。使用 matplotlib 和 seaborn 生成折线图、散点气泡图、箱线图、条形图、热力图和综合图，所有图片以 PNG 格式导出到 outputs/figures 目录。",
            "（6）复现验证。清空处理后数据和图表输出目录后，重新运行下载、清洗、探索、绘图、报告检查和验证脚本，确认项目可以完整复现。",
        ],
        "实验结果": [
            "　　实验下载得到原始数据 32858 行，包含 244 个国家或地区实体，年份范围为 1 年至 2024 年。清洗后数据保留 32858 行，国家级记录包含 214 个国家。由于 GDP、人均排放和人口字段在早期年份存在不同程度缺失，综合分析采用字段完整的记录。最新可用于综合分析的年份为 2022 年。",
            "　　探索性分析显示，人均 CO2 排放与人均 GDP 的相关系数约为 0.605，说明二者存在中等偏强的正相关关系。人口规模与人均 CO2 排放的相关系数接近 0，表明人口规模不能直接解释人均排放差异。该结果说明，在解释碳排放问题时，应区分总量指标和人均指标，并结合经济发展水平、能源结构和地区差异进行分析。",
        ],
        "结果与讨论": [
            "　　如图1所示，主要国家的人均 CO2 排放变化趋势并不一致。部分发达国家在较早阶段达到较高水平，随后出现下降或波动下降趋势。部分发展中经济体的人均排放在工业化和城市化进程中逐步上升。该现象说明，经济发展阶段和能源消费结构会影响长期排放轨迹。",
            "　　如图2所示，人均 GDP 与人均 CO2 排放整体呈正相关关系。高收入国家通常具有较高的人均能源消费水平，因此人均排放也较高。但是散点分布并非完全线性，相同 GDP 水平下不同国家的人均排放差异较大，反映出能源结构、产业结构和政策选择等因素的影响。",
            "　　如图3所示，不同地区的人均 CO2 排放分布存在明显差异。部分地区的中位数较高，且离散程度较大。该结果表明，地区内部也存在显著差别，不能仅用地区平均值概括所有国家情况。",
            "　　如图4所示，在人口超过 500 万的国家中，最新年份人均排放排名靠前的国家主要集中在能源生产或高能源消费国家。加入人口筛选条件可以避免小型经济体因特殊结构造成排名解释偏差。",
            "　　如图5所示，主要国家在 1990 年以来的人均排放变化具有阶段性特征。热力图能够直观表现国家与年份两个维度的数值变化，有利于发现长期趋势和阶段性转折。",
        ],
        "总结": [
            "　　本实验围绕全球 CO2 排放、经济发展与人口规模关系开展可视化分析，完成了数据下载、清洗、探索、绘图和复现验证流程。实验结果表明，人均 GDP 与人均 CO2 排放之间存在明显正相关关系，但国家和地区差异同样显著。人口规模对人均排放的直接解释能力较弱，需要结合总量指标和人均指标共同分析。",
            "　　实验不足在于主要使用宏观统计数据，未进一步引入能源结构、产业结构和政策变量。后续可加入煤炭、石油、天然气占比等指标，或使用交互式地图展示空间差异，从而提升分析深度和展示效果。",
        ],
        "参考文献": [
            "[1] Our World in Data. CO2 emissions per capita vs. GDP per capita[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv, 2026-05-23.",
            "[2] Our World in Data. CO2 emissions vs GDP metadata[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json, 2026-05-23.",
            "[3] Hunter J D. Matplotlib: A 2D Graphics Environment[J]. Computing in Science & Engineering, 2007, 9(3): 90-95.",
            "[4] Waskom M L. seaborn: statistical data visualization[J]. Journal of Open Source Software, 2021, 6(60): 3021.",
            "[5] The pandas development team. pandas-dev/pandas: Pandas[CP/OL]. https://pandas.pydata.org/.",
        ],
    }


def set_document_style(doc: Document) -> None:
    style = doc.styles["Normal"]
    style.font.name = "宋体"
    style.font.size = Pt(10.5)
    for section in doc.sections:
        section.top_margin = Cm(2.54)
        section.bottom_margin = Cm(2.54)
        section.left_margin = Cm(3.17)
        section.right_margin = Cm(3.17)


def add_center(doc: Document, text: str, size: int = 12, bold: bool = False, before: int = 0) -> None:
    for _ in range(before):
        doc.add_paragraph()
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    run.bold = bold
    run.font.size = Pt(size)
    run.font.name = "宋体"


def add_heading_text(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    run = p.add_run(text)
    run.bold = True
    run.font.size = Pt(12)
    run.font.name = "黑体"


def add_body(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    p.paragraph_format.first_line_indent = Cm(0.74) if text.startswith("　　") else None
    p.paragraph_format.line_spacing = 1.5
    run = p.add_run(text)
    run.font.size = Pt(10.5)
    run.font.name = "宋体"


def add_figure(doc: Document, filename: str, caption: str, width_cm: float = 14.5) -> None:
    path = FIGURES_DIR / filename
    if path.exists():
        p = doc.add_paragraph()
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p.add_run().add_picture(str(path), width=Cm(width_cm))
        cap = doc.add_paragraph()
        cap.alignment = WD_ALIGN_PARAGRAPH.CENTER
        run = cap.add_run(caption)
        run.font.name = "宋体"
        run.font.size = Pt(10)


def write_md(path: Path, title: str, sections: dict[str, list[str]], include_figures: bool = True) -> None:
    lines = [f"# {title}", ""]
    lines.extend(
        [
            f"- 专业：{MAJOR}",
            f"- 班级：{CLASS_NAME}",
            f"- 姓名：{STUDENT_NAME}",
            f"- 学号：{STUDENT_ID}",
            f"- 实验题目：{TITLE}",
            f"- 实验环境：Python、pandas、matplotlib、seaborn、plotly",
            "",
        ]
    )
    for heading, paras in sections.items():
        lines.append(f"## {heading}")
        lines.append("")
        lines.extend([p for p in paras])
        lines.append("")
        if include_figures and heading == "实验结果":
            for filename, caption in FIGURES:
                lines.append(f"![{caption}](../outputs/figures/{filename})")
                lines.append("")
                lines.append(caption)
                lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8")


def build_experiment_report() -> None:
    sections = paragraph_text()
    write_md(DOCS_DIR / "数据可视化实验报告.md", "数据可视化实验报告", sections)

    doc = Document()
    set_document_style(doc)
    add_center(doc, "科学计算可视化实验报告", size=18, bold=True, before=2)
    add_center(doc, f"{TERM} 任课教师：{TEACHER}", size=11, before=2)
    add_center(doc, f"专    业：{MAJOR}     班    级：{CLASS_NAME}", size=11, before=1)
    add_center(doc, f"姓    名：{STUDENT_NAME}         学    号：{STUDENT_ID}", size=11)
    add_center(doc, f"实验题目：{TITLE}", size=11)
    add_center(doc, "实验环境：Python、pandas、matplotlib、seaborn、plotly", size=11)
    doc.add_page_break()

    for heading, paras in sections.items():
        add_heading_text(doc, heading)
        for para in paras:
            add_body(doc, para)
        if heading == "实验结果":
            for filename, caption in FIGURES:
                add_figure(doc, filename, caption)
    doc.save(DOCS_DIR / "数据可视化实验报告.docx")


def build_research_report() -> None:
    sections = {
        "调研背景": paragraph_text()["选题背景与意义"],
        "国内外数据与工具调研": [
            "　　公开碳排放数据主要来自国际组织、研究机构和开放数据平台。Our World in Data 对多源数据进行整理，提供统一的国家、年份和指标字段，适合作为课程实验的数据来源。World Bank、IEA 和 Global Carbon Project 等平台也提供相关数据，但字段合并和下载门槛相对更高。",
            "　　可视化工具方面，Tableau 和 Power BI 适合快速制作交互式仪表板。Python 生态中的 pandas、matplotlib、seaborn 和 plotly 更适合体现完整的数据处理过程，便于复现实验步骤。因此，本项目选择 Python 作为主要实现工具。",
        ],
        "数据集调研": [
            "　　本项目使用 Our World in Data 的 CO2 emissions vs GDP 数据集。该数据集包含国家或地区、ISO 代码、年份、人均 CO2 排放、人均 GDP、人口和世界区域等字段，可以支持时间序列分析、地区比较、国家排名和多变量关系分析。",
            "　　数据集优点是结构清晰、下载稳定、字段覆盖分析所需变量。局限是部分早期年份存在缺失值，且数据主要为宏观统计指标，无法直接解释具体产业结构和能源结构差异。",
        ],
        "可视化方法调研": [
            "　　折线图适合表现指标随时间变化的趋势。散点图适合观察两个连续变量之间的关系，加入点大小后可以同时表达第三个变量。箱线图适合比较不同组别的分布差异。条形图适合表达排名和大小比较。热力图适合展示二维矩阵中的数值强弱。",
            "　　根据课程要求，图表需要具备明确标题、坐标轴、单位和图例。图表应服务于分析问题，避免只追求形式复杂而削弱解释性。",
        ],
        "实施方案": [
            "　　项目按照数据获取、数据清洗、探索性分析、核心可视化、报告撰写和复现测试六个环节实施。每个环节均通过 Python 脚本完成，并保留中间数据和最终图表，确保后续报告和 PPT 可以追溯到具体数据来源和代码步骤。",
        ],
        "调研结论": [
            "　　CO2 emissions vs GDP 数据集能够较好支撑课程大作业，既具备现实意义，也能覆盖多种常用可视化技术。使用 Python 实现可以展示从数据到图表的完整流程，符合数据可视化课程对数据处理、视觉表达和结果讨论的综合要求。",
        ],
        "参考文献": paragraph_text()["参考文献"],
    }
    write_md(DOCS_DIR / "数据可视化调研报告.md", "数据可视化调研报告", sections, include_figures=False)

    doc = Document()
    set_document_style(doc)
    add_center(doc, "数据可视化调研报告", size=18, bold=True, before=2)
    add_center(doc, f"题目：{TITLE}", size=12, before=2)
    add_center(doc, f"专业：{MAJOR}    班级：{CLASS_NAME}", size=11, before=1)
    add_center(doc, f"姓名：{STUDENT_NAME}    学号：{STUDENT_ID}", size=11)
    doc.add_page_break()
    for heading, paras in sections.items():
        add_heading_text(doc, heading)
        for para in paras:
            add_body(doc, para)
    doc.save(DOCS_DIR / "数据可视化调研报告.docx")


def main() -> None:
    ensure_directories()
    build_experiment_report()
    build_research_report()
    print(f"saved: {DOCS_DIR / '数据可视化实验报告.md'}")
    print(f"saved: {DOCS_DIR / '数据可视化实验报告.docx'}")
    print(f"saved: {DOCS_DIR / '数据可视化调研报告.md'}")
    print(f"saved: {DOCS_DIR / '数据可视化调研报告.docx'}")


if __name__ == "__main__":
    main()
