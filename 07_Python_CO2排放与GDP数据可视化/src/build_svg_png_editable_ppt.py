from __future__ import annotations

from pathlib import Path
import shutil

from PIL import Image
from pptx import Presentation
from pptx.enum.shapes import MSO_AUTO_SHAPE_TYPE, MSO_CONNECTOR
from pptx.enum.text import MSO_ANCHOR, PP_ALIGN
from pptx.dml.color import RGBColor
from pptx.util import Inches, Pt


ROOT = Path.cwd()
PPT_DIR = ROOT / "交付文件夹" / "05_PPT与作图提示词"
REF_DIR = PPT_DIR / "GPTImage2生成PPT页面"
FIG_DIR = ROOT / "交付文件夹" / "02_可视化图片"
ASSET_DIR = PPT_DIR / "PPT_SVG_PNG拆解素材"
OUT = PPT_DIR / "数据可视化答辩PPT_SVG_PNG元素拆解可编辑版.pptx"
MANIFEST = ASSET_DIR / "素材拆解说明.md"

SLIDE_W, SLIDE_H = 13.333, 7.5

BLUE = RGBColor(29, 53, 87)
TEAL = RGBColor(42, 157, 143)
ORANGE = RGBColor(231, 111, 81)
LIGHT_BLUE = RGBColor(216, 236, 248)
LIGHT_GRAY = RGBColor(243, 244, 246)
PALE = RGBColor(250, 252, 255)
WHITE = RGBColor(255, 255, 255)
DARK = RGBColor(31, 41, 55)
GRAY = RGBColor(107, 114, 128)
LINE = RGBColor(229, 231, 235)


SLIDES = [
    ("01_封面.png", "封面", "全球 CO2 排放、经济发展与人口规模关系可视化分析"),
    ("02_背景现状.png", "背景现状", "背景/现状"),
    ("03_研究意义.png", "研究意义", "研究意义"),
    ("04_数据来源字段.png", "数据来源字段", "数据来源与字段"),
    ("05_技术路线.png", "技术路线", "技术路线"),
    ("06_长期趋势分析.png", "长期趋势分析", "长期趋势分析"),
    ("07_GDP与排放关系.png", "GDP与排放关系", "GDP 与人均排放关系"),
    ("08_地区经济分组差异.png", "地区经济分组差异", "地区与经济分组差异"),
    ("09_排名与人口规模.png", "排名与人口规模", "排名与人口规模"),
    ("10_二维矩阵与三维曲面.png", "二维矩阵与三维曲面", "二维矩阵与三维曲面"),
    ("11_空间分布视角.png", "空间分布视角", "空间分布视角"),
    ("12_三维多变量视角.png", "三维多变量视角", "三维多变量视角"),
    ("13_方法体系与可复现性.png", "方法体系与可复现性", "方法体系与可复现性"),
    ("14_结论与展望.png", "结论与展望", "主要结论与展望"),
    ("15_参考文献与致谢.png", "参考文献与致谢", "参考文献与致谢"),
]


FIGS = {
    "trend": "01_country_trends.png",
    "bubble": "02_gdp_co2_bubble.png",
    "region": "03_region_distribution.png",
    "ranking": "04_latest_ranking.png",
    "heatmap": "05_country_heatmap.png",
    "map_co2": "07_各国人均CO2排放空间分布.png",
    "map_gdp": "08_各国人均GDP空间分布.png",
    "corr": "12_CO2_GDP_人口相关性热力图.png",
    "gdp_group": "13_不同GDP水平国家人均CO2分布.png",
    "pop_group": "14_不同人口规模国家人均CO2对比.png",
    "compare": "15_主要国家1990与2022人均CO2对比.png",
    "pop_bubble": "16_主要国家CO2与人口气泡对比.png",
    "flow": "17_CO2排放数据可视化分析流程.png",
    "method": "18_分析问题与可视化方法对应关系.png",
    "scatter3d": "19_3D_GDP_CO2_人口散点图.png",
    "surface3d": "20_3D_主要国家CO2时序曲面.png",
    "space3d": "22_3D_全球人均CO2空间分布.png",
    "track3d": "23_3D_代表国家GDP与CO2轨迹.png",
    "bubble3d": "24_3D_2022年GDP_CO2_人口气泡图.png",
}


