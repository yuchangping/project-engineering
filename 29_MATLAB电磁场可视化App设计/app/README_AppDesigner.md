# App Designer 使用说明

本项目提供 `ElectromagneticFieldApp.m`，它使用 `matlab.apps.AppBase` 和 `uifigure` 控件实现 App Designer 同类界面，可直接在 MATLAB Online 中运行：

```matlab
addpath("src")
addpath("app")
runElectromagneticFieldApp
```

如课程必须提交 `.mlapp` 文件，可在 MATLAB Online 的 App Designer 中新建空白 App，将本文件的属性、组件创建代码和回调逻辑迁移到 App Designer 代码视图，并保存为：

```text
app/ElectromagneticFieldApp.mlapp
```

迁移时保持 `src/` 函数调用不变，所有图片保存路径仍使用 `assets/report_figures/`。
