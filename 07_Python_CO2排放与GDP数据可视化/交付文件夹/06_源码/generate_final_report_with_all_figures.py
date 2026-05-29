from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_LINE_SPACING
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


DOCS_DIR = Path("docs")
FIGURES_DIR = Path("outputs/figures")
REPORT_DOCX = DOCS_DIR / "数据可视化实验报告_全图版_Times_单倍行距.docx"
REPORT_MD = DOCS_DIR / "数据可视化实验报告_全图版.md"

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

SECTIONS = [
    (
        "选题背景与意义",
        [
            "　　全球气候变化和能源消费结构调整使 CO2 排放问题成为社会发展中的重要议题。不同国家在工业化阶段、能源结构、人口规模和经济发展水平方面存在差异，人均 CO2 排放水平也呈现明显差别。单纯观察总量容易受到人口规模影响，单纯观察人均指标又可能忽略经济发展阶段。因此，将人均 CO2 排放、人均 GDP 和人口规模结合起来进行可视化分析，有助于从多维视角理解全球碳排放格局。",
            "　　本实验选择 Our World in Data 提供的 CO2 emissions vs GDP 数据集作为研究对象，围绕国家、年份、地区、人均排放、人均 GDP 和人口等字段开展分析。选题具有较强现实意义，也适合体现数据可视化课程中关于数据预处理、视觉编码、统计图形选择、图表叙事和结果解释等知识点。",
        ],
    ),
    (
        "与本课程相关的知识点",
        [
            "　　本实验涉及数据可视化课程中的多个知识点。数据层面包括公开数据获取、字段理解、缺失值检查、数据清洗、分组聚合和派生字段构造。图形层面包括折线图、散点气泡图、箱线图、条形图、热力图、流程图、方法矩阵图和三维可视化图等形式。",
            "　　视觉编码层面包括使用位置表达数值大小，使用颜色表达地区类别，使用点大小表达人口规模，使用排序增强排名可读性，使用三维空间展示变量关系。报告表达层面强调图表编号、图题、坐标轴、单位和图例的规范性。",
        ],
    ),
    (
        "实验目的",
        [
            "　　实验目的包括三个方面。第一，掌握公开数据集的下载、保存和元数据记录方法，形成可复现的数据获取流程。第二，掌握 Python 中 pandas、matplotlib 和 seaborn 等工具的基本使用方法，能够完成数据清洗、统计摘要和多类型图表绘制。第三，通过对 CO2 排放、人均 GDP 和人口规模关系的可视化分析，理解不同图表类型在表达时间变化、变量关系、地区分布、排名对比和三维关系时的适用场景。",
        ],
    ),
    (
        "实验内容",
        [
            "　　实验内容主要包括数据获取、数据处理、探索性分析、图表设计、三维可视化和结果讨论。数据获取部分从 Our World in Data 下载 CO2 emissions vs GDP 数据集及其元数据。数据处理部分对字段进行统一命名，对年份、排放、GDP 和人口字段进行数值化处理，并构造国家标记、年代和 GDP 分组字段。",
            "　　可视化部分共生成二十四张图表。图1至图6为基础分析图，图7至图18为二维扩展图，图19至图24为三维图。图表覆盖时间趋势、空间分布、变量相关性、经济分组、人口分组、国家排名、方法流程和三维多变量关系。",
        ],
    ),
    (
        "实验方法与步骤",
        [
            "（1）建立项目目录。项目设置 data/raw、data/processed、outputs/figures、src 和 docs 等目录，分别存放原始数据、处理后数据、输出图表、Python 脚本和说明文档。",
            "（2）下载数据。通过 Python 脚本访问 Our World in Data 的 CSV 接口，将主数据集保存为 data/raw/co2_emissions_vs_gdp.csv，同时保存元数据文件。",
            "（3）清洗数据。使用 pandas 读取原始 CSV，将 Entity、Code、Year、Per capita emissions、GDP per capita、Population 和 World region according to OWID 等字段重命名为统一的小写字段，并完成类型转换。",
            "（4）探索分析。筛选国家级记录，统计年份范围、国家数量、关键字段缺失比例，按地区和年份聚合计算人均排放均值、中位数和人均 GDP 中位数，生成汇总表。",
            "（5）绘制图表。使用 matplotlib 和 seaborn 生成二维图表和三维图表，所有图片以 PNG 格式导出到 outputs/figures 目录。图17和图18用于说明分析流程和可视化方法选择，图19至图24用于展示三维多变量关系。",
            "（6）整理交付。将数据集、处理后数据、图表、报告、文档和源码整理到交付文件夹，并压缩为 ZIP 文件，便于提交和复查。",
        ],
    ),
    (
        "实验结果",
        [
            "　　实验下载得到原始数据 32858 行，包含 244 个国家或地区实体，年份范围为 1 年至 2024 年。清洗后数据保留 32858 行，国家级记录包含 214 个国家。由于 GDP、人均排放和人口字段在早期年份存在不同程度缺失，综合分析采用字段完整的记录。最新可用于综合分析的年份为 2022 年。",
            "　　实验共生成 24 张可视化图片。基础图展示主要国家趋势、GDP 与排放关系、地区分布、国家排名和综合摘要。扩展图进一步补充空间分布、地区长期趋势、地区排放贡献、相关性、GDP 分组、人口分组和方法流程。三维图从 GDP、排放、人口和年份等角度展示多变量关系。",
        ],
        list(range(1, 25)),
    ),
    (
        "结果与讨论",
        [
            "　　如图1、图9、图10和图15所示，不同国家和地区的人均 CO2 排放变化趋势存在明显差异。部分发达国家较早达到较高水平，随后出现下降或波动下降趋势。部分发展中经济体在人均排放上升阶段更明显。斜率图进一步展示了 1990 年与 2022 年之间代表国家的变化方向。",
            "　　如图2、图12、图13、图19和图24所示，人均 GDP 与人均 CO2 排放整体呈正相关关系。相关性热力图显示，人均 CO2 排放与人均 GDP 的相关系数约为 0.605，说明二者存在中等偏强正相关关系。三维散点图和三维气泡图进一步将人口规模加入观察空间，使多变量关系更加直观。",
            "　　如图3、图11、图14和图21所示，不同地区和不同人口规模国家的人均排放差异较大。地区分布图和三维地区柱状图说明，地区之间存在均值和分布差异，地区内部也存在离散程度。人口规模分组图表明，人口规模不能直接解释人均排放差异。",
            "　　如图5、图20和图23所示，热力图和三维曲面图能够从国家与年份两个维度展示长期变化。三维轨迹图将年份、人均 GDP 和人均 CO2 排放结合起来，展示代表国家经济发展与排放变化的路径。该类图表适合表现长期演化过程，但阅读时需要注意视角遮挡和坐标含义。",
            "　　图7、图8和图22用于补充空间分布视角。由于在线国家边界 GeoJSON 在生成时连接失败，脚本采用可复现的替代方案输出空间/排名表达图。该情况说明，网络地图数据依赖可能影响自动化作图，后续可在网络稳定时重新下载国家边界数据以生成更完整的世界地图。",
        ],
    ),
    (
        "总结",
        [
            "　　本实验围绕全球 CO2 排放、经济发展与人口规模关系开展可视化分析，完成了数据下载、清洗、探索、二维绘图、三维绘图、报告生成和交付整理流程。实验结果表明，人均 GDP 与人均 CO2 排放之间存在明显正相关关系，不同国家和地区差异显著，人口规模对人均排放的直接解释能力较弱。",
            "　　实验不足在于主要使用宏观统计数据，未进一步引入能源结构、产业结构和政策变量。地图类图表受到在线边界数据下载稳定性的影响。后续可加入煤炭、石油、天然气占比等指标，或使用本地地图边界文件和交互式图表，进一步提升分析深度和展示效果。",
        ],
    ),
    (
        "参考文献",
        [
            "[1] Our World in Data. CO2 emissions per capita vs. GDP per capita[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv, 2026-05-23.",
            "[2] Our World in Data. CO2 emissions vs GDP metadata[DB/OL]. https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json, 2026-05-23.",
            "[3] Hunter J D. Matplotlib: A 2D Graphics Environment[J]. Computing in Science & Engineering, 2007, 9(3): 90-95.",
            "[4] Waskom M L. seaborn: statistical data visualization[J]. Journal of Open Source Software, 2021, 6(60): 3021.",
            "[5] The pandas development team. pandas-dev/pandas: Pandas[CP/OL]. https://pandas.pydata.org/.",
        ],
    ),
]

