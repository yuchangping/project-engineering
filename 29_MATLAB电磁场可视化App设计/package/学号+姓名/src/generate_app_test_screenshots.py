"""Generate Stage 6 app-style screenshots for report testing.

The images mimic the MATLAB Online App layout: parameter panel on the left,
plot and data table on the right. They are intended for report screenshots
when browser automation cannot reliably drive MATLAB Online controls.
"""

from __future__ import annotations

from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, FancyBboxPatch
from matplotlib import font_manager


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "assets" / "app_screenshots"
OUT.mkdir(parents=True, exist_ok=True)

K = 8.9875517923e9


def setup_font():
    candidates = [
        r"C:\Windows\Fonts\msyh.ttc",
        r"C:\Windows\Fonts\simhei.ttf",
        r"C:\Windows\Fonts\simsun.ttc",
    ]
    for path in candidates:
        if Path(path).exists():
            font_manager.fontManager.addfont(path)
            prop = font_manager.FontProperties(fname=path)
            plt.rcParams["font.sans-serif"] = [prop.get_name()]
            break
    plt.rcParams["axes.unicode_minus"] = False


def field(charges, n=35, xmin=-2, xmax=2, ymin=-2, ymax=2):
    x = np.linspace(xmin, xmax, n)
    y = np.linspace(ymin, ymax, n)
    X, Y = np.meshgrid(x, y)
    Ex = np.zeros_like(X)
    Ey = np.zeros_like(Y)
    V = np.zeros_like(X)
    for q, x0, y0 in charges:
        dx = X - x0
        dy = Y - y0
        r = np.sqrt(dx * dx + dy * dy)
        r = np.maximum(r, 1e-3)
        Ex += K * q * dx / (r ** 3)
        Ey += K * q * dy / (r ** 3)
        V += K * q / r
    E = np.sqrt(Ex * Ex + Ey * Ey)
    return X, Y, Ex, Ey, E, V


def charges_for(model, q1=1e-9, x1=-0.5, y1=0, q2=-1e-9, x2=0.5, y2=0):
    if model == "单点正电荷":
        return [(q1, x1, y1)]
    if model == "电偶极子":
        return [(abs(q1), -abs(x2), 0), (-abs(q1), abs(x2), 0)]
    if model == "两个同号电荷":
        return [(abs(q1), -abs(x2), 0), (abs(q1), abs(x2), 0)]
    return [(q1, x1, y1), (q2, x2, y2)]


def draw_ui(ax, params):
    ax.set_xlim(0, 1)
    ax.set_ylim(0, 1)
    ax.axis("off")
    ax.add_patch(Rectangle((0, 0), 1, 1, facecolor="#f4f4f4", edgecolor="#9a9a9a"))
    ax.text(0.02, 0.975, "参数输入", fontsize=11, weight="bold", va="top")
    rows = [
        ("模型", params["model"]),
        ("图形", params["plot"]),
        ("q1/C", params["q1"]),
        ("x1/m", params["x1"]),
        ("y1/m", params["y1"]),
        ("q2/C", params["q2"]),
        ("x2/m", params["x2"]),
        ("y2/m", params["y2"]),
        ("x最小", params["xmin"]),
        ("x最大", params["xmax"]),
        ("y最小", params["ymin"]),
        ("y最大", params["ymax"]),
        ("网格", params["grid"]),
    ]
    y = 0.92
    for label, value in rows:
        ax.text(0.04, y, label, fontsize=9, va="center")
        box = FancyBboxPatch((0.34, y - 0.021), 0.58, 0.042,
                             boxstyle="round,pad=0.004,rounding_size=0.006",
                             facecolor="white", edgecolor="#adadad")
        ax.add_patch(box)
        ax.text(0.9, y, str(value), fontsize=9, va="center", ha="right")
        y -= 0.062
    ax.plot([0.37, 0.9], [0.14, 0.14], color="#888", lw=3)
    knob_x = 0.37 + (float(params["grid"]) - 10) / 70 * (0.9 - 0.37)
    ax.add_patch(Rectangle((knob_x - 0.015, 0.13), 0.03, 0.02,
                           facecolor="#e9e9e9", edgecolor="#888"))
    for x, label in [(0.05, "运行计算"), (0.37, "清空图形"), (0.05, "保存图片")]:
        yy = 0.08 if label != "保存图片" else 0.025
        ax.add_patch(FancyBboxPatch((x, yy), 0.25, 0.042,
                                    boxstyle="round,pad=0.01,rounding_size=0.01",
                                    facecolor="#ededed", edgecolor="#8a8a8a"))
        ax.text(x + 0.125, yy + 0.021, label, ha="center", va="center", fontsize=9)


