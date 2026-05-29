from __future__ import annotations

from pathlib import Path

from pptx import Presentation
from pptx.enum.shapes import MSO_AUTO_SHAPE_TYPE, MSO_CONNECTOR
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.dml.color import RGBColor
from pptx.util import Inches, Pt


ROOT = Path.cwd()
OUT = ROOT / "交付文件夹" / "05_PPT与作图提示词" / "数据可视化答辩PPT_可编辑版.pptx"
FIG = ROOT / "交付文件夹" / "02_可视化图片"
REF = ROOT / "交付文件夹" / "05_PPT与作图提示词" / "GPTImage2生成PPT页面"

W, H = 13.333, 7.5
BLUE = RGBColor(29, 53, 87)
TEAL = RGBColor(42, 157, 143)
ORANGE = RGBColor(231, 111, 81)
LIGHT_BLUE = RGBColor(216, 236, 248)
LIGHT_GRAY = RGBColor(243, 244, 246)
DARK = RGBColor(31, 41, 55)
GRAY = RGBColor(107, 114, 128)
WHITE = RGBColor(255, 255, 255)


def add_text(slide, text, x, y, w, h, size=16, bold=False, color=DARK, font="Microsoft YaHei", align=PP_ALIGN.LEFT):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.TOP
    p = tf.paragraphs[0]
    p.alignment = align
    run = p.add_run()
    run.text = text
    run.font.name = font
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    return box


def add_title(slide, title, subtitle=None):
    add_text(slide, title, 0.55, 0.32, 8.5, 0.45, 25, True, BLUE)
    if subtitle:
        add_text(slide, subtitle, 0.58, 0.82, 8.4, 0.25, 9.5, False, GRAY)
    line = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(0.55), Inches(1.08), Inches(1.35), Inches(0.04))
    line.fill.solid()
    line.fill.fore_color.rgb = TEAL
    line.line.fill.background()


def add_page(slide, n):
    add_text(slide, f"{n:02d}/15", 12.15, 7.05, 0.7, 0.22, 9, False, GRAY, "Times New Roman", PP_ALIGN.RIGHT)


def add_bg(slide, ref_name, opacity_cover=True):
    path = REF / ref_name
    if path.exists():
        slide.shapes.add_picture(str(path), Inches(8.9), Inches(0.0), width=Inches(4.45), height=Inches(2.5))
        cover = slide.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(8.9), Inches(0), Inches(4.45), Inches(2.5))
        cover.fill.solid()
        cover.fill.fore_color.rgb = WHITE
        cover.fill.transparency = 38
        cover.line.fill.background()


def add_card(slide, x, y, w, h, title=None, body=None, fill=WHITE, line=RGBColor(229, 231, 235), accent=None):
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
        add_text(slide, title, x + 0.18, y + 0.13, w - 0.32, 0.25, 12.5, True, BLUE)
    if body:
        add_text(slide, body, x + 0.18, y + 0.46, w - 0.32, h - 0.55, 10.5, False, DARK)
    return shape


def bullet_card(slide, x, y, w, h, title, bullets, accent=TEAL):
    add_card(slide, x, y, w, h, fill=WHITE, accent=accent)
    add_text(slide, title, x + 0.22, y + 0.16, w - 0.44, 0.28, 13, True, BLUE)
    body = "\n".join([f"• {b}" for b in bullets])
    add_text(slide, body, x + 0.25, y + 0.55, w - 0.5, h - 0.65, 10.8, False, DARK)


def add_image(slide, filename, x, y, w, h):
    path = FIG / filename
    if path.exists():
        slide.shapes.add_picture(str(path), Inches(x), Inches(y), width=Inches(w), height=Inches(h))


def add_ref_thumb(slide, ref_name, x, y, w, h):
    path = REF / ref_name
    if path.exists():
        slide.shapes.add_picture(str(path), Inches(x), Inches(y), width=Inches(w), height=Inches(h))


