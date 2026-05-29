from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_LINE_SPACING
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


DOCS_DIR = Path("docs")
DOCX_PATH = DOCS_DIR / "数据可视化调研报告_扩充版_Times_单倍行距.docx"
MD_PATH = DOCS_DIR / "数据可视化调研报告_扩充版.md"

TITLE = "全球 CO2 排放、经济发展与人口规模关系可视化分析"
STUDENT_NAME = "张景涵"
STUDENT_ID = "201011211058"
MAJOR = "计算机科学与技术"
CLASS_NAME = "2012级"

SECTIONS = {
    "调研背景": [
        "　　全球气候变化是当前国际社会长期关注的重要问题。CO2 排放是温室气体排放中的主要组成部分，与能源消费、工业生产、交通运输和居民生活方式密切相关。随着各国经济发展阶段不同，能源结构和产业结构也存在明显差异，国家之间的人均 CO2 排放水平并不一致。",
        "　　在传统统计分析中，总排放量常被用于衡量国家碳排放规模。但是，总排放量容易受到人口规模影响。人口较多的国家即使人均排放不高，总排放量也可能处于较高水平。相反，一些人口较少但能源消费强度较高的国家，人均排放可能非常突出。因此，对 CO2 排放问题进行分析时，需要同时考虑总量指标、人均指标和经济发展水平。",
        "　　数据可视化能够将复杂的多维数据转化为直观图形。通过折线图可以观察排放随时间变化的趋势，通过散点图可以观察人均 GDP 与人均排放之间的关系，通过箱线图可以比较不同地区的分布差异，通过热力图可以展示国家和年份两个维度上的变化模式。因此，围绕 CO2 排放与 GDP 关系开展可视化调研，既具有现实意义，也符合课程中关于多维数据表达和图表叙事的训练要求。",
        "　　本项目将公开数据集作为基础，重点关注全球范围内国家级记录的人均 CO2 排放、人均 GDP、人口规模和地区类别。调研目的不是对气候政策作出完整评价，而是通过数据可视化方法展示宏观指标之间的关系，并形成可复现的数据处理和图表生成流程。",
    ],
    "研究意义": [
        "　　从社会意义看，碳排放问题与能源转型、产业升级和可持续发展密切相关。通过比较不同国家和地区的人均 CO2 排放，可以帮助理解全球排放责任、发展阶段差异和能源消费强度差异。该主题具有较强现实关注度，适合作为数据可视化课程的大作业选题。",
        "　　从数据分析意义看，CO2 排放数据具有典型的时间序列属性和空间分组属性。国家、年份、地区、人均 GDP、人口和排放指标共同构成多维数据表，能够支撑多种图表类型。该数据集既可以用于单变量趋势分析，也可以用于多变量关系分析，还可以用于分组比较和排名展示。",
        "　　从课程训练意义看，本项目覆盖数据获取、数据清洗、缺失值检查、字段标准化、统计摘要、图表设计、结果解释和复现验证等环节。通过完整流程，可以体现数据可视化不仅是绘图，还包括数据理解、视觉编码选择和结论表达。",
    ],
    "国内外数据源调研": [
        "　　碳排放和经济发展相关数据来源较多。常见数据平台包括 Our World in Data、World Bank、Global Carbon Project、International Energy Agency、联合国数据库以及各国统计部门。不同平台在数据覆盖范围、下载方式、字段解释和更新频率方面存在差异。",
        "　　Our World in Data 的优点是数据整理程度高，图表页面可以直接下载 CSV 和元数据，字段结构清晰，适合课程项目快速开展分析。该平台通常将国家、年份、指标值和来源信息整合到统一表格中，减少了初学者在多源数据合并上的负担。",
        "　　World Bank 数据覆盖经济、人口、能源和社会发展等大量指标，适合进行更复杂的跨指标研究。但是 World Bank API 需要额外查询指标代码，数据整理步骤相对复杂。Global Carbon Project 更聚焦全球碳预算和排放核算，学术价值较高，但对于课程可视化项目来说，前期理解成本更高。",
        "　　综合比较后，本项目选择 Our World in Data 的 CO2 emissions vs GDP 数据集作为主数据来源。该数据集既包含人均 CO2 排放，也包含人均 GDP、人口和地区字段，能够直接支撑本项目的核心可视化目标。",
    ],
    "可视化工具调研": [
        "　　常用数据可视化工具可以分为商业软件和编程工具两类。Tableau 和 Power BI 适合快速制作交互式仪表板，拖拽式操作降低了制作门槛，适合业务展示和快速汇报。其不足是数据处理逻辑不一定完全透明，复杂清洗和批量复现时不如编程方式灵活。",
        "　　Python 生态适合完成从数据获取到图表输出的完整链路。pandas 可以用于读取 CSV、字段重命名、类型转换、缺失值统计和分组聚合。matplotlib 适合基础绘图和高质量图片导出。seaborn 在统计图表方面更加便捷，能够快速生成箱线图、散点图和分布图。plotly 可以扩展为交互式图表。",
        "　　本项目选择 Python 作为主要工具，是因为课程项目需要展示数据处理过程和可复现性。通过脚本可以保留每一步处理逻辑，后续修改数据范围、国家列表和图表样式时也更加方便。最终输出 PNG 图片，便于插入 Word 报告和 PPT。",
    ],
    "数据集调研": [
        "　　主数据集为 Our World in Data 提供的 CO2 emissions vs GDP。数据文件地址为 https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv，元数据地址为 https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json。项目下载得到原始数据 32858 行，包含 244 个国家或地区实体，年份范围为 1 年至 2024 年。",
        "　　数据集中主要字段包括 Entity、Code、Year、Per capita emissions、GDP per capita、Population 和 World region according to OWID。其中 Entity 表示国家或地区名称，Code 表示 ISO 国家代码，Year 表示年份，Per capita emissions 表示人均 CO2 排放，GDP per capita 表示人均 GDP，Population 表示人口规模，World region according to OWID 表示世界区域。",
        "　　该数据集适合本项目的原因主要有三点。第一，字段覆盖分析所需变量，可以同时研究时间趋势、国家差异、地区差异和经济变量关系。第二，数据以 CSV 形式提供，便于使用 pandas 直接读取。第三，元数据文件提供了指标单位和来源信息，方便在报告中说明数据出处。",
        "　　数据集也存在一定局限。部分早期年份缺失较多，GDP 字段和排放字段并非每个国家每一年都完整。数据中还包含 World、Asia、Europe 等聚合实体，如果直接用于国家排名，可能造成解释偏差。因此，在清洗阶段需要筛选 ISO 代码长度为 3 的国家级记录，并在绘图时按图表需求处理缺失值。",
    ],
    "可视化方法调研": [
        "　　折线图适合展示时间序列变化。本项目使用折线图比较中国、美国、印度、德国、日本、英国、法国等代表国家的人均 CO2 排放长期趋势。折线图能够直观表现指标上升、下降和波动变化，适合回答“随时间如何变化”的问题。",
        "　　散点气泡图适合展示多个连续变量之间的关系。本项目将人均 GDP 放在横轴，将人均 CO2 排放放在纵轴，用颜色表示地区，用气泡大小表示人口规模。该图可以同时表达经济发展水平、排放强度、地区类别和人口规模，是多变量视觉编码的典型应用。",
        "　　箱线图适合比较不同组别的分布差异。本项目使用箱线图展示不同地区的人均 CO2 排放分布。相比只比较平均值，箱线图能够显示中位数、四分位区间、离散程度和异常值，更有利于分析地区内部差异。",
        "　　条形图适合表达排名。本项目使用条形图展示人口超过 500 万国家的人均 CO2 排放排名。加入人口门槛可以减少小型经济体因特殊产业结构造成的排名偏差，使结果更适合讨论主要国家之间的差异。",
        "　　热力图适合展示二维矩阵中的数值强弱。本项目使用国家作为纵轴、年份作为横轴、颜色深浅表示人均 CO2 排放水平。该图有助于观察主要国家在 1990 年以来的阶段性变化。",
    ],
    "技术路线": [
        "　　项目技术路线包括数据下载、数据清洗、探索性分析、图表生成、报告撰写和复现测试六个步骤。首先，使用 Python 下载主数据集和元数据文件，并保存到 data/raw 目录。其次，使用 pandas 对字段进行标准化命名，将年份、GDP、人口和排放字段转换为数值类型。",
        "　　清洗后数据保存到 data/processed/co2_clean.csv。探索性分析阶段统计年份范围、国家数量、缺失比例、地区汇总和最新年份排名，并输出 summary_by_region.csv、top_emitters_latest.csv 和 representative_countries_latest.csv。图表生成阶段使用 matplotlib 和 seaborn 输出六张核心图片。",
        "　　项目最终通过 run_all.py 完成复现验证。复现测试会重新运行下载、清洗、探索、绘图、报告检查和验证脚本，确认原始数据、处理后数据和图表都可以重新生成。该流程保证报告中的图表不是一次性手工结果，而是可以追溯到数据和代码。",
    ],
    "预期结果与分析重点": [
        "　　预期结果包括六类图表。第一类是主要国家人均 CO2 排放变化趋势图，用于分析不同国家长期变化。第二类是 GDP 与人均排放散点气泡图，用于观察经济发展水平和排放强度的关系。第三类是地区分布箱线图，用于比较不同地区的人均排放差异。",
        "　　第四类是最新年份排名条形图，用于识别高人均排放国家。第五类是主要国家热力图，用于展示国家和年份两个维度上的变化。第六类是综合摘要图，用于在报告和 PPT 中集中展示核心发现。",
        "　　分析重点不是简单判断某个国家排放高低，而是说明变量之间的关系。人均 GDP 与人均 CO2 排放的相关系数约为 0.605，说明经济发展水平与人均排放存在中等偏强正相关关系。人口规模与人均排放的相关性接近 0，说明人口规模不能直接解释人均排放差异。",
    ],
    "问题与改进方向": [
        "　　本项目的主要问题是指标仍然偏宏观。CO2 排放受到能源结构、产业结构、技术水平、交通方式和政策制度等因素影响，仅使用 GDP、人口和地区变量无法完整解释所有差异。后续可以加入煤炭、石油、天然气和可再生能源占比等变量，提升解释能力。",
        "　　第二个问题是空间表达还可以增强。本项目主要使用统计图表展示国家差异，尚未制作世界地图。后续可以结合国家 ISO 代码，使用 plotly 或 geopandas 绘制世界地图，使地区差异更加直观。",
        "　　第三个问题是交互性不足。当前输出主要为静态 PNG 图片，适合 Word 和 PPT，但不便于用户自行筛选国家和年份。后续可以使用 plotly 生成 HTML 交互图，加入年份滑块、国家筛选和悬浮提示信息。",
    ],
    "调研结论": [
        "　　通过调研可以看出，CO2 emissions vs GDP 数据集适合作为数据可视化课程大作业的数据基础。该数据集字段结构清晰，下载方式稳定，指标含义明确，能够支撑时间序列分析、多变量关系分析、地区分布比较和国家排名展示。",
        "　　Python 工具链能够较好满足项目需要。pandas 支持完整的数据处理流程，matplotlib 和 seaborn 能够输出规范的静态图表，plotly 可作为后续交互式展示扩展方向。与纯拖拽式工具相比，Python 更有利于体现课程实验中的方法步骤和可复现性。",
        "　　本项目最终可形成较完整的数据可视化分析流程。通过图表可以发现，人均 GDP 与人均 CO2 排放整体存在正相关关系，不同国家和地区差异明显，人口规模不能直接解释人均排放水平。后续若加入能源结构和交互式地图，可进一步提升分析深度和展示效果。",
    ],
    "参考文献": [
        "[1] Our World in Data. CO2 emissions per capita vs. GDP per capita[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv, 2026-05-23.",
        "[2] Our World in Data. CO2 emissions vs GDP metadata[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json, 2026-05-23.",
        "[3] Hunter J D. Matplotlib: A 2D Graphics Environment[J]. Computing in Science & Engineering, 2007, 9(3): 90-95.",
        "[4] Waskom M L. seaborn: statistical data visualization[J]. Journal of Open Source Software, 2021, 6(60): 3021.",
        "[5] The pandas development team. pandas-dev/pandas: Pandas[CP/OL]. https://pandas.pydata.org/.",
    ],
}

