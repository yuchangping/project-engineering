from __future__ import annotations

import argparse
from datetime import datetime

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.shared import Pt

from project_config import PROGRESS_DOCX, ensure_directories


STAGES = [
    ("准备", "项目脚本、依赖清单、进度 Word 文档准备"),
    ("阶段0", "项目初始化检查"),
    ("阶段1", "Python 环境与依赖验证"),
    ("阶段2", "数据下载与原始数据检查"),
    ("阶段3", "数据清洗与标准化"),
    ("阶段4", "探索性分析与汇总表输出"),
    ("阶段5", "核心单图绘制"),
    ("阶段6", "综合图与最终图表筛选"),
    ("阶段7", "报告材料检查"),
    ("阶段8", "最终复现测试"),
]


def _set_font(run) -> None:
    run.font.name = "Microsoft YaHei"
    run.font.size = Pt(10)


def create_or_update(completed_stage: str | None, note: str) -> None:
    ensure_directories()
    completed_index = -1
    if completed_stage:
        keys = [key for key, _ in STAGES]
        completed_index = keys.index(completed_stage)

    doc = Document()
    title = doc.add_heading("数据可视化大作业阶段执行进度记录", level=1)
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER

    p = doc.add_paragraph()
    run = p.add_run(f"最后更新：{datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    _set_font(run)

    if note:
        p = doc.add_paragraph()
        run = p.add_run(f"本次记录：{note}")
        _set_font(run)

    table = doc.add_table(rows=1, cols=4)
    table.style = "Table Grid"
    headers = ["阶段", "工作内容", "状态", "验收记录"]
    for idx, text in enumerate(headers):
        table.rows[0].cells[idx].text = text

    for idx, (stage, desc) in enumerate(STAGES):
        row = table.add_row().cells
        row[0].text = stage
        row[1].text = desc
        if idx <= completed_index:
            row[2].text = "已完成"
            row[3].text = "通过"
        else:
            row[2].text = "未开始"
            row[3].text = ""

    doc.add_paragraph("说明：每完成一个阶段后重新生成本文件，已完成阶段在状态列中标记为“已完成”。")
    doc.save(PROGRESS_DOCX)
    print(f"progress updated: {PROGRESS_DOCX}")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--stage", default=None, help="准备、阶段0 ... 阶段8")
    parser.add_argument("--note", default="")
    args = parser.parse_args()
    create_or_update(args.stage, args.note)


if __name__ == "__main__":
    main()