def safe_name(text: str) -> str:
    return "".join(ch if ch.isalnum() or ch in "_-" else "_" for ch in text)


def rgb_hex(color: RGBColor) -> str:
    return f"#{color[0]:02X}{color[1]:02X}{color[2]:02X}"


def write_svg(path: Path, variant: str = "data_lines") -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    if variant == "data_lines":
        svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="1200" height="360" viewBox="0 0 1200 360">
  <rect width="1200" height="360" fill="none"/>
  <g fill="none" stroke="{rgb_hex(TEAL)}" stroke-width="4" opacity="0.75">
    <path d="M20,280 C180,80 310,310 470,140 S820,80 1000,210 S1130,300 1180,100"/>
    <path d="M40,210 C190,120 330,260 520,95 S790,170 965,70 S1100,115 1185,260"/>
  </g>
  <g fill="{rgb_hex(ORANGE)}" opacity="0.8">
    <circle cx="145" cy="145" r="8"/><circle cx="320" cy="248" r="6"/>
    <circle cx="545" cy="102" r="7"/><circle cx="740" cy="145" r="5"/>
    <circle cx="980" cy="76" r="8"/><circle cx="1115" cy="247" r="6"/>
  </g>
</svg>"""
    elif variant == "dots":
        dots = []
        for y in range(20, 220, 36):
            for x in range(20, 260, 36):
                dots.append(f'<circle cx="{x}" cy="{y}" r="5"/>')
        svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="280" height="240" viewBox="0 0 280 240">
  <rect width="280" height="240" fill="none"/>
  <g fill="{rgb_hex(TEAL)}" opacity="0.35">{''.join(dots)}</g>
</svg>"""
    else:
        svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="600" height="80" viewBox="0 0 600 80">
  <rect width="600" height="80" rx="18" fill="{rgb_hex(LIGHT_BLUE)}"/>
  <path d="M30 44 H570" stroke="{rgb_hex(BLUE)}" stroke-width="3"/>
  <path d="M545 26 L570 44 L545 62" fill="none" stroke="{rgb_hex(BLUE)}" stroke-width="3"/>
