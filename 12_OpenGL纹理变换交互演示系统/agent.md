# Agent Project Guide

## 技术栈与框架

- 语言：C++17 或更高版本。
- 图形 API：OpenGL 3.3 Core Profile。
- 窗口与输入：GLFW。
- OpenGL 函数加载：GLAD。
- 数学库：当前使用本地 `Mat4`/`Vec3` 工具；后续可在网络稳定时切换为 GLM。
- 图片加载：stb_image。
- 构建系统：CMake。
- Windows 编译器：MinGW-w64 GCC。
- 构建后端：Ninja。
- Python 生成依赖：GLAD 生成器需要 `jinja2`。
- 推荐开发环境：VS Code + CMake Tools，或其他支持 CMake 的 C++ IDE。

## 项目结构约定

```text
src/        C++ 源代码
assets/     纹理、图片等资源文件
docs/       项目文档
build/      本地构建输出，不提交为核心材料
```

## 代码风格约定

- 使用 C++17 标准。
- 文件名使用小写字母和下划线，例如 `main.cpp`、`shader_utils.h`。
- 变量名使用 `camelCase`，例如 `modelMatrix`、`textureId`。
- 常量使用 `k` 前缀或 `constexpr`，例如 `constexpr int kWindowWidth = 800;`。
- OpenGL 对象 ID 使用 `unsigned int` 或 `GLuint`。
- 初始化 OpenGL 对象后，及时检查关键步骤是否失败。
- 着色器编译和链接必须输出错误日志。
- 资源路径集中管理，避免在多个位置散落硬编码路径。
- 控制逻辑、渲染逻辑、资源加载逻辑尽量分段清晰。
- 注释只解释不直观的图形学步骤，不重复代码本身。

## 已知陷阱

- OpenGL Core Profile 中必须使用 VAO，否则顶点数据可能无法绘制。
- 纹理图片可能上下颠倒，使用 stb_image 时通常需要 `stbi_set_flip_vertically_on_load(true)`。
- 没有开启深度测试时，三维模型前后关系会显示错误。
- 顶点属性步长和偏移设置错误会导致模型变形、纹理错乱或黑屏。
- 着色器 uniform 名称必须与 C++ 代码中传入的名称完全一致。
- 矩阵乘法顺序会影响最终变换效果。
- 缩放值不能变成 0 或负数，否则模型可能消失或翻转。
- 相机距离太近时，模型可能被近裁剪面裁掉。
- 资源相对路径依赖程序运行目录，建议从项目根目录运行程序。
- Windows 环境下依赖库路径不统一，CMake 配置要尽量明确。
- 新安装 CMake、MinGW-w64、Ninja 后，旧终端可能无法立即识别命令；重新打开终端后再使用短命令。
- 如果 PATH 未刷新，可以临时使用工具的绝对路径完成配置和构建。
- GLAD 通过 CMake 生成源码时依赖 Python 包 `jinja2`，缺失时会出现 `ModuleNotFoundError: No module named 'jinja2'`。
- 阶段 2 提供 `--shader-error-test` 参数用于验证着色器错误日志；这不是正常演示模式。
- GitHub 网络不稳定时，避免新增必须在线拉取的依赖；阶段 3 已用本地矩阵工具替代 GLM。
- 纹理文件路径固定为 `assets/student_info_texture.png`，运行程序时需要从项目根目录启动。
- 如果中文占位纹理生成后显示问号，优先检查脚本文本编码或使用 Unicode 转义生成文字。
- 平移控制使用 `position` 状态和 `deltaTime`，当前按键为 `A/D`、`W/S`、`Q/E`。
- 旋转控制使用 `rotation` 状态和 `deltaTime`，当前按键为 `I/K`、`J/L`、`U/O`。
- 缩放控制使用 `scaleValue` 状态和 `deltaTime`，当前按键为 `Z/X`；`R` 重置位置、旋转和缩放。
- 综合演示前运行 `.\build.bat`，再运行 `.\run.bat` 手动检查贴图、平移、旋转、缩放和重置。
- 程序包含屏幕测试引导，提示图资源为 `assets/guide_00.png` 到 `assets/guide_15.png`。

## 关键指令

以下命令以项目根目录为执行位置。

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

如果当前 PowerShell 还没有识别 `cmake`，优先运行项目提供的脚本：

```powershell
.\build.bat
```

运行占位程序或最终程序：

```powershell
.\build\OpenGLTransformTexture.exe
```

运行程序时优先从项目根目录启动，确保相对资源路径可用。

## 必跑命令

每次修改核心渲染代码后至少执行：

```powershell
cmake --build build
```

每次调整 CMake 或依赖路径后执行：

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

如果 GLAD 生成时报缺少 `jinja2`，执行：

```powershell
python -m pip install jinja2
```

验证着色器错误日志：

```powershell
.\build\OpenGLTransformTexture.exe --shader-error-test
```

## 维护原则

- 保持程序入口简单，避免把大量无关逻辑堆进 `main` 的渲染循环。
- 新增功能前先确认是否影响纹理显示、模型变换和窗口输入。
- 不把个人身份信息、临时作业说明、演示视频状态写入本文件。
- 不把经常变动的任务进度写入本文件。
- 不复制第三方库完整文档到本文件。
