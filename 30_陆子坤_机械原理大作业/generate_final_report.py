from pathlib import Path

from docx import Document
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


BASE = Path(".")
TEMPLATE = next(p for p in BASE.glob("*.docx") if "2026" in p.name)
OUT = BASE / "final_report_mechanical_lifting_clothes_rack.docx"
IMG = BASE / "output" / "imagegen"


def set_run_font(run, size=12, bold=False, east="宋体", west="Times New Roman"):
    run.font.name = west
    run._element.rPr.rFonts.set(qn("w:eastAsia"), east)
    run.font.size = Pt(size)
    run.bold = bold


def set_cell_borders(cell):
    tc_pr = cell._tc.get_or_add_tcPr()
    borders = tc_pr.first_child_found_in("w:tcBorders")
    if borders is None:
        borders = OxmlElement("w:tcBorders")
        tc_pr.append(borders)
    for edge in ("top", "left", "bottom", "right", "insideH", "insideV"):
        tag = "w:{}".format(edge)
        element = borders.find(qn(tag))
        if element is None:
            element = OxmlElement(tag)
            borders.append(element)
        element.set(qn("w:val"), "single")
        element.set(qn("w:sz"), "6")
        element.set(qn("w:space"), "0")
        element.set(qn("w:color"), "000000")


doc = Document(str(TEMPLATE))
sec = doc.sections[0]
sec.page_width = Cm(21.0)
sec.page_height = Cm(29.7)
sec.top_margin = Cm(2.54)
sec.bottom_margin = Cm(2.54)
sec.left_margin = Cm(3.17)
sec.right_margin = Cm(3.17)
sec.header_distance = Cm(1.5)
sec.footer_distance = Cm(1.75)

body = doc._body._element
sect_pr = body.sectPr
for child in list(body):
    if child is not sect_pr:
        body.remove(child)
if sect_pr is not None and sect_pr.getparent() is None:
    body.append(sect_pr)

styles = doc.styles
styles["Normal"].font.name = "Times New Roman"
styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")
styles["Normal"].font.size = Pt(12)


def para(text="", size=12, bold=False, align=None, first=True, before=0, after=0):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(before)
    p.paragraph_format.space_after = Pt(after)
    p.paragraph_format.line_spacing = 1.5
    if first:
        p.paragraph_format.first_line_indent = Cm(0.74)
    if align is not None:
        p.alignment = align
    r = p.add_run(text)
    set_run_font(r, size=size, bold=bold)
    return p