CN_NUMBERS = ["一", "二", "三", "四", "五", "六", "七", "八", "九", "十", "十一", "十二"]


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


def set_paragraph_font(paragraph, east_asia_font: str, size_pt: float, bold: bool = False) -> None:
    for run in paragraph.runs:
        set_run_font(run, east_asia_font, size_pt, bold)
    paragraph.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    paragraph.paragraph_format.line_spacing = 1


def add_center(doc: Document, text: str, size: float = 12, bold: bool = False, before: int = 0) -> None:
    for _ in range(before):
        doc.add_paragraph()
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    set_run_font(run, "宋体", size, bold)
    p.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    p.paragraph_format.line_spacing = 1


def add_heading(doc: Document, text: str, index: int) -> None:
    p = doc.add_paragraph()
    run = p.add_run(f"{CN_NUMBERS[index - 1]}、{text}")
    set_run_font(run, "黑体", 16, True)
    p.paragraph_format.space_before = Pt(12)
    p.paragraph_format.space_after = Pt(6)
    p.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    p.paragraph_format.line_spacing = 1


def add_body(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_run_font(run, "宋体", 12, False)
    p.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    p.paragraph_format.line_spacing = 1


def build_docx() -> None:
    doc = Document()
    style = doc.styles["Normal"]
    style.font.name = "Times New Roman"
    style.font.size = Pt(12)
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

    for index, (heading, paragraphs) in enumerate(SECTIONS.items(), start=1):
        add_heading(doc, heading, index)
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
    for index, (heading, paragraphs) in enumerate(SECTIONS.items(), start=1):
        lines.append(f"## {CN_NUMBERS[index - 1]}、{heading}")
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