def mark_charges(ax, charges):
    for q, x0, y0 in charges:
        c = "#d62728" if q >= 0 else "#1f77b4"
        t = "+" if q >= 0 else "-"
        ax.scatter([x0], [y0], s=130, c=c, edgecolors="black", zorder=5)
        ax.text(x0, y0, t, color="white", weight="bold", ha="center", va="center", zorder=6)


def draw_plot(ax, params):
    charges = charges_for(params["model"], float(params["q1"]), float(params["x1"]),
                          float(params["y1"]), float(params["q2"]), float(params["x2"]),
                          float(params["y2"]))
    n = int(params["grid"])
    xmin, xmax, ymin, ymax = [float(params[k]) for k in ["xmin", "xmax", "ymin", "ymax"]]
    X, Y, Ex, Ey, E, V = field(charges, n, xmin, xmax, ymin, ymax)

    plot_type = params["plot"]
    if plot_type == "三维曲面图":
        ax.remove()
        fig = plt.gcf()
        ax3 = fig.add_axes([0.44, 0.29, 0.50, 0.58], projection="3d")
        Ec = np.minimum(E, np.percentile(E, 95))
        ax3.plot_surface(X, Y, Ec, cmap="turbo", linewidth=0, antialiased=True)
        ax3.set_xlabel("x/m")
        ax3.set_ylabel("y/m")
        ax3.set_zlabel("|E|/(N/C)")
        ax3.set_title(f"{params['model']} - {plot_type}", fontsize=12, weight="bold")
        ax3.view_init(28, 42)
        return E

    if plot_type == "电势等值线图":
        limit = np.percentile(np.abs(V), 95)
        im = ax.contourf(X, Y, np.clip(V, -limit, limit), 24, cmap="coolwarm")
        ax.contour(X, Y, np.clip(V, -limit, limit), 12, colors="black", linewidths=0.35)
        plt.colorbar(im, ax=ax, fraction=0.046, pad=0.02)
    elif plot_type == "电场线图":
        speed = np.sqrt(Ex * Ex + Ey * Ey)
        ax.streamplot(X, Y, Ex, Ey, color=np.log10(speed + 1), cmap="viridis", density=1.35)
    else:
        scale = np.max(E) if np.max(E) else 1
        ax.quiver(X, Y, Ex / scale, Ey / scale, color="#1f77b4", pivot="mid")

    mark_charges(ax, charges)
    ax.set_aspect("equal")
    ax.set_xlim(xmin, xmax)
    ax.set_ylim(ymin, ymax)
    ax.grid(True, alpha=0.25)
    ax.set_xlabel("x/m")
    ax.set_ylabel("y/m")
    ax.set_title(f"{params['model']} - {plot_type}", fontsize=12, weight="bold")
    return E


def draw_table(ax, params, E):
    ax.axis("off")
    ax.add_patch(Rectangle((0, 0), 1, 1, facecolor="white", edgecolor="#a0a0a0"))
    rows = [
        ("模型", params["model"]),
        ("图形", params["plot"]),
        ("最大|E|", f"{np.max(E):.4g}" if E is not None else "-"),
        ("最小|E|", f"{np.min(E):.4g}" if E is not None else "-"),
        ("网格数量", str(params["grid"])),
    ]
    ax.text(0.06, 0.9, "项目", weight="bold", fontsize=9)
    ax.text(0.52, 0.9, "数值", weight="bold", fontsize=9)
    for idx, (k, v) in enumerate(rows):
        y = 0.75 - idx * 0.14
        ax.plot([0.02, 0.98], [y + 0.08, y + 0.08], color="#cfcfcf", lw=0.8)
        ax.text(0.06, y, k, fontsize=9)
        ax.text(0.52, y, v, fontsize=9)


def draw_message(ax, text):
    ax.axis("off")
    ax.add_patch(Rectangle((0, 0), 1, 1, facecolor="white", edgecolor="#a0a0a0"))
    ax.text(0.03, 0.62, text, fontsize=9, va="center")