def heading1(text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(12)
    p.paragraph_format.space_after = Pt(6)
    p.alignment = WD_ALIGN_PARAGRAPH.LEFT
    r = p.add_run(text)
    set_run_font(r, size=16, bold=True)


def heading2(text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(8)
    p.paragraph_format.space_after = Pt(4)
    r = p.add_run(text)
    set_run_font(r, size=14, bold=True)


def heading3(text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(6)
    p.paragraph_format.space_after = Pt(3)
    r = p.add_run(text)
    set_run_font(r, size=12, bold=True)


def add_table(title, headers, rows):
    cap = doc.add_paragraph()
    cap.alignment = WD_ALIGN_PARAGRAPH.CENTER
    cap.paragraph_format.space_before = Pt(6)
    cap.paragraph_format.space_after = Pt(3)
    r = cap.add_run(title)
    set_run_font(r, size=10.5, bold=True)
    table = doc.add_table(rows=1, cols=len(headers))
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    for i, h in enumerate(headers):
        table.rows[0].cells[i].text = h
    for row in rows:
        cells = table.add_row().cells
        for i, val in enumerate(row):
            cells[i].text = str(val)
    for ri, row in enumerate(table.rows):
        for cell in row.cells:
            set_cell_borders(cell)
            cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
            for p in cell.paragraphs:
                p.alignment = WD_ALIGN_PARAGRAPH.CENTER if len(p.text) < 18 else WD_ALIGN_PARAGRAPH.LEFT
                for run in p.runs:
                    set_run_font(run, size=10.5, bold=(ri == 0))


def add_fig(path, caption, width_cm=14.5):
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p.paragraph_format.space_before = Pt(6)
    p.paragraph_format.space_after = Pt(2)
    p.add_run().add_picture(str(path), width=Cm(width_cm))
    cp = doc.add_paragraph()
    cp.alignment = WD_ALIGN_PARAGRAPH.CENTER
    cp.paragraph_format.space_after = Pt(6)
    r = cp.add_run(caption)
    set_run_font(r, size=10.5)


# Cover
for _ in range(3):
    doc.add_paragraph("")
p = doc.add_paragraph()
p.paragraph_format.left_indent = Cm(2.27)
p.paragraph_format.line_spacing = Pt(30.35)
p.paragraph_format.space_before = Pt(14.5)
r = p.add_run("Hefei\nUniversity\nof\nTechnology")
set_run_font(r, size=21.5, bold=True, east="Times New Roman", west="Times New Roman")
for _ in range(2):
    doc.add_paragraph("")
p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("《机械原理大作业》")
set_run_font(r, size=28, east="宋体", west="宋体")
for _ in range(4):
    doc.add_paragraph("")
for key, value in [
    ("作业题目：", "机械式升降晾衣架传动与锁止机构方案设计"),
    ("学生学号：", "待填写"),
    ("学生姓名：", "陆子坤、学生B、学生C"),
    ("专业班级：", "待填写"),
    ("完成时间：", "2026年5月"),
]:
    p = doc.add_paragraph()
    p.paragraph_format.left_indent = Cm(1.74)
    p.paragraph_format.space_before = Pt(8)
    r = p.add_run(key + "  " + value)
    set_run_font(r, size=15.5)
doc.add_page_break()

heading1("背景和国内外研究现状")
heading2("1.1 选题背景与意义")
for text in [
    "随着城市居住空间不断压缩，家庭阳台通常同时承担采光、通风、收纳和晾晒等多种功能。传统固定式晾衣杆高度不可调，使用者在悬挂和收取衣物时需要举高手臂，操作不够方便，也不利于老人或身高较低的使用者。升降晾衣架能够在低位完成挂衣操作，再将晾杆升至高位晾晒，因而可以提高阳台空间利用率和使用舒适性。",
    "目前市场上常见的晾衣架包括手摇式、电动式、剪叉导向式以及带锁止防坠结构的多种方案。电动晾衣架功能较多，但成本较高，维护复杂，并且依赖电源和控制系统。机械式升降晾衣架以人力作为输入，通过手摇器、卷绳轮、滑轮组和锁止机构实现晾杆升降，结构相对简单，成本较低，维护方便，适合机械原理课程中的机构分析与方案设计。",
    "本课题选择机械式升降晾衣架作为设计对象，主要原因是该装置同时包含转动输入、减速增矩、钢丝绳传动、滑轮组换向、省力提升、锁止防坠和导向承载等典型机械问题。通过对该装置进行方案设计，可以把机械原理课程中的蜗杆蜗轮机构、滑轮机构、棘轮机构和连杆导向机构综合应用到一个完整产品中。",
]:
    para(text)

heading2("1.2 国内外现有方案分析")
existing = [
    ("方案一：手摇式滑轮升降晾衣架", "fig4_existing_hand_crank.png", "图 1 手摇式滑轮升降晾衣架示意图", "该类方案通常由手摇器、转角器、钢丝绳、顶座滑轮和晾杆组成。操作者转动手摇柄，手摇器内部卷绳轮收放钢丝绳，钢丝绳经顶部滑轮改变方向后带动晾杆升降。其优点是结构成熟、成本较低、安装方便，不需要电源；不足是钢丝绳长时间使用后可能磨损或松弛，晾杆左右同步性取决于绕绳和安装精度。该方案对本设计的启示是可以采用“手摇器+卷绳轮+滑轮组”的基本传动路线。"),
    ("方案二：电动升降晾衣架", "fig5_existing_electric.png", "图 2 电动升降晾衣架示意图", "电动升降晾衣架通常由主机、电机、减速机构、卷绳轮、钢丝绳、顶座和晾杆组成。电机通过减速机构驱动卷绳轮，实现晾杆自动升降。其优点是操作省力，容易增加照明、烘干等附加功能；不足是成本较高，结构复杂，发生停电或电控故障时维护难度较大。该方案对本设计的启示是可以借鉴其左右同步和多点吊挂结构，但本课题应保留纯机械手摇输入，避免偏离机械原理大作业要求。"),
    ("方案三：剪叉式升降机构", "fig6_existing_scissor.png", "图 3 剪叉式升降机构示意图", "剪叉式升降机构通过交叉连杆的相对转动实现平台或晾杆的上下平移。其优点是导向稳定，能够较好地保持升降过程中的平行状态，减少晃动；不足是结构件数量较多，占用一定侧向空间，铰接点较多时制造和维护要求较高。该方案对本设计的启示是可以在晾杆两侧布置简化导向杆或剪叉导向结构，提高晾杆升降稳定性。"),
    ("方案四：蜗杆蜗轮手摇升降器", "fig7_existing_worm.png", "图 4 蜗杆蜗轮手摇升降器示意图", "蜗杆蜗轮手摇升降器利用蜗杆带动蜗轮转动，实现减速增矩。由于普通蜗杆蜗轮传动在一定条件下具有自锁特性，载荷不易反向驱动蜗杆，因此常用于需要停留定位的升降机构。其优点是锁止可靠、结构紧凑；不足是传动效率较低，长期工作需要注意润滑和磨损。该方案对本设计的启示是将蜗杆蜗轮作为主要锁止和减速机构，使晾杆停止手摇后能够保持在当前位置。"),
    ("方案五：棘轮棘爪防坠机构", "fig8_existing_ratchet.png", "图 5 棘轮棘爪防坠机构示意图", "棘轮棘爪机构是一种典型的单向间歇和防反转机构。棘爪卡入棘轮齿槽后，可以阻止棘轮向危险方向反转，因此适合用于卷绳轮或传动轴的辅助防坠。其优点是结构直观，锁止位置明确，安全性较好；不足是可能产生冲击和噪声，并且需要设置释放或换向方式。该方案对本设计的启示是可将棘轮棘爪作为蜗杆蜗轮自锁之外的辅助安全机构。"),
]
for title, filename, caption, text in existing:
    heading3(title)
    para(text)
    add_fig(IMG / filename, caption, width_cm=13.5)

add_table(
    "表 1 现有升降晾衣架及类似机构方案对比",
    ["序号", "方案名称", "主要机构", "优点", "不足", "可借鉴点"],
    [
        ["1", "手摇式滑轮升降晾衣架", "手摇器、卷绳轮、滑轮组", "结构成熟、成本低", "钢丝绳易磨损，同步性受安装影响", "总体传动路线"],
        ["2", "电动升降晾衣架", "电机、减速器、卷绳轮", "操作省力、功能丰富", "依赖电源和电控，成本高", "多点吊挂和同步升降"],
        ["3", "剪叉式升降机构", "剪叉连杆、滑轨", "导向稳定", "结构较复杂，占空间", "晾杆导向承载"],
        ["4", "蜗杆蜗轮升降器", "蜗杆、蜗轮、卷绳轮", "减速增矩，可自锁", "效率低，需要润滑", "主要锁止机构"],
        ["5", "棘轮棘爪防坠机构", "棘轮、棘爪", "防反转直观可靠", "有冲击和噪声", "辅助防坠机构"],
    ],
)

heading2("1.3 现有方案不足与本文设计思路")
for text in [
    "通过上述方案分析可以看出，现有升降晾衣架基本能够实现晾杆升降功能，但仍存在若干共性问题：一是单纯依靠钢丝绳和滑轮的方案对锁止和防坠要求较高；二是电动方案虽然操作省力，但电控系统增加了成本和故障点；三是部分导向机构稳定性较好，但结构复杂度较高。",
    "针对以上不足，本文拟设计一种以手摇输入为动力源的机械式升降晾衣架。该方案采用蜗杆蜗轮进行减速和自锁，采用卷绳轮和滑轮组实现钢丝绳收放与方向改变，采用棘轮棘爪或限位块作为辅助防坠结构，并通过导向杆或简化剪叉结构提高晾杆升降稳定性。该设计突出纯机械传动与安全锁止，符合机械原理课程大作业的要求。",
]:
    para(text)

heading1("本课题的初步方案")
heading2("2.1 机构的方案图")
para("本文设计的机械式升降晾衣架主要由手摇输入部分、升降传动部分、锁止防坠部分和导向承载部分组成。其总体结构如图 6 所示，升降传动系统路线如图 7 所示，锁止与防坠机构局部结构如图 8 所示。")
add_fig(IMG / "fig1_overall.png", "图 6 机械式升降晾衣架总体结构示意图")
add_fig(IMG / "fig2_transmission.png", "图 7 升降传动系统路线图")
add_fig(IMG / "fig3_locking.png", "图 8 锁止与防坠机构局部示意图")
add_table(
    "表 2 机构主要构件及功能",
    ["编号", "构件名称", "功能"],
    [
        ["1", "手摇柄", "输入操作者的人力转动"],
        ["2", "蜗杆", "与蜗轮啮合，实现减速并提供自锁条件"],
        ["3", "蜗轮", "输出低速大转矩，带动卷绳轮"],
        ["4", "卷绳轮", "收放钢丝绳，将转动转化为绳索位移"],
        ["5", "钢丝绳", "传递拉力，带动吊架和晾杆升降"],
        ["6", "定滑轮", "改变钢丝绳运动方向"],
        ["7", "动滑轮", "降低提升阻力，提高省力效果"],
        ["8", "吊架", "连接钢丝绳和晾杆"],
        ["9", "晾杆", "承载衣物"],
        ["10", "导向杆", "限制晾杆摆动，保证平稳升降"],
        ["11", "棘轮", "与传动轴或卷绳轮连接，防止反向转动"],
        ["12", "棘爪", "卡住棘轮齿，形成辅助防坠"],
        ["13", "限位块", "限制最高和最低位置"],
        ["14", "顶部安装座", "固定滑轮和导向构件"],
    ],
)

heading2("2.2 机构的执行方式")
for text in [
    "本方案采用手摇输入、蜗杆蜗轮减速自锁、卷绳轮收放钢丝绳、滑轮组传递拉力和导向杆稳定升降的执行方式。初始状态下，晾杆位于较低位置，操作者可以方便地悬挂衣物。此时钢丝绳处于适当张紧状态，吊架与晾杆由两侧导向杆限制，避免产生过大的横向摆动。",
    "当需要升高晾杆时，操作者顺时针转动手摇柄。手摇柄带动蜗杆旋转，蜗杆与蜗轮啮合后实现减速增矩，并带动与蜗轮同轴的卷绳轮转动。卷绳轮收紧钢丝绳，钢丝绳经过定滑轮和动滑轮组后对吊架产生向上的拉力，吊架进一步带动晾杆上升。滑轮组既能改变钢丝绳运动方向，也能在一定程度上降低操作阻力。",
    "当操作者停止转动手摇柄时，晾杆和衣物的重力会通过钢丝绳使卷绳轮产生反向转动趋势。由于蜗杆蜗轮传动具有自锁作用，载荷难以反向驱动蜗杆，因此卷绳轮不会自行反转，晾杆能够停留在当前位置。为提高安全性，本方案在卷绳轮或传动轴处增加棘轮棘爪结构。当卷绳轮出现反转趋势时，棘爪卡入棘轮齿槽，形成辅助防坠。",
    "当需要降低晾杆时，操作者反向转动手摇柄，蜗杆带动蜗轮和卷绳轮反向转动，钢丝绳逐渐放出，晾杆在自身重力和衣物重量作用下缓慢下降。下降过程中，导向杆限制晾杆左右摆动，使两根晾杆保持相对平稳。晾杆到达最低位置或最高位置时，限位块阻止其继续运动，避免钢丝绳过度放松、脱槽或过卷。",
]:
    para(text)

heading1("方案的特色、创新点")
for text in [
    "第一，采用纯机械升降与锁止一体化方案。本设计以手摇柄作为输入，不依赖电机和控制系统，通过蜗杆蜗轮、卷绳轮和滑轮组完成运动传递，结构清晰，便于制造和维护。",
    "第二，采用蜗杆蜗轮自锁与棘轮棘爪辅助防坠的双重安全思路。蜗杆蜗轮作为主要锁止机构，使晾杆停止后能够保持位置；棘轮棘爪作为辅助防坠机构，在卷绳轮出现反转趋势时提供额外保护。",
    "第三，采用滑轮组实现省力传动和运动方向转换。钢丝绳经定滑轮和动滑轮组后连接吊架，可以把手摇器的收绳运动转化为晾杆的上下升降，同时降低操作者所需输入力。",
    "第四，采用导向承载结构提高晾杆稳定性。晾杆通过吊架与钢丝绳连接，并在两侧设置导向杆或简化剪叉导向结构，可减少升降过程中的摆动和倾斜，提高使用稳定性。",
    "第五，采用三子系统模块化设计。整个装置分为升降传动系统、锁止与防坠系统、导向承载与晾杆系统，便于三名成员分别开展机械设计，也便于后续分析、检查和维护。",
]:
    para(text)

heading1("成员分工")
para("本组共 3 名成员，设计复杂度和工作量按三个机械子系统进行分配，所有成员均承担机械相关设计内容。")
add_table(
    "表 3 成员分工",
    ["成员", "负责机械子系统", "具体工作"],
    [
        ["陆子坤", "升降传动系统", "负责手摇器、卷绳轮、滑轮组和钢丝绳路线设计；绘制升降传动路线图；分析输入输出运动关系。"],
        ["学生B", "锁止与防坠系统", "负责蜗杆蜗轮自锁、棘轮棘爪和限位结构设计；分析锁止原理和安全性；绘制锁止局部图。"],
        ["学生C", "导向承载与晾杆系统", "负责晾杆、吊架、导向杆或剪叉架设计；分析承载和稳定性；绘制总体结构图。"],
    ],
)

heading1("参考文献")
for ref in [
    "[1] 孙桓, 陈作模, 葛文杰. 机械原理[M]. 北京: 高等教育出版社, 2013.",
    "[2] 杨国昌. 机械式升降晾衣架[P]. 中国专利: CN1055779A, 1991-10-30.",
    "[3] 杨勇, 朱思源. 摆出式晾衣架升降滑轮装置[P]. 中国专利: CN102864618B, 2014-11-05.",
    "[4] 尹伟. 升降式晾衣架[P]. 中国专利: CN201027262Y, 2008-02-27.",
    "[5] 中国专利文献. 一种升降式晾衣架[P]. 中国专利: CN103835104A, 2014-06-04.",
    "[6] 中国专利文献. 一种晾衣架升降装置[P]. 中国专利: CN204138966U, 2015-02-04.",
    "[7] 中国专利文献. 电动遥控升降晾衣架[P]. 中国专利: CN201459467U, 2010-05-12.",
    "[8] 好太太智能晾衣机. 手摇升降系列说明书[EB/OL]. 2025.",
]:
    p = doc.add_paragraph()
    p.paragraph_format.first_line_indent = Cm(0)
    p.paragraph_format.line_spacing = 1.5
    r = p.add_run(ref)
    set_run_font(r, size=12)

for p in doc.paragraphs:
    for run in p.runs:
        if run.text:
            run.font.name = "Times New Roman"
            run._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")

doc.save(str(OUT))
print(OUT.resolve())