def connector(slide, x1, y1, x2, y2, color=BLUE):
    c = slide.shapes.add_connector(MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1), Inches(x2), Inches(y2))
    c.line.color.rgb = color
    c.line.width = Pt(1.5)
    return c


def base_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    bg = slide.background.fill
    bg.solid()
    bg.fore_color.rgb = RGBColor(250, 252, 255)
    return slide


def make_ppt():
    prs = Presentation()
    prs.slide_width = Inches(W)
    prs.slide_height = Inches(H)

    # 1
    s = base_slide(prs)
    add_ref_thumb(s, "01_封面.png", 7.8, 0, 5.55, 7.5)
    panel = s.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.RECTANGLE, Inches(0), Inches(0), Inches(7.9), Inches(7.5))
    panel.fill.solid(); panel.fill.fore_color.rgb = RGBColor(247, 250, 252); panel.line.fill.background()
    add_text(s, "数据可视化课程大作业", 0.65, 0.58, 2.5, 0.28, 11, True, TEAL)
    add_text(s, "全球 CO2 排放、经济发展与人口规模关系可视化分析", 0.65, 1.42, 6.6, 1.3, 31, True, BLUE)
    add_text(s, "数据可视化实验报告", 0.68, 2.85, 4.8, 0.4, 18, False, DARK)
    add_text(s, "张景涵｜201011211058｜计算机科学与技术｜2012级", 0.68, 5.85, 6.0, 0.35, 13, False, DARK)
    for i, t in enumerate(["Python", "pandas", "matplotlib", "seaborn", "3D visualization"]):
        add_card(s, 0.68 + i * 1.12, 6.42, 1.02, 0.33, body=t, fill=LIGHT_BLUE, line=LIGHT_BLUE)
    for i in range(18):
        dot = s.shapes.add_shape(MSO_AUTO_SHAPE_TYPE.OVAL, Inches(5.9 + (i % 4) * 0.28), Inches(0.7 + (i // 4) * 0.22), Inches(0.045), Inches(0.045))
        dot.fill.solid(); dot.fill.fore_color.rgb = TEAL; dot.line.fill.background()
    add_page(s, 1)

    # 2
    s = base_slide(prs); add_bg(s, "02_背景现状.png"); add_title(s, "背景/现状", "为什么从 CO2、GDP 与人口规模切入")
    bullet_card(s, 0.65, 1.45, 4.6, 3.25, "问题背景", ["全球气候变化使 CO2 排放成为重要议题", "工业生产、能源消费与交通运输持续影响排放", "总量指标容易受到人口规模影响", "人均指标更适合比较国家排放强度"], TEAL)
    add_card(s, 5.65, 1.65, 2.7, 1.1, "总排放量", "反映国家整体排放规模\n容易受人口规模影响", LIGHT_GRAY, accent=ORANGE)
    add_card(s, 9.0, 1.65, 2.7, 1.1, "人均排放", "反映个体平均排放强度\n更适合国家间比较", LIGHT_GRAY, accent=TEAL)
    connector(s, 8.35, 2.2, 9.0, 2.2, ORANGE)
    add_card(s, 5.7, 3.55, 5.7, 0.95, body="单一指标难以解释全球排放差异，需要结合经济发展、人口规模与地区差异。", fill=RGBColor(255, 247, 237), line=RGBColor(254, 215, 170), accent=ORANGE)
    for i, tag in enumerate(["工业排放", "能源消费", "城市化"]):
        add_card(s, 8.65 + i * 1.15, 5.35, 1.0, 0.36, body=tag, fill=LIGHT_BLUE, line=LIGHT_BLUE)
    add_page(s, 2)

    # 3
    s = base_slide(prs); add_bg(s, "03_研究意义.png"); add_title(s, "研究意义", "从现实问题到课程实践")
    add_text(s, "CO2 × GDP × Population", 4.55, 1.2, 4.4, 0.45, 22, True, BLUE, "Times New Roman", PP_ALIGN.CENTER)
    items = [
        ("现实意义", ["理解全球碳排放格局", "关注能源转型与可持续发展"], 0.8, 1.75, TEAL),
        ("分析意义", ["建立多变量解释视角", "比较国家与地区差异"], 6.8, 1.75, ORANGE),
        ("课程意义", ["覆盖获取、清洗、绘图、解释", "形成可复现流程"], 0.8, 4.15, BLUE),
        ("交付意义", ["形成报告、PPT、图表", "保留代码和数据链路"], 6.8, 4.15, TEAL),
    ]
    for title, bullets, x, y, color in items:
        bullet_card(s, x, y, 5.1, 1.7, title, bullets, color)
    add_page(s, 3)

    # 4
    s = base_slide(prs); add_bg(s, "04_数据来源字段.png"); add_title(s, "数据来源与字段", "Our World in Data - CO2 emissions vs GDP")
    add_card(s, 0.7, 1.45, 4.5, 3.0, "数据源卡片", "数据集：CO2 emissions vs GDP\n来源：Our World in Data\n原始数据：32858 行\n实体数量：244 个国家或地区\n年份范围：1—2024\n最新综合分析年份：2022", fill=WHITE, accent=TEAL)
    rows = [("Entity", "国家或地区", "分组与标注"), ("Year", "年份", "时间序列"), ("Per capita emissions", "人均 CO2", "核心指标"), ("GDP per capita", "人均 GDP", "经济变量"), ("Population", "人口", "气泡大小"), ("World region", "世界区域", "颜色分组")]
    table = s.shapes.add_table(len(rows)+1, 3, Inches(5.65), Inches(1.35), Inches(6.9), Inches(3.75)).table
    for j, h in enumerate(["字段", "含义", "可视化用途"]):
        table.cell(0,j).text = h
        table.cell(0,j).fill.solid(); table.cell(0,j).fill.fore_color.rgb = LIGHT_BLUE
    for i, row in enumerate(rows, 1):
        for j, txt in enumerate(row): table.cell(i,j).text = txt
    add_card(s, 2.0, 5.7, 9.2, 0.55, body="CSV  →  pandas  →  co2_clean.csv  →  figures  →  report", fill=RGBColor(239, 246, 255), line=LIGHT_BLUE)
    add_page(s, 4)

    # 5
    s = base_slide(prs); add_bg(s, "05_技术路线.png"); add_title(s, "技术路线", "从原始数据到可复现交付")
    steps = [("数据下载","raw csv"),("原始检查","metadata"),("字段标准化","clean csv"),("缺失处理","valid rows"),("探索分析","summary"),("二维图表","2D figures"),("3D 图表","3D figures"),("报告交付","zip")]
    for i,(a,b) in enumerate(steps):
        x = 0.45 + i*1.55
        add_card(s, x, 2.2, 1.22, 0.85, a, b, fill=LIGHT_BLUE, line=LIGHT_BLUE)
        if i < len(steps)-1: connector(s, x+1.22, 2.62, x+1.49, 2.62)
    add_card(s, 1.2, 4.65, 10.6, 0.65, body="工具链：Python · pandas · matplotlib · seaborn · mplot3d · python-docx", fill=WHITE, accent=TEAL)
    add_card(s, 10.35, 0.42, 1.55, 0.35, body="可复现流程", fill=RGBColor(236,253,245), line=RGBColor(167,243,208))
    add_page(s, 5)

    # 6
    s = base_slide(prs); add_title(s, "长期趋势分析", "主要国家的人均 CO2 排放变化")
    add_image(s, "01_country_trends.png", 0.55, 1.25, 7.4, 4.35)
    bullet_card(s, 8.3, 1.25, 4.2, 2.2, "关键发现", ["国家间排放轨迹差异明显", "发达国家多呈高位后回落", "发展中经济体仍处阶段性上升", "1990—2022 对比揭示变化方向"], ORANGE)
    add_image(s, "15_主要国家1990与2022人均CO2对比.png", 8.55, 3.75, 3.55, 2.15)
    add_text(s, "图1 主要国家人均 CO2 排放变化趋势", 1.4, 5.75, 5.8, 0.25, 10, False, GRAY, align=PP_ALIGN.CENTER)
    add_page(s, 6)

    # 7
    s = base_slide(prs); add_title(s, "GDP 与人均排放关系", "经济发展水平与排放强度")
    add_image(s, "02_gdp_co2_bubble.png", 0.55, 1.25, 7.1, 4.1)
    bullet_card(s, 8.05, 1.2, 2.35, 1.7, "读图方式", ["横轴：人均 GDP", "纵轴：人均 CO2", "颜色：世界区域", "气泡：人口规模"], TEAL)
    add_card(s, 10.65, 1.2, 1.65, 1.1, "相关性", "r = 0.605\n中等偏强正相关", fill=RGBColor(255,247,237), accent=ORANGE)
    add_image(s, "12_CO2_GDP_人口相关性热力图.png", 8.1, 3.3, 3.9, 2.65)
    add_page(s, 7)

    # 8
    s = base_slide(prs); add_title(s, "地区与经济分组差异", "分布视角比平均值更完整")
    add_text(s, "地区分布视角", 1.2, 1.18, 3, 0.25, 12, True, BLUE)
    add_image(s, "03_region_distribution.png", 0.55, 1.55, 5.95, 3.6)
    add_text(s, "经济分组视角", 7.1, 1.18, 3, 0.25, 12, True, BLUE)
    add_image(s, "13_不同GDP水平国家人均CO2分布.png", 6.95, 1.55, 5.55, 3.6)
    add_card(s, 1.2, 5.75, 10.6, 0.55, body="地区中位数差异明显 · 地区内部离散程度较大 · GDP 分组越高，人均排放整体越高", fill=WHITE, accent=TEAL)
    add_page(s, 8)

    # 9
    s = base_slide(prs); add_title(s, "排名与人口规模", "谁高谁低，以及人口变量如何影响解释")
    add_image(s, "04_latest_ranking.png", 0.55, 1.25, 6.55, 4.75)
    add_image(s, "14_不同人口规模国家人均CO2对比.png", 7.45, 1.15, 2.8, 1.95)
    add_image(s, "16_主要国家CO2与人口气泡对比.png", 7.45, 3.65, 2.8, 1.9)
    bullet_card(s, 10.55, 1.35, 2.25, 3.7, "解释", ["排名图识别高人均排放国家", "人口规模不是直接解释变量", "气泡图展示错位关系"], ORANGE)
    add_page(s, 9)

    # 10
    s = base_slide(prs); add_title(s, "二维矩阵与三维曲面", "同一问题的两种视觉表达")
    add_text(s, "二维热力图", 1.0, 1.15, 2.0, 0.25, 12, True, BLUE)
    add_image(s, "05_country_heatmap.png", 0.55, 1.55, 5.75, 2.8)
    add_text(s, "3D 时序曲面", 7.2, 1.15, 2.3, 0.25, 12, True, BLUE)
    add_image(s, "20_3D_主要国家CO2时序曲面.png", 6.95, 1.45, 5.35, 3.15)
    connector(s, 6.25, 2.95, 6.9, 2.95, TEAL)
    add_card(s, 1.2, 5.45, 10.6, 0.65, body="热力图适合快速比较国家与年份；3D 曲面强调连续变化和峰值；二者结合增强时间模式表达。", fill=WHITE, accent=TEAL)
    add_page(s, 10)

    # 11
    s = base_slide(prs); add_bg(s, "11_空间分布视角.png"); add_title(s, "空间分布视角", "把国家差异放回全球空间")
    add_image(s, "07_各国人均CO2排放空间分布.png", 0.55, 1.25, 6.25, 4.0)
    add_image(s, "08_各国人均GDP空间分布.png", 7.1, 1.25, 4.7, 2.05)
    add_image(s, "22_3D_全球人均CO2空间分布.png", 7.1, 3.75, 3.6, 2.45)
    add_card(s, 1.15, 5.75, 10.8, 0.55, body="空间差异是理解全球排放格局的重要维度。", fill=WHITE, accent=TEAL)
    add_page(s, 11)

    # 12
    s = base_slide(prs); add_bg(s, "12_三维多变量视角.png"); add_title(s, "三维多变量视角", "把 GDP、CO2、人口与时间放进同一空间")
    add_image(s, "19_3D_GDP_CO2_人口散点图.png", 0.55, 1.25, 5.75, 4.3)
    add_image(s, "23_3D_代表国家GDP与CO2轨迹.png", 6.75, 1.25, 4.0, 2.15)
    add_image(s, "24_3D_2022年GDP_CO2_人口气泡图.png", 6.75, 3.9, 4.0, 2.15)
    bullet_card(s, 10.95, 1.55, 1.95, 3.1, "坐标含义", ["X：人均 GDP", "Y：人均 CO2", "Z：人口或年份"], TEAL)
    add_page(s, 12)

    # 13
    s = base_slide(prs); add_title(s, "方法体系与可复现性", "图表选择服务于分析问题")
    add_image(s, "17_CO2排放数据可视化分析流程.png", 0.6, 1.25, 8.0, 2.0)
    add_image(s, "18_分析问题与可视化方法对应关系.png", 0.6, 3.65, 8.0, 2.35)
    bullet_card(s, 9.0, 1.25, 3.5, 1.2, "图表选择", ["服务于分析问题"], BLUE)
    bullet_card(s, 9.0, 2.75, 3.5, 1.2, "视觉编码", ["服务于变量表达"], TEAL)
    bullet_card(s, 9.0, 4.25, 3.5, 1.2, "复现流程", ["保证结果可靠"], ORANGE)
    add_text(s, "src/run_all.py → figures → report docx", 9.05, 5.8, 3.45, 0.3, 10, False, GRAY, "Times New Roman")
    add_page(s, 13)

    # 14
    s = base_slide(prs); add_bg(s, "14_结论与展望.png"); add_title(s, "主要结论与展望", "从数据到图表，再到解释")
    bullet_card(s, 0.75, 1.35, 5.55, 4.5, "主要结论", ["人均 GDP 与人均 CO2 排放存在中等偏强正相关", "国家和地区差异明显", "人口规模不能直接解释人均排放", "3D 图补充多变量表达"], BLUE)
    bullet_card(s, 7.0, 1.35, 5.25, 4.5, "不足与展望", ["宏观指标解释能力有限", "可加入能源结构和产业结构变量", "可制作交互式地图和动态仪表板"], TEAL)
    add_card(s, 2.1, 6.15, 9.2, 0.45, body="从数据到图表，再到解释，是本项目的核心路径。", fill=RGBColor(255,247,237), accent=ORANGE)
    add_page(s, 14)

    # 15
    s = base_slide(prs); add_bg(s, "15_参考文献与致谢.png"); add_title(s, "参考文献与致谢", "数据、图片与工具来源")
    refs = [
        "[1] Our World in Data. CO2 emissions vs GDP dataset.",
        "[2] Our World in Data. Metadata for CO2 emissions vs GDP.",
        "[3] NASA Earth City Lights.",
        "[4] NASA Global Atmospheric Carbon Dioxide.",
        "[5] Hunter J D. Matplotlib.",
        "[6] Waskom M L. seaborn; pandas development team.",
    ]
    add_card(s, 0.8, 1.35, 7.4, 3.65, "主要参考来源", "\n".join(refs), fill=WHITE, accent=BLUE)
    add_text(s, "感谢聆听", 4.1, 5.55, 4.8, 0.55, 30, True, BLUE, align=PP_ALIGN.CENTER)
    add_text(s, "欢迎批评指正", 5.1, 6.18, 2.8, 0.28, 14, False, GRAY, align=PP_ALIGN.CENTER)
    add_page(s, 15)

    OUT.parent.mkdir(parents=True, exist_ok=True)
    prs.save(OUT)
    print(f"saved: {OUT}")


if __name__ == "__main__":
    make_ppt()
