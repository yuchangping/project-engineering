from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_LINE_SPACING
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


DOCS_DIR = Path("docs")
DOCX_PATH = DOCS_DIR / "数据可视化调研报告_指定结构_Times_单倍行距.docx"
MD_PATH = DOCS_DIR / "数据可视化调研报告_指定结构.md"

TITLE = "全球 CO2 排放、经济发展与人口规模关系可视化分析"
STUDENT_NAME = "张景涵"
STUDENT_ID = "201011211058"
MAJOR = "计算机科学与技术"
CLASS_NAME = "2012级"

SECTIONS = [
    (
        "1．背景/现状",
        [
            "　　全球气候变化是当前国际社会长期关注的重要问题。CO2 排放是温室气体排放中的主要组成部分，与能源消费、工业生产、交通运输和居民生活方式密切相关。随着各国经济发展阶段不同，能源结构和产业结构也存在明显差异，不同国家和地区的人均 CO2 排放水平呈现较大差别。",
            "　　从现状看，碳排放数据已经成为环境研究、能源政策分析和可持续发展评估中的重要基础数据。传统统计分析常使用总排放量衡量国家排放规模，但总量指标容易受到人口规模影响。人口较多的国家即使人均排放不高，总量也可能较大；人口较少但能源消费强度较高的国家，人均排放可能更加突出。因此，仅使用单一指标难以全面反映国家之间的排放差异。",
            "　　随着公开数据平台的发展，相关数据的获取难度明显降低。Our World in Data、World Bank、Global Carbon Project 等平台均提供了碳排放、人口、经济发展和能源相关数据。其中 Our World in Data 的 CO2 emissions vs GDP 数据集字段结构清晰，支持 CSV 下载，并同时包含国家、年份、人均 CO2 排放、人均 GDP、人口和地区等字段，适合开展课程级数据可视化分析。",
            "　　数据可视化能够将多维统计数据转化为直观图形。通过折线图可以观察长期变化趋势，通过散点图可以分析经济发展与排放水平的关系，通过箱线图可以比较地区分布差异，通过条形图可以展示国家排名，通过热力图可以观察国家和年份两个维度上的变化模式。因此，将 CO2 排放、人均 GDP 与人口规模结合起来进行可视化分析，具有较好的现实价值和课程实践价值。",
        ],
    ),
    (
        "2.  研究意义",
        [
            "　　本课题具有现实意义。碳排放问题与能源转型、产业结构调整和可持续发展密切相关。通过比较不同国家和地区的人均 CO2 排放，可以帮助理解全球排放格局中的差异，进一步认识经济发展水平、人口规模和排放强度之间的关系。",
            "　　本课题具有数据分析意义。CO2 emissions vs GDP 数据集同时具有时间维度、空间维度和多指标属性，能够支撑时间序列分析、地区比较、国家排名和多变量关系分析。该数据集不仅可以展示单个国家的变化趋势，也可以用于比较不同地区和不同经济水平国家的差异。",
            "　　本课题具有课程实践意义。数据可视化课程不仅要求绘制图形，还要求完成数据理解、数据清洗、视觉编码选择、图表设计和结果解释。本项目围绕公开数据集建立从数据下载到图表输出的完整流程，能够体现课程中关于数据预处理、统计图形、视觉表达和可复现分析的知识点。",
            "　　本课题还具有展示意义。最终生成的折线图、散点气泡图、箱线图、条形图、热力图和综合图能够直接用于实验报告和答辩 PPT。图表不仅展示数据结果，也能辅助说明分析逻辑，使复杂数据更容易被理解。",
        ],
    ),
    (
        "3.  研究内容",
        [
            "　　本课题的研究对象为 Our World in Data 提供的 CO2 emissions vs GDP 数据集。数据集中包含 Entity、Code、Year、Per capita emissions、GDP per capita、Population 和 World region according to OWID 等字段。项目下载得到原始数据 32858 行，包含 244 个国家或地区实体，年份范围为 1 年至 2024 年。",
            "　　研究内容首先包括数据获取与数据清洗。通过 Python 脚本下载 CSV 数据和元数据文件，将原始数据保存到 data/raw 目录。随后使用 pandas 对字段进行统一命名，将国家、年份、人均排放、人均 GDP、人口和地区字段整理为便于分析的格式，并对年份、GDP、人口和排放等字段进行数值化处理。",
            "　　研究内容其次包括探索性分析。项目统计数据年份范围、国家数量、字段缺失比例和最新可分析年份，并生成地区汇总表、最新年份排名表和代表国家摘要表。探索性分析用于判断数据质量，明确哪些年份和字段适合用于后续可视化。",
            "　　研究内容还包括核心图表设计。折线图用于展示主要国家人均 CO2 排放的长期变化。散点气泡图用于展示人均 GDP、人均 CO2 排放和人口规模之间的关系。箱线图用于比较不同地区的人均排放分布。条形图用于展示人口超过 500 万国家的人均排放排名。热力图用于展示主要国家在不同年份的人均排放变化。综合图用于集中展示主要分析结果。",
            "　　研究内容最后包括结果讨论与复现验证。通过图表分析发现，人均 GDP 与人均 CO2 排放存在中等偏强的正相关关系，不同国家和地区差异明显，人口规模不能直接解释人均排放水平。项目通过一键运行脚本完成复现验证，保证数据、处理结果和图表可以重新生成。",
        ],
    ),
    (
        "4.  关键技术",
        [
            "　　第一，公开数据自动下载技术。项目使用 Python 访问 Our World in Data 的 CSV 下载接口，将主数据集和元数据文件保存到本地目录。自动下载可以减少手工操作误差，也便于后续重新运行项目。",
            "　　第二，数据清洗与字段标准化技术。项目使用 pandas 读取原始 CSV，对 Entity、Code、Year、Per capita emissions、GDP per capita、Population 和 World region according to OWID 等字段进行重命名，统一为 country、iso_code、year、co2_per_capita、gdp_per_capita、population 和 region 等字段。统一字段命名有利于后续脚本维护和图表绘制。",
            "　　第三，缺失值检查与国家级记录筛选技术。公开数据集中可能包含 World、Asia、Europe 等聚合实体，也存在部分年份字段缺失问题。项目通过 ISO 代码筛选国家级记录，并根据不同图表需求删除关键字段缺失的记录，避免排名和统计结果产生偏差。",
            "　　第四，统计汇总技术。项目按照年份和地区进行分组聚合，计算国家数量、人均 CO2 排放均值、中位数、人均 GDP 中位数和人口总量等指标。统计汇总结果用于支持地区比较和结果解释。",
            "　　第五，视觉编码与图表设计技术。项目根据不同分析问题选择不同图表类型。折线图表达时间变化，散点气泡图表达多变量关系，箱线图表达分布差异，条形图表达排名，热力图表达二维矩阵变化。颜色、位置、大小和排序等视觉变量被用于增强图表可读性。",
            "　　第六，图表导出与报告集成技术。项目使用 matplotlib 和 seaborn 输出 PNG 图片，并将图片插入 Word 实验报告。图表文件采用编号命名方式，便于在正文和 PPT 中引用。报告中图题位于图下方，正文按编号引用图表。",
            "　　第七，复现验证技术。项目设置 run_all.py 脚本，按顺序运行下载、清洗、探索、绘图、报告检查和验证步骤。复现验证可以确保项目结果不是一次性手工生成，而是能够通过代码重新得到。",
        ],
    ),
    (
        "附：主要参考文献",
        [
            "[1] Our World in Data. CO2 emissions per capita vs. GDP per capita[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv, 2026-05-23.",
            "[2] Our World in Data. CO2 emissions vs GDP metadata[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json, 2026-05-23.",
            "[3] Hunter J D. Matplotlib: A 2D Graphics Environment[J]. Computing in Science & Engineering, 2007, 9(3): 90-95.",
            "[4] Waskom M L. seaborn: statistical data visualization[J]. Journal of Open Source Software, 2021, 6(60): 3021.",
            "[5] The pandas development team. pandas-dev/pandas: Pandas[CP/OL]. https://pandas.pydata.org/.",
        ],
    ),
]


