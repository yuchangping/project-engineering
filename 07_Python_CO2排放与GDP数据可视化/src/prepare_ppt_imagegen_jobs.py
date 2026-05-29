from __future__ import annotations

import json
from pathlib import Path


ROOT = Path.cwd()
PPT_DIR = ROOT / "docs"
OUT_DIR = PPT_DIR / "GPTImage2生成PPT页面"
JOB_FILE = PPT_DIR / "gptimage2_ppt_pages.jsonl"
COMMAND_FILE = PPT_DIR / "运行GPTImage2生成命令.md"

GLOBAL = (
    "16:9 presentation slide, 1920x1080, modern academic data-journalism style. "
    "Use white or very light gray background with real visual context, deep blue #1D3557, teal #2A9D8F, "
    "orange #E76F51, light blue #D8ECF8, light gray #F3F4F6. "
    "Professional university data visualization defense deck. Not empty, not generic AI template. "
    "Every slide must have a strong visual subject, readable hierarchy, data cards, labels, and page number."
)

PROMPTS = [
    (
        "01_封面.png",
        "第1页封面。使用 NASA Earth City Lights 夜间地球灯光作为视觉灵感的全宽背景，叠加深蓝半透明蒙版。左侧放大标题“全球 CO2 排放、经济发展与人口规模关系可视化分析”，副标题“数据可视化实验报告”。底部放“张景涵｜201011211058｜计算机科学与技术｜2012级”。右侧保留地球夜间灯光、数据流线、散点轨迹、坐标网格。底部工具标签：Python、pandas、matplotlib、seaborn、3D visualization。页码 01/15。",
    ),
    (
        "02_背景现状.png",
        "第2页背景/现状。右侧使用工业烟囱、工厂排放照片风格作为视觉主体，加浅灰或深蓝蒙版。左侧四条信息：全球气候变化使 CO2 排放成为重要议题；工业生产、能源消费与交通运输持续影响排放；总量指标容易受到人口规模影响；人均指标更适合比较国家排放强度。中部加入“总排放量 vs 人均排放”对比图形，右侧照片上加标签：工业排放、能源消费、城市化。底部强调“单一指标难以解释全球排放差异”。页码 02/15。",
    ),
    (
        "03_研究意义.png",
        "第3页研究意义。四象限布局，中心写“CO2 × GDP × Population”。四象限：现实意义：理解全球碳排放格局，关注能源转型与可持续发展；分析意义：建立 GDP、人口、排放的多变量解释视角；课程意义：覆盖数据获取、清洗、可视化、结果解释；交付意义：形成报告、PPT、图表和可复现代码。背景使用浅灰世界地图线稿或点阵纹理。页码 03/15。",
    ),
    (
        "04_数据来源字段.png",
        "第4页数据来源与字段。左侧做浏览器网页卡片，展示“Our World in Data - CO2 emissions vs GDP”，数据规模：32858 行，244 个国家或地区实体，年份范围 1—2024，最新综合分析年份 2022。右侧字段表：字段、含义、可视化用途，包含 Entity、Year、Per capita emissions、GDP per capita、Population、World region。底部数据流：CSV → pandas → co2_clean.csv。页码 04/15。",
    ),
    (
        "05_技术路线.png",
        "第5页技术路线。横向流程图 8 个节点：数据下载、原始数据检查、字段标准化、缺失值处理、探索性分析、二维图表、3D 图表、报告交付。每个节点下加输出物标签：raw csv、metadata、clean csv、summary tables、2D figures、3D figures、report docx、delivery zip。底部工具条：Python、pandas、matplotlib、seaborn、mplot3d、python-docx。右上角标签“可复现流程”。页码 05/15。",
    ),
    (
        "06_长期趋势分析.png",
        "第6页长期趋势分析。左侧大图区域模拟真实折线图版式，标题“主要国家人均 CO2 排放变化趋势”，保留坐标轴、图例和多国折线，但不要编造具体数值；右侧关键结论卡片四条：国家间排放轨迹差异明显；发达国家多呈高位后回落；发展中经济体仍处于阶段性上升；1990—2022 对比揭示变化方向。右下角放斜率图缩略区域。页码 06/15。",
    ),
    (
        "07_GDP与排放关系.png",
        "第7页 GDP 与人均排放关系。左侧为散点气泡图风格主图，横轴人均 GDP，纵轴人均 CO2 排放，颜色表示世界区域，气泡表示人口规模。右侧读图方式卡片列出横轴、纵轴、颜色、气泡含义。右侧中部放大数字“r = 0.605”，标注“中等偏强正相关”。右下角放相关性热力图缩略图。页码 07/15。",
    ),
    (
        "08_地区经济分组差异.png",
        "第8页地区与经济分组差异。左右双图布局：左侧地区人均 CO2 排放箱线/散点分布图，右侧 GDP 分组箱线图。图上方分别标注“地区分布视角”“经济分组视角”。底部三条结论：地区中位数差异明显；地区内部离散程度较大；GDP 分组越高，人均排放整体越高。页码 08/15。",
    ),
    (
        "09_排名与人口规模.png",
        "第9页排名与人口规模。左侧横向条形排名图，主题“人口超过 500 万国家的人均 CO2 排放排名”。右侧上下两个小图：人口规模分组柱状图、主要国家 CO2 与人口气泡对比图。结论卡片：排名图识别高人均排放国家；人口规模不是人均排放的直接解释变量；气泡图展示人口和排放的错位关系。页码 09/15。",
    ),
    (
        "10_二维矩阵与三维曲面.png",
        "第10页二维矩阵与三维曲面。左右对比布局：左侧热力图，标注“二维热力图”；右侧 3D 曲面图，标注“3D 时序曲面”。中间细箭头说明“同一问题的两种视觉表达”。底部三条结论：热力图适合快速比较国家与年份；3D 曲面强调连续变化和峰值；二者结合增强时间模式表达。页码 10/15。",
    ),
    (
        "11_空间分布视角.png",
        "第11页空间分布视角。背景使用 NASA Earth City Lights 夜间地球灯光灵感图，透明度降低并加白色蒙版。前景三图主次布局：左侧大图为各国人均 CO2 空间分布，右上为人均 GDP 空间分布，右下为 3D 全球人均 CO2 空间分布。底部结论“空间差异是理解全球排放格局的重要维度”。页码 11/15。",
    ),
    (
        "12_三维多变量视角.png",
        "第12页三维多变量视角。背景使用 NASA 全球 CO2 地球可视化风格做低透明度背景。前景左侧大图为 3D GDP-CO2-人口散点图，右侧上下为 3D 经济发展与排放轨迹、2022 年 3D 气泡图。左下角说明卡片：X 轴人均 GDP，Y 轴人均 CO2，Z 轴人口或年份。底部结论“3D 图增强多变量关系表达，但必须明确坐标含义”。页码 12/15。",
    ),
    (
        "13_方法体系与可复现性.png",
        "第13页方法体系与可复现性。上方横向流程图：数据下载→清洗→探索→二维图→3D图→报告。下方方法矩阵：分析问题、数据字段、图表类型、表达目的。右侧三张方法总结卡片：图表选择服务于分析问题；视觉编码服务于变量表达；复现流程保证结果可靠。底部代码路径：src/run_all.py → figures → report docx。页码 13/15。",
    ),
    (
        "14_结论与展望.png",
        "第14页主要结论与展望。右侧使用风电光伏清洁能源照片风格作为弱背景。左侧主要结论四条：人均 GDP 与人均 CO2 排放存在中等偏强正相关；国家和地区差异明显；人口规模不能直接解释人均排放；3D 图补充多变量表达。右侧不足与展望三条：宏观指标解释能力有限；可加入能源结构和产业结构变量；可制作交互式地图和动态仪表板。底部总结“从数据到图表，再到解释，是本项目的核心路径”。页码 14/15。",
    ),
    (
        "15_参考文献与致谢.png",
        "第15页参考文献与致谢。上半部分列出 6 条参考来源：Our World in Data CO2 emissions vs GDP 数据集；NASA Earth City Lights；NASA Global Atmospheric Carbon Dioxide；Matplotlib；seaborn；pandas。右侧放夜间地球或 CO2 地球缩略图作为视觉收尾。下半部分居中大字“感谢聆听”，小字“欢迎批评指正”。页码 15/15。",
    ),
]