</svg>"""
    path.write_text(svg, encoding="utf-8")


def copy_chart_assets(slide_dir: Path, keys: list[str]) -> list[Path]:
    copied: list[Path] = []
    for key in keys:
        src = FIG_DIR / FIGS[key]
        if src.exists():
            dst = slide_dir / src.name
            shutil.copy2(src, dst)
            copied.append(dst)
    return copied


def crop_reference(src: Path, out_dir: Path, specs: list[tuple[str, tuple[int, int, int, int]]]) -> list[Path]:
    out_dir.mkdir(parents=True, exist_ok=True)
    img = Image.open(src).convert("RGB")
    w, h = img.size
    paths: list[Path] = []
    for name, box in specs:
        left = int(box[0] * w / 2048)
        top = int(box[1] * h / 1152)
        right = int(box[2] * w / 2048)
        bottom = int(box[3] * h / 1152)
        crop = img.crop((left, top, right, bottom))
        dst = out_dir / f"{name}.png"
        crop.save(dst)
        paths.append(dst)
    return paths


def add_text(slide, text: str, x: float, y: float, w: float, h: float, size: float,
             color=DARK, bold=False, font="Microsoft YaHei", align=PP_ALIGN.LEFT):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.TOP
    tf.margin_left = Inches(0.04)
    tf.margin_right = Inches(0.04)
    tf.margin_top = Inches(0.02)
    tf.margin_bottom = Inches(0.02)
    p = tf.paragraphs[0]
    p.alignment = align
    run = p.add_run()
    run.text = text
    run.font.name = font
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    return box


def add_title(slide, title: str, subtitle: str = "") -> None:
    add_text(slide, title, 0.55, 0.28, 8.8, 0.48, 24, BLUE, True)
    if subtitle:
        add_text(slide, subtitle, 0.58, 0.78, 8.9, 0.28, 9.5, GRAY)
    bar = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(0.58), Inches(1.08), Inches(1.36), Inches(0.045))
    bar.fill.solid()
    bar.fill.fore_color.rgb = TEAL
    bar.line.fill.background()


def add_page(slide, idx: int) -> None:
    add_text(slide, f"{idx:02d}/15", 12.1, 7.05, 0.75, 0.22, 9, GRAY, False, "Times New Roman", PP_ALIGN.RIGHT)


def add_card(slide, x: float, y: float, w: float, h: float, title: str = "", body: str = "",
             fill=WHITE, line=LINE, accent=None):
    shape = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.ROUNDED_RECTANGLE, Inches(x), Inches(y), Inches(w), Inches(h))
    shape.fill.solid()
    shape.fill.fore_color.rgb = fill
    shape.line.color.rgb = line
    shape.line.width = Pt(0.8)
    if accent:
        bar = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(x), Inches(y), Inches(0.07), Inches(h))
        bar.fill.solid()
        bar.fill.fore_color.rgb = accent
        bar.line.fill.background()
    if title:
        add_text(slide, title, x + 0.18, y + 0.14, w - 0.34, 0.28, 12.5, BLUE, True)
    if body:
        add_text(slide, body, x + 0.18, y + (0.45 if title else 0.12), w - 0.34, h - (0.52 if title else 0.18), 10.2, DARK)
    return shape


def add_bullets(slide, x: float, y: float, w: float, h: float, title: str, bullets: list[str], accent=TEAL):
    add_card(slide, x, y, w, h, "", "", WHITE, LINE, accent)
    add_text(slide, title, x + 0.2, y + 0.14, w - 0.35, 0.27, 12.8, BLUE, True)
    add_text(slide, "\n".join(f"• {b}" for b in bullets), x + 0.24, y + 0.53, w - 0.42, h - 0.62, 10.3, DARK)


def add_image(slide, filename: str, x: float, y: float, w: float, h: float, from_assets: Path | None = None):
    path = (from_assets / filename) if from_assets else (FIG_DIR / filename)
    if path.exists():
        slide.shapes.add_picture(str(path), Inches(x), Inches(y), width=Inches(w), height=Inches(h))


def add_reference_crop(slide, path: Path, x: float, y: float, w: float, h: float, transparency_box=True):
    if path.exists():
        slide.shapes.add_picture(str(path), Inches(x), Inches(y), width=Inches(w), height=Inches(h))
        if transparency_box:
            mask = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(x), Inches(y), Inches(w), Inches(h))
            mask.fill.solid()
            mask.fill.fore_color.rgb = WHITE
            mask.fill.transparency = 25
            mask.line.fill.background()


def connect(slide, x1: float, y1: float, x2: float, y2: float, color=BLUE):
    c = slide.shapes.add_connector(MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1), Inches(x2), Inches(y2))
    c.line.color.rgb = color
    c.line.width = Pt(1.4)
    return c


def base_slide(prs: Presentation):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    bg = slide.background.fill
    bg.solid()
    bg.fore_color.rgb = PALE
    return slide


def add_table(slide, x: float, y: float, w: float, h: float, headers: list[str], rows: list[list[str]]):
    table = slide.shapes.add_table(len(rows) + 1, len(headers), Inches(x), Inches(y), Inches(w), Inches(h)).table
    for j, htxt in enumerate(headers):
        cell = table.cell(0, j)
        cell.text = htxt
        cell.fill.solid()
        cell.fill.fore_color.rgb = LIGHT_BLUE
    for i, row in enumerate(rows, start=1):
        for j, txt in enumerate(row):
            table.cell(i, j).text = txt
    for row in table.rows:
        for cell in row.cells:
            for p in cell.text_frame.paragraphs:
                for run in p.runs:
                    run.font.name = "Microsoft YaHei"
                    run.font.size = Pt(8.8)
                    run.font.color.rgb = DARK
    return table


def build_assets() -> dict[int, dict[str, list[Path]]]:
    if ASSET_DIR.exists():
        shutil.rmtree(ASSET_DIR)
    ASSET_DIR.mkdir(parents=True, exist_ok=True)

    asset_map: dict[int, dict[str, list[Path]]] = {}
    crop_specs = {
        1: [("右侧视觉参考局部", (1100, 0, 2048, 1152))],
        2: [("右侧工业能源图片局部", (1320, 100, 2048, 760))],
        3: [("背景纹理局部", (0, 0, 2048, 240))],
        4: [("网页卡片局部", (100, 160, 780, 720))],
        5: [("流程装饰局部", (120, 170, 1940, 660))],
        11: [("空间背景局部", (1120, 0, 2048, 520))],
        12: [("三维背景局部", (1100, 0, 2048, 560))],
        14: [("结论背景局部", (1120, 0, 2048, 600))],
        15: [("致谢视觉局部", (1120, 0, 2048, 720))],
    }
    chart_keys = {
        6: ["trend", "compare"],
        7: ["bubble", "corr"],
        8: ["region", "gdp_group"],
        9: ["ranking", "pop_group", "pop_bubble"],
        10: ["heatmap", "surface3d"],
        11: ["map_co2", "map_gdp", "space3d"],
        12: ["scatter3d", "track3d", "bubble3d"],
        13: ["flow", "method"],
    }
    for idx, (ref_name, label, _) in enumerate(SLIDES, start=1):
        slide_dir = ASSET_DIR / f"{idx:02d}_{safe_name(label)}"
        slide_dir.mkdir(parents=True, exist_ok=True)
        src = REF_DIR / ref_name
        refs = crop_reference(src, slide_dir, crop_specs.get(idx, [])) if src.exists() else []
        charts = copy_chart_assets(slide_dir, chart_keys.get(idx, []))
        svg1 = slide_dir / f"{idx:02d}_{label}_数据流线.svg"
        svg2 = slide_dir / f"{idx:02d}_{label}_点阵装饰.svg"
        write_svg(svg1, "data_lines")
        write_svg(svg2, "dots")
        asset_map[idx] = {"refs": refs, "charts": charts, "svgs": [svg1, svg2]}
    return asset_map


def build_ppt(asset_map: dict[int, dict[str, list[Path]]]) -> None:
    prs = Presentation()
    prs.slide_width = Inches(SLIDE_W)
    prs.slide_height = Inches(SLIDE_H)

    # 1
    s = base_slide(prs)
    if asset_map[1]["refs"]:
        add_reference_crop(s, asset_map[1]["refs"][0], 7.85, 0, 5.48, 7.5, False)
    panel = s.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(0), Inches(0), Inches(8.05), Inches(7.5))
    panel.fill.solid()
    panel.fill.fore_color.rgb = RGBColor(248, 251, 253)
    panel.line.fill.background()
    add_text(s, "数据可视化课程大作业", 0.65, 0.58, 2.8, 0.3, 11, TEAL, True)
    add_text(s, "全球 CO2 排放、经济发展与人口规模关系可视化分析", 0.65, 1.35, 6.7, 1.3, 30, BLUE, True)
    add_text(s, "基于 Our World in Data 公开数据集的多变量可视化分析", 0.68, 2.78, 5.8, 0.35, 15, DARK)
    add_text(s, "实验报告 / 答辩展示\n赵亚伟  201011211058", 0.68, 5.72, 5.6, 0.55, 13, DARK)
    for i, tag in enumerate(["Python", "pandas", "matplotlib", "seaborn", "3D"]):
        add_card(s, 0.68 + i * 1.05, 6.43, 0.92, 0.32, "", tag, LIGHT_BLUE, LIGHT_BLUE)
    for i in range(16):
        dot = s.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.OVAL, Inches(5.85 + (i % 4) * 0.3), Inches(0.65 + (i // 4) * 0.25), Inches(0.05), Inches(0.05))
        dot.fill.solid()
        dot.fill.fore_color.rgb = TEAL
        dot.line.fill.background()
    add_page(s, 1)

    # 2
    s = base_slide(prs)
    if asset_map[2]["refs"]:
        add_reference_crop(s, asset_map[2]["refs"][0], 8.35, 0.7, 4.3, 2.35, True)
    add_title(s, "背景/现状", "从全球气候问题进入数据分析问题")
    add_bullets(s, 0.65, 1.45, 4.65, 3.2, "问题背景", [
        "全球气候变化使 CO2 排放成为重要议题",
        "工业生产、能源消费和城市化持续影响排放",
        "总量指标容易受到人口规模影响",
        "人均指标更适合比较国家排放强度",
    ], TEAL)
    add_card(s, 5.65, 1.65, 2.55, 1.1, "总排放量", "反映整体规模\n受人口规模影响明显", LIGHT_GRAY, accent=ORANGE)
    add_card(s, 9.0, 3.35, 2.55, 1.1, "人均排放", "反映个体平均强度\n适合横向比较", LIGHT_GRAY, accent=TEAL)
    connect(s, 8.18, 2.2, 9.05, 3.35, ORANGE)
    for i, tag in enumerate(["工业排放", "能源消费", "城市化"]):
        add_card(s, 5.7 + i * 1.25, 5.08, 1.05, 0.36, "", tag, LIGHT_BLUE, LIGHT_BLUE)
    add_card(s, 1.05, 6.15, 10.75, 0.55, "", "单一指标难以解释全球排放差异，需要把经济发展、人口规模和地区差异放在同一分析框架中。", RGBColor(255, 247, 237), RGBColor(254, 215, 170), ORANGE)
    add_page(s, 2)

    # 3
    s = base_slide(prs)
    add_title(s, "研究意义", "现实议题、分析方法与课程目标的结合")
    add_text(s, "CO2 × GDP × Population", 4.25, 1.2, 4.9, 0.45, 22, BLUE, True, "Times New Roman", PP_ALIGN.CENTER)
    quadrants = [
        ("现实意义", ["理解全球碳排放格局", "关注能源转型与可持续发展"], 0.8, 1.75, TEAL),
        ("分析意义", ["建立多变量解释视角", "比较国家与地区差异"], 6.8, 1.75, ORANGE),
        ("课程意义", ["覆盖获取、清洗、绘图和解释", "训练图表选择与视觉编码"], 0.8, 4.15, BLUE),
        ("交付意义", ["形成报告、PPT、图表和代码", "保留可复现的数据链路"], 6.8, 4.15, TEAL),
    ]
    for title, bullets, x, y, color in quadrants:
        add_bullets(s, x, y, 5.1, 1.7, title, bullets, color)
    connect(s, 4.7, 1.65, 3.35, 2.25, TEAL)
    connect(s, 8.6, 1.65, 9.0, 2.25, ORANGE)
    connect(s, 4.7, 1.65, 3.35, 4.65, BLUE)
    connect(s, 8.6, 1.65, 9.0, 4.65, TEAL)
    add_page(s, 3)

    # 4
    s = base_slide(prs)
    add_title(s, "数据来源与字段", "Our World in Data - CO2 emissions vs GDP")
    add_card(s, 0.7, 1.35, 4.55, 3.2, "数据源卡片", "数据集：CO2 emissions vs GDP\n来源：Our World in Data\n原始数据：约 28,000 行\n实体数量：国家、地区和聚合实体\n年份范围：历史年份至 2024\n分析口径：优先筛选三位 ISO 国家代码", WHITE, accent=TEAL)
    rows = [
        ["Entity", "国家或地区", "分组与标注"],
        ["Year", "年份", "时间序列"],
        ["Per capita emissions", "人均 CO2", "核心指标"],
        ["GDP per capita", "人均 GDP", "经济变量"],
        ["Population", "人口", "气泡大小"],
        ["World region", "世界区域", "颜色分组"],
    ]
    add_table(s, 5.65, 1.33, 6.85, 3.7, ["字段", "含义", "用途"], rows)
    add_card(s, 2.0, 5.78, 9.2, 0.55, "", "CSV  →  pandas  →  co2_clean.csv  →  figures  →  report", RGBColor(239, 246, 255), LIGHT_BLUE, TEAL)
    add_page(s, 4)

    # 5
    s = base_slide(prs)
    add_title(s, "技术路线", "从原始数据到可复现交付材料")
    steps = [("数据下载", "raw csv"), ("原始检查", "metadata"), ("字段标准化", "clean csv"), ("缺失值处理", "valid rows"),
             ("探索性分析", "summary"), ("二维图表", "2D figures"), ("3D 图表", "3D figures"), ("报告交付", "zip")]
    for i, (name, note) in enumerate(steps):
        x = 0.45 + i * 1.55
        add_card(s, x, 2.2, 1.22, 0.85, name, note, LIGHT_BLUE, LIGHT_BLUE)
        add_text(s, f"{i+1}", x + 0.03, 2.06, 0.22, 0.18, 8.5, WHITE, True, "Times New Roman", PP_ALIGN.CENTER)
        if i < len(steps) - 1:
            connect(s, x + 1.22, 2.62, x + 1.49, 2.62, BLUE)
    add_card(s, 1.2, 4.65, 10.6, 0.65, "", "工具链：Python · pandas · matplotlib · seaborn · mplot3d · python-docx · python-pptx", WHITE, LINE, TEAL)
    add_page(s, 5)

    # 6
    s = base_slide(prs)
    add_title(s, "长期趋势分析", "主要国家的人均 CO2 排放变化")
    add_image(s, FIGS["trend"], 0.55, 1.25, 7.35, 4.35)
    add_bullets(s, 8.3, 1.25, 4.2, 2.2, "关键发现", [
        "国家间排放轨迹差异明显",
        "部分发达经济体呈高位后回落",
        "发展中经济体仍处阶段性上升",
        "1990 与 2022 对比揭示变化方向",
    ], ORANGE)
    add_image(s, FIGS["compare"], 8.55, 3.75, 3.55, 2.15)
    add_text(s, "图 1  主要国家人均 CO2 排放变化趋势", 1.4, 5.75, 5.8, 0.25, 10, GRAY, False, align=PP_ALIGN.CENTER)
    add_page(s, 6)

    # 7
    s = base_slide(prs)
    add_title(s, "GDP 与人均排放关系", "经济发展水平与排放强度的关联")
    add_image(s, FIGS["bubble"], 0.55, 1.25, 7.1, 4.1)
    add_bullets(s, 8.05, 1.2, 2.35, 1.7, "读图方式", ["横轴：人均 GDP", "纵轴：人均 CO2", "颜色：世界区域", "气泡：人口规模"], TEAL)
    add_card(s, 10.65, 1.2, 1.65, 1.1, "相关性", "r = 0.605\n中等偏强正相关", RGBColor(255, 247, 237), accent=ORANGE)
    add_image(s, FIGS["corr"], 8.1, 3.3, 3.9, 2.65)
    add_text(s, "经济发展与排放强度相关，但不是唯一决定因素。", 1.1, 5.76, 6.3, 0.25, 10, GRAY, False, align=PP_ALIGN.CENTER)
    add_page(s, 7)

    # 8
    s = base_slide(prs)
    add_title(s, "地区与经济分组差异", "用分布图观察组间差异和组内离散")
    add_text(s, "地区分布视角", 1.2, 1.18, 3, 0.25, 12, BLUE, True)
    add_image(s, FIGS["region"], 0.55, 1.55, 5.95, 3.6)
    add_text(s, "经济分组视角", 7.1, 1.18, 3, 0.25, 12, BLUE, True)
    add_image(s, FIGS["gdp_group"], 6.95, 1.55, 5.55, 3.6)
    add_card(s, 1.2, 5.75, 10.6, 0.55, "", "地区中位数差异明显 · 地区内部离散程度较大 · GDP 分组越高，人均排放整体越高", WHITE, LINE, TEAL)
    add_page(s, 8)

    # 9
    s = base_slide(prs)
    add_title(s, "排名与人口规模", "识别高排放国家，并解释人口变量的影响")
    add_image(s, FIGS["ranking"], 0.55, 1.25, 6.55, 4.75)
    add_image(s, FIGS["pop_group"], 7.45, 1.15, 2.8, 1.95)
    add_image(s, FIGS["pop_bubble"], 7.45, 3.65, 2.8, 1.9)
    add_bullets(s, 10.55, 1.35, 2.25, 3.7, "解释", ["排名图识别高人均排放国家", "人口规模不直接决定人均排放", "气泡图展示总量与人均的错位"], ORANGE)
    add_page(s, 9)

    # 10
    s = base_slide(prs)
    add_title(s, "二维矩阵与三维曲面", "同一问题的两种视觉表达")
    add_text(s, "二维热力图", 1.0, 1.15, 2.0, 0.25, 12, BLUE, True)
    add_image(s, FIGS["heatmap"], 0.55, 1.55, 5.75, 2.8)
    add_text(s, "3D 时序曲面", 7.2, 1.15, 2.3, 0.25, 12, BLUE, True)
    add_image(s, FIGS["surface3d"], 6.95, 1.45, 5.35, 3.15)
    connect(s, 6.25, 2.95, 6.9, 2.95, TEAL)
    add_card(s, 1.2, 5.45, 10.6, 0.65, "", "热力图适合快速比较国家与年份，3D 曲面强调连续变化和峰值；二者结合增强时间模式表达。", WHITE, LINE, TEAL)
    add_page(s, 10)

    # 11
    s = base_slide(prs)
    if asset_map[11]["refs"]:
        add_reference_crop(s, asset_map[11]["refs"][0], 8.95, 0, 4.38, 1.85, True)
    add_title(s, "空间分布视角", "把国家差异放回全球空间")
    add_image(s, FIGS["map_co2"], 0.55, 1.25, 6.25, 4.0)
    add_image(s, FIGS["map_gdp"], 7.1, 1.25, 4.7, 2.05)
    add_image(s, FIGS["space3d"], 7.1, 3.75, 3.6, 2.45)
    add_card(s, 1.15, 5.75, 10.8, 0.55, "", "空间差异是理解全球排放格局的重要维度，能补充排名和趋势图难以表达的地理结构。", WHITE, LINE, TEAL)
    add_page(s, 11)

    # 12
    s = base_slide(prs)
    if asset_map[12]["refs"]:
        add_reference_crop(s, asset_map[12]["refs"][0], 9.0, 0, 4.33, 1.95, True)
    add_title(s, "三维多变量视角", "把 GDP、CO2、人口与时间放进同一空间")
    add_image(s, FIGS["scatter3d"], 0.55, 1.25, 5.75, 4.3)
    add_image(s, FIGS["track3d"], 6.75, 1.25, 4.0, 2.15)
    add_image(s, FIGS["bubble3d"], 6.75, 3.9, 4.0, 2.15)
    add_bullets(s, 10.95, 1.55, 1.95, 3.1, "坐标含义", ["X：人均 GDP", "Y：人均 CO2", "Z：人口或年份"], TEAL)
    add_page(s, 12)

    # 13
    s = base_slide(prs)
    add_title(s, "方法体系与可复现性", "图表选择服务于分析问题")
    add_image(s, FIGS["flow"], 0.6, 1.25, 8.0, 2.0)
    add_image(s, FIGS["method"], 0.6, 3.65, 8.0, 2.35)
    add_bullets(s, 9.0, 1.25, 3.5, 1.2, "图表选择", ["服务于分析问题"], BLUE)
    add_bullets(s, 9.0, 2.75, 3.5, 1.2, "视觉编码", ["服务于变量表达"], TEAL)
    add_bullets(s, 9.0, 4.25, 3.5, 1.2, "复现流程", ["保证结果可靠"], ORANGE)
    add_text(s, "src/run_all.py → figures → report docx", 9.05, 5.8, 3.45, 0.3, 10, GRAY, False, "Times New Roman")
    add_page(s, 13)

    # 14
    s = base_slide(prs)
    if asset_map[14]["refs"]:
        add_reference_crop(s, asset_map[14]["refs"][0], 9.05, 0, 4.28, 2.05, True)
    add_title(s, "主要结论与展望", "从描述性可视化走向解释性分析")
    add_bullets(s, 0.75, 1.35, 5.55, 4.55, "主要结论", [
        "全球人均 CO2 排放存在明显国家与地区差异",
        "GDP 与人均 CO2 呈中等偏强正相关",
        "人口规模影响总量解读，但不能单独解释人均排放",
        "二维与三维图表结合能够提升多变量表达能力",
    ], TEAL)
    add_bullets(s, 6.95, 1.35, 5.55, 4.55, "不足与展望", [
        "地图图层可继续引入更高精度边界数据",
        "后续可加入能源结构和产业结构变量",
        "可进一步制作交互式网页仪表盘",
        "可加入聚类模型识别国家排放类型",
    ], ORANGE)
    add_page(s, 14)

    # 15
    s = base_slide(prs)
    if asset_map[15]["refs"]:
        add_reference_crop(s, asset_map[15]["refs"][0], 8.6, 0.7, 4.25, 2.85, True)
    add_title(s, "参考文献与致谢", "数据、工具与课程实践")
    refs = [
        "[1] Our World in Data. CO2 emissions vs GDP dataset.",
        "[2] pandas development team. pandas documentation.",
        "[3] Hunter J D. Matplotlib: A 2D Graphics Environment.",
        "[4] Waskom M L. seaborn: statistical data visualization.",
    ]
    add_card(s, 0.75, 1.35, 6.9, 3.6, "主要参考文献", "\n".join(refs), WHITE, LINE, TEAL)
    add_text(s, "感谢聆听", 8.15, 4.18, 3.6, 0.55, 30, BLUE, True, align=PP_ALIGN.CENTER)
    add_text(s, "欢迎批评指正", 8.15, 4.88, 3.6, 0.35, 15, DARK, False, align=PP_ALIGN.CENTER)
    add_card(s, 8.45, 5.65, 3.0, 0.45, "", "CO2 · GDP · Population · Visualization", LIGHT_BLUE, LIGHT_BLUE)
    add_page(s, 15)

    OUT.parent.mkdir(parents=True, exist_ok=True)
    prs.save(OUT)


def write_manifest(asset_map: dict[int, dict[str, list[Path]]]) -> None:
    lines = [
        "# PPT_SVG_PNG 拆解素材说明",
        "",
        "本目录用于保存 15 张 GPT Image 2 生成页面拆解后的可复用素材，并配套生成一份可编辑 PowerPoint。",
        "",
        "处理原则：",
        "",
        "- 未把 15 张原始页面图片作为整页背景插入 PPT。",
        "- 标题、正文、标签、结论卡片、页码均在 PPT 中重建为可编辑文本框。",
        "- 卡片、色块、分隔线、箭头和流程节点尽量使用 PPT 原生形状重建。",
        "- 数据流线、点阵等装饰元素导出为 SVG 素材，PPT 中对应效果主要用原生形状重建，以保证可编辑稳定性。",
        "- 复杂图表、地图和 3D 可视化使用项目原始高清 PNG 图表，标题、图题和说明文字保持可编辑。",
        "- 局部照片或复杂背景仅按区域裁剪为 PNG 元素，不做整页截图背景。",
        "",
        f"输出 PPT：`{OUT}`",
        "",
    ]
    for idx, (_, label, title) in enumerate(SLIDES, start=1):
        data = asset_map[idx]
        lines.extend([
            f"## 第 {idx} 页：{title}",
            "",
            f"- 素材目录：`{ASSET_DIR / f'{idx:02d}_{safe_name(label)}'}`",
            f"- SVG 装饰元素：{len(data['svgs'])} 个",
            f"- 原图局部 PNG：{len(data['refs'])} 个",
            f"- 原始高清图表 PNG：{len(data['charts'])} 个",
            "- PPT 可编辑层：标题、正文、卡片、流程节点、说明文字、页码。",
            "",
        ])
        for group_name, group in [("SVG", data["svgs"]), ("局部 PNG", data["refs"]), ("图表 PNG", data["charts"])]:
            for p in group:
                lines.append(f"  - {group_name}：`{p.name}`")
        lines.append("")
    MANIFEST.write_text("\n".join(lines), encoding="utf-8")


def validate_outputs() -> None:
    prs = Presentation(str(OUT))
    if len(prs.slides) != 15:
        raise RuntimeError(f"slide count error: {len(prs.slides)}")
    if prs.slide_width != Inches(SLIDE_W) or prs.slide_height != Inches(SLIDE_H):
        raise RuntimeError("slide size is not 16:9")
    if not MANIFEST.exists():
        raise RuntimeError("manifest missing")


def main() -> None:
    asset_map = build_assets()
    build_ppt(asset_map)
    write_manifest(asset_map)
    validate_outputs()
    print(f"saved pptx: {OUT}")
    print(f"saved assets: {ASSET_DIR}")
    print(f"saved manifest: {MANIFEST}")


if __name__ == "__main__":
    main()