def set_run_font(run, east_asia_font: str, size_pt: float, bold: bool = False) -> None:
    latin_font = "Times New Roman"
    run.font.name = latin_font
    run.font.size = Pt(size_pt)
    run.bold = bold
    r_pr = run._element.get_or_add_rPr()
    r_fonts = r_pr.get_or_add_rFonts()
    r_fonts.set(qn("w:eastAsia"), east_asia_font)
    r_fonts.set(qn("w:ascii"), latin_font)
    r_fonts.set(qn("w:hAnsi"), latin_font)
    r_fonts.set(qn("w:cs"), latin_font)


def set_single_spacing(paragraph) -> None:
    paragraph.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    paragraph.paragraph_format.line_spacing = 1


def add_center(doc: Document, text: str, size: float = 12, bold: bool = False, before: int = 0) -> None:
    for _ in range(before):
        doc.add_paragraph()
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    set_run_font(run, "宋体", size, bold)
    set_single_spacing(p)


def add_heading(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_run_font(run, "黑体", 16, True)
    p.paragraph_format.space_before = Pt(12)
    p.paragraph_format.space_after = Pt(6)
    set_single_spacing(p)


def add_body(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_run_font(run, "宋体", 12, False)
    set_single_spacing(p)


def build_docx() -> None:
    doc = Document()
    for section in doc.sections:
        section.top_margin = Cm(2.54)
        section.bottom_margin = Cm(2.54)
        section.left_margin = Cm(3.17)
        section.right_margin = Cm(3.17)

    add_center(doc, "数据可视化调研报告", 18, True, before=2)
    add_center(doc, f"题目：{TITLE}", 12, False, before=2)
    add_center(doc, f"专业：{MAJOR}    班级：{CLASS_NAME}", 12, False, before=1)
    add_center(doc, f"姓名：{STUDENT_NAME}    学号：{STUDENT_ID}", 12, False)
    doc.add_page_break()

    for heading, paragraphs in SECTIONS:
        add_heading(doc, heading)
        for paragraph in paragraphs:
            add_body(doc, paragraph)

    doc.save(DOCX_PATH)
    print(f"saved: {DOCX_PATH}")


def build_md() -> None:
    lines = [
        "# 数据可视化调研报告",
        "",
        f"- 题目：{TITLE}",
        f"- 专业：{MAJOR}",
        f"- 班级：{CLASS_NAME}",
        f"- 姓名：{STUDENT_NAME}",
        f"- 学号：{STUDENT_ID}",
        "",
    ]
    for heading, paragraphs in SECTIONS:
        lines.append(f"## {heading}")
        lines.append("")
        lines.extend(paragraphs)
        lines.append("")
    MD_PATH.write_text("\n".join(lines), encoding="utf-8")
    print(f"saved: {MD_PATH}")


def main() -> None:
    build_docx()
    build_md()


if __name__ == "__main__":
    main()