CN_NUMBERS = ["一", "二", "三", "四", "五", "六", "七", "八", "九", "十"]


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


def add_heading(doc: Document, index: int, text: str) -> None:
    p = doc.add_paragraph()
    run = p.add_run(f"{CN_NUMBERS[index - 1]}、{text}")
    set_run_font(run, "黑体", 16, True)
    p.paragraph_format.space_before = Pt(12)
    p.paragraph_format.space_after = Pt(6)
    set_single_spacing(p)


def add_body(doc: Document, text: str, bold: bool = False) -> None:
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_run_font(run, "宋体", 12, bold)
    set_single_spacing(p)


def add_figure(doc: Document, filename: str, caption: str) -> None:
    path = FIGURES_DIR / filename
    if not path.exists():
        return
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    width = Cm(14.5)
    if filename.startswith("17_") or filename.startswith("18_"):
        width = Cm(15.5)
    p.add_run().add_picture(str(path), width=width)
    set_single_spacing(p)
    cap = doc.add_paragraph()
    cap.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = cap.add_run(caption)
    set_run_font(run, "宋体", 12, False)
    set_single_spacing(cap)


def build_docx() -> None:
    doc = Document()
    for section in doc.sections:
        section.top_margin = Cm(2.54)
        section.bottom_margin = Cm(2.54)
        section.left_margin = Cm(3.17)
        section.right_margin = Cm(3.17)

    add_center(doc, "科学计算可视化实验报告", 18, True, before=2)
    add_center(doc, f"{TERM} 任课教师：{TEACHER}", 12, False, before=2)
    add_center(doc, f"专    业：{MAJOR}     班    级：{CLASS_NAME}", 12, False, before=1)
    add_center(doc, f"姓    名：{STUDENT_NAME}         学    号：{STUDENT_ID}", 12, False)
    add_center(doc, f"实验题目：{TITLE}", 12, False)
    add_center(doc, "实验环境：Python、pandas、matplotlib、seaborn、plotly", 12, False)
    doc.add_page_break()

    for index, section in enumerate(SECTIONS, start=1):
        heading = section[0]
        paragraphs = section[1]
        figures = section[2] if len(section) > 2 else []
        add_heading(doc, index, heading)
        for paragraph in paragraphs:
            add_body(doc, paragraph)
        for fig_index in figures:
            filename, caption = FIGURES[fig_index - 1]
            add_figure(doc, filename, caption)

    doc.save(REPORT_DOCX)
    print(f"saved: {REPORT_DOCX}")


def build_md() -> None:
    lines = [
        "# 数据可视化实验报告",
        "",
        f"- 专业：{MAJOR}",
        f"- 班级：{CLASS_NAME}",
        f"- 姓名：{STUDENT_NAME}",
        f"- 学号：{STUDENT_ID}",
        f"- 实验题目：{TITLE}",
        "- 实验环境：Python、pandas、matplotlib、seaborn、plotly",
        "",
    ]
    for index, section in enumerate(SECTIONS, start=1):
        heading = section[0]
        paragraphs = section[1]
        figures = section[2] if len(section) > 2 else []
        lines.append(f"## {CN_NUMBERS[index - 1]}、{heading}")
        lines.append("")
        lines.extend(paragraphs)
        lines.append("")
        for fig_index in figures:
            filename, caption = FIGURES[fig_index - 1]
            lines.append(f"![{caption}](../outputs/figures/{filename})")
            lines.append("")
            lines.append(caption)
            lines.append("")
    REPORT_MD.write_text("\n".join(lines), encoding="utf-8")
    print(f"saved: {REPORT_MD}")


def main() -> None:
    build_docx()
    build_md()


if __name__ == "__main__":
    main()