def main() -> None:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    with JOB_FILE.open("w", encoding="utf-8") as f:
        for filename, prompt in PROMPTS:
            full_prompt = f"{GLOBAL}\n\n{prompt}\n\nConstraints: no watermark, no fake logos, no cartoon style, no clutter. Keep Chinese text legible and professional."
            f.write(
                json.dumps(
                    {
                        "prompt": full_prompt,
                        "use_case": "productivity-visual",
                        "size": "2048x1152",
                        "quality": "high",
                        "out": str(OUT_DIR / filename),
                    },
                    ensure_ascii=False,
                )
                + "\n"
            )

    command = f"""# 运行 GPT Image 2 生成 PPT 页面

当前环境需要先设置 `OPENAI_API_KEY`。设置后在项目根目录运行：

```powershell
$env:OPENAI_API_KEY="你的 API Key"
python "C:\\Users\\Lenovo\\.codex\\skills\\.system\\imagegen\\scripts\\image_gen.py" generate-batch `
  --input ".\\docs\\gptimage2_ppt_pages.jsonl" `
  --out-dir ".\\docs\\GPTImage2生成PPT页面" `
  --concurrency 3 `
  --force
```

输出目录：

```text
docs/GPTImage2生成PPT页面/
```

说明：本机当前未检测到 `OPENAI_API_KEY`，所以我已先生成批量任务文件，补充 Key 后可直接运行上面的命令。
"""
    COMMAND_FILE.write_text(command, encoding="utf-8")
    print(f"jobs: {JOB_FILE}")
    print(f"commands: {COMMAND_FILE}")
    print(f"out dir: {OUT_DIR}")


if __name__ == "__main__":
    main()