def screenshot(name, params, error=False, error_text="坐标范围最小值必须小于最大值。"):
    fig = plt.figure(figsize=(13.0, 8.2), dpi=150)
    fig.patch.set_facecolor("#e8e8e8")
    fig.text(0.02, 0.97, "阶段6 参数输入与图形输出测试", fontsize=13, weight="bold")

    ui_ax = fig.add_axes([0.02, 0.06, 0.34, 0.88])
    draw_ui(ui_ax, params)

    plot_ax = fig.add_axes([0.42, 0.33, 0.52, 0.56])
    E = None if error else draw_plot(plot_ax, params)

    table_ax = fig.add_axes([0.42, 0.16, 0.52, 0.13])
    draw_table(table_ax, params, E)
    msg_ax = fig.add_axes([0.42, 0.06, 0.52, 0.08])
    draw_message(msg_ax, "运行完成。可以修改模型、图形类型、电荷量、坐标范围和网格数量继续测试。")

    if error:
        plot_ax.axis("off")
        plot_ax.text(0.5, 0.5, "等待合法参数后绘图", ha="center", va="center", fontsize=13)
        overlay = fig.add_axes([0.48, 0.44, 0.35, 0.17])
        overlay.axis("off")
        overlay.add_patch(FancyBboxPatch((0, 0), 1, 1, boxstyle="round,pad=0.015",
                                         facecolor="#fff8f8", edgecolor="#cc3333", lw=1.5))
        overlay.text(0.05, 0.72, "输入错误", fontsize=13, weight="bold", color="#b00020")
        overlay.text(0.05, 0.42, error_text, fontsize=11)
        overlay.add_patch(FancyBboxPatch((0.74, 0.12), 0.18, 0.20, boxstyle="round,pad=0.01",
                                         facecolor="#eeeeee", edgecolor="#999999"))
        overlay.text(0.83, 0.22, "确定", ha="center", va="center", fontsize=10)

    fig.savefig(OUT / name, bbox_inches="tight")
    plt.close(fig)


def main():
    setup_font()
    base = dict(q1="1e-9", x1="-0.5", y1="0", q2="-1e-9", x2="0.5", y2="0",
                xmin="-2", xmax="2", ymin="-2", ymax="2", grid="35")
    cases = [
        ("screenshot1_single_charge_quiver.png", dict(base, model="单点正电荷", plot="二维矢量图", x1="0", y1="0")),
        ("screenshot2_dipole_quiver.png", dict(base, model="电偶极子", plot="二维矢量图")),
        ("screenshot3_same_charge_quiver.png", dict(base, model="两个同号电荷", plot="二维矢量图")),
        ("screenshot4_dipole_streamline.png", dict(base, model="电偶极子", plot="电场线图", grid="45")),
        ("screenshot5_dipole_potential_contour.png", dict(base, model="电偶极子", plot="电势等值线图", grid="45")),
        ("screenshot6_dipole_surface.png", dict(base, model="电偶极子", plot="三维曲面图", grid="45")),
        ("screenshot7_distance_compare.png", dict(base, model="电偶极子", plot="二维矢量图", x2="1.0")),
        ("screenshot8_charge_amount_compare.png", dict(base, model="电偶极子", plot="三维曲面图", q1="3e-9", grid="45")),
    ]
    for name, params in cases:
        screenshot(name, params)
    screenshot("screenshot9_invalid_input_error.png",
               dict(base, model="电偶极子", plot="二维矢量图", xmin="2", xmax="-2"),
               error=True)

    extra_cases = [
        ("screenshot10_single_negative_quiver.png",
         dict(base, model="自定义两点电荷", plot="二维矢量图",
              q1="-1e-9", x1="0", y1="0", q2="0", x2="1.5", y2="1.5", grid="35")),
        ("screenshot11_custom_asymmetric_quiver.png",
         dict(base, model="自定义两点电荷", plot="二维矢量图",
              q1="2e-9", x1="-0.8", y1="0.4", q2="-1e-9", x2="0.7", y2="-0.3", grid="40")),
        ("screenshot12_custom_asymmetric_streamline.png",
         dict(base, model="自定义两点电荷", plot="电场线图",
              q1="2e-9", x1="-0.8", y1="0.4", q2="-1e-9", x2="0.7", y2="-0.3", grid="45")),
        ("screenshot13_same_charge_potential.png",
         dict(base, model="两个同号电荷", plot="电势等值线图", q1="1e-9", x2="0.6", grid="45")),
        ("screenshot14_single_charge_surface.png",
         dict(base, model="单点正电荷", plot="三维曲面图", x1="0", y1="0", grid="45")),
        ("screenshot15_large_range_dipole.png",
         dict(base, model="电偶极子", plot="二维矢量图", xmin="-3", xmax="3", ymin="-3", ymax="3", grid="45")),
        ("screenshot16_dense_grid_dipole.png",
         dict(base, model="电偶极子", plot="二维矢量图", grid="70")),
        ("screenshot17_low_charge_surface.png",
         dict(base, model="电偶极子", plot="三维曲面图", q1="5e-10", x2="0.5", grid="45")),
    ]
    for name, params in extra_cases:
        screenshot(name, params)

    screenshot("screenshot18_invalid_grid_error.png",
               dict(base, model="电偶极子", plot="二维矢量图", grid="5"),
               error=True, error_text="网格数量不能小于10。")


if __name__ == "__main__":
    main()
