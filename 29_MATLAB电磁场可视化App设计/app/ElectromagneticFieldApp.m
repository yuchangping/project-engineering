classdef ElectromagneticFieldApp < matlab.apps.AppBase
    %ELECTROMAGNETICFIELDAPP Interactive electric field visualization app.

    properties (Access = public)
        UIFigure matlab.ui.Figure
        MainGrid matlab.ui.container.GridLayout
        WelcomePanel matlab.ui.container.Panel
        WorkPanel matlab.ui.container.Panel
        ResultPanel matlab.ui.container.Panel
        UIAxes matlab.ui.control.UIAxes
        StatsTable matlab.ui.control.Table
        ModelDropDown matlab.ui.control.DropDown
        PlotTypeDropDown matlab.ui.control.DropDown
        Q1Edit matlab.ui.control.NumericEditField
        X1Edit matlab.ui.control.NumericEditField
        Y1Edit matlab.ui.control.NumericEditField
        Q2Edit matlab.ui.control.NumericEditField
        X2Edit matlab.ui.control.NumericEditField
        Y2Edit matlab.ui.control.NumericEditField
        XMinEdit matlab.ui.control.NumericEditField
        XMaxEdit matlab.ui.control.NumericEditField
        YMinEdit matlab.ui.control.NumericEditField
        YMaxEdit matlab.ui.control.NumericEditField
        GridSlider matlab.ui.control.Slider
        GridEdit matlab.ui.control.NumericEditField
        MessageArea matlab.ui.control.TextArea
    end

    properties (Access = private)
        LastFigureFile string = ""
    end

    methods (Access = private)
        function params = readParams(app)
            params = struct( ...
                "model", string(app.ModelDropDown.Value), ...
                "plotType", string(app.PlotTypeDropDown.Value), ...
                "xMin", app.XMinEdit.Value, ...
                "xMax", app.XMaxEdit.Value, ...
                "yMin", app.YMinEdit.Value, ...
                "yMax", app.YMaxEdit.Value, ...
                "gridCount", round(app.GridEdit.Value), ...
                "q1", app.Q1Edit.Value, ...
                "x1", app.X1Edit.Value, ...
                "y1", app.Y1Edit.Value, ...
                "q2", app.Q2Edit.Value, ...
                "x2", app.X2Edit.Value, ...
                "y2", app.Y2Edit.Value);
        end

        function runCalculation(app, ~)
            addpath("src");
            params = app.readParams();
            [isValid, message, params] = validateInputs(params);
            app.GridEdit.Value = params.gridCount;
            app.GridSlider.Value = params.gridCount;

            if ~isValid
                uialert(app.UIFigure, message, "输入错误");
                return
            end

            [X, Y] = createFieldGrid(params.xMin, params.xMax, ...
                params.yMin, params.yMax, params.gridCount);
            charges = buildCharges(params);
            [Ex, Ey, E] = calcMultiChargeField(charges, X, Y);
            V = calcPotential(charges, X, Y);

            if strcmp(string(params.plotType), "三维曲面图")
                plotField3D(app.UIAxes, X, Y, E, "电场强度三维曲面图");
            else
                plotField2D(app.UIAxes, X, Y, Ex, Ey, E, V, charges, ...
                    params.plotType, params.model + " - " + params.plotType);
            end

            app.StatsTable.Data = { ...
                "模型", char(params.model); ...
                "图形", char(params.plotType); ...
                "最大 |E|", sprintf("%.4g", max(E(:), [], "omitnan")); ...
                "最小 |E|", sprintf("%.4g", min(E(:), [], "omitnan")); ...
                "网格数量", sprintf("%d", params.gridCount); ...
                "提示", char(message)};
            app.MessageArea.Value = { ...
                "运行完成。"; ...
                "正电荷用红色标记，负电荷用蓝色标记。"; ...
                "三维曲面图对极大值进行了显示限制，便于观察整体分布。"};
        end

        function clearResult(app, ~)
            cla(app.UIAxes);
            app.StatsTable.Data = cell(0, 2);
            app.MessageArea.Value = {"已清空结果。"};
        end

        function saveCurrentFigure(app, ~)
            outputDir = fullfile("assets", "report_figures");
            if ~exist(outputDir, "dir")
                mkdir(outputDir);
            end
            filename = "app_result_" + datestr(now, "yyyymmdd_HHMMSS") + ".jpg";
            exportgraphics(app.UIAxes, fullfile(outputDir, filename), "Resolution", 300);
            app.LastFigureFile = fullfile(outputDir, filename);
            app.MessageArea.Value = {"图片已保存："; char(app.LastFigureFile)};
        end

        function enterSystem(app, ~)
            app.WelcomePanel.Visible = "off";
            app.WorkPanel.Visible = "on";
            app.ResultPanel.Visible = "on";
        end

        function backHome(app, ~)
            app.WelcomePanel.Visible = "on";
            app.WorkPanel.Visible = "off";
            app.ResultPanel.Visible = "off";
        end

        function syncGridFromSlider(app, ~)
            app.GridEdit.Value = round(app.GridSlider.Value);
        end

        function syncGridFromEdit(app, ~)
            value = round(app.GridEdit.Value);
            value = min(max(value, 10), 80);
            app.GridEdit.Value = value;
            app.GridSlider.Value = value;
        end

        function createComponents(app)
            app.UIFigure = uifigure("Name", "电磁场可视化系统", ...
                "Position", [100 100 1180 720]);
            app.MainGrid = uigridlayout(app.UIFigure, [1 2]);
            app.MainGrid.ColumnWidth = {330, "1x"};
            app.MainGrid.RowHeight = {"1x"};

            app.WelcomePanel = uipanel(app.MainGrid, "Title", "欢迎界面");
            app.WelcomePanel.Layout.Row = 1;
            app.WelcomePanel.Layout.Column = [1 2];
            welcomeGrid = uigridlayout(app.WelcomePanel, [8 1]);
            welcomeGrid.RowHeight = {70, 70, 40, 40, 40, 40, 60, "1x"};
            welcomeGrid.Padding = [42 34 42 34];

            uilabel(welcomeGrid, "Text", "MATLAB 在电磁场课程中的应用", ...
                "FontSize", 26, "FontWeight", "bold", "HorizontalAlignment", "center");
            uilabel(welcomeGrid, "Text", "基于 App Designer 的典型电荷分布电场可视化系统设计", ...
                "FontSize", 18, "HorizontalAlignment", "center");
            uilabel(welcomeGrid, "Text", "作者：请填写姓名", "FontSize", 15, ...
                "HorizontalAlignment", "center");
            uilabel(welcomeGrid, "Text", "学号姓名：请填写学号+姓名", "FontSize", 15, ...
                "HorizontalAlignment", "center");
            uilabel(welcomeGrid, "Text", "日期：2026 年 5 月    版本：V1.0", ...
                "FontSize", 15, "HorizontalAlignment", "center");
            uilabel(welcomeGrid, "Text", "logo：assets/logo.png", ...
                "FontSize", 14, "HorizontalAlignment", "center");
            enterButton = uibutton(welcomeGrid, "Text", "进入系统", ...
                "FontSize", 16, "ButtonPushedFcn", @(src, event) app.enterSystem(event));

            app.WorkPanel = uipanel(app.MainGrid, "Title", "参数设置");
            app.WorkPanel.Layout.Row = 1;
            app.WorkPanel.Layout.Column = 1;
            app.WorkPanel.Visible = "off";
            grid = uigridlayout(app.WorkPanel, [18 2]);
            grid.RowHeight = repmat({30}, 1, 18);
            grid.ColumnWidth = {105, "1x"};

            uilabel(grid, "Text", "模型类型");
            app.ModelDropDown = uidropdown(grid, "Items", ...
                ["单点正电荷", "电偶极子", "两个同号电荷", "自定义两点电荷"], ...
                "Value", "电偶极子");
            uilabel(grid, "Text", "图形类型");
            app.PlotTypeDropDown = uidropdown(grid, "Items", ...
                ["二维矢量图", "电场线图", "电势等值线图", "三维曲面图"], ...
                "Value", "二维矢量图");
            uilabel(grid, "Text", "q1 / C");
            app.Q1Edit = uieditfield(grid, "numeric", "Value", 1e-9);
            uilabel(grid, "Text", "x1 / m");
            app.X1Edit = uieditfield(grid, "numeric", "Value", -0.5);
            uilabel(grid, "Text", "y1 / m");
            app.Y1Edit = uieditfield(grid, "numeric", "Value", 0);
            uilabel(grid, "Text", "q2 / C");
            app.Q2Edit = uieditfield(grid, "numeric", "Value", -1e-9);
            uilabel(grid, "Text", "x2 / m");
            app.X2Edit = uieditfield(grid, "numeric", "Value", 0.5);
            uilabel(grid, "Text", "y2 / m");
            app.Y2Edit = uieditfield(grid, "numeric", "Value", 0);
            uilabel(grid, "Text", "x 最小");
            app.XMinEdit = uieditfield(grid, "numeric", "Value", -2);
            uilabel(grid, "Text", "x 最大");
            app.XMaxEdit = uieditfield(grid, "numeric", "Value", 2);
            uilabel(grid, "Text", "y 最小");
            app.YMinEdit = uieditfield(grid, "numeric", "Value", -2);
            uilabel(grid, "Text", "y 最大");
            app.YMaxEdit = uieditfield(grid, "numeric", "Value", 2);
            uilabel(grid, "Text", "网格数量");
            app.GridEdit = uieditfield(grid, "numeric", "Value", 35, ...
                "ValueChangedFcn", @(src, event) app.syncGridFromEdit(event));
            uilabel(grid, "Text", "网格滑块");
            app.GridSlider = uislider(grid, "Limits", [10 80], "Value", 35, ...
                "ValueChangedFcn", @(src, event) app.syncGridFromSlider(event));

            runButton = uibutton(grid, "Text", "运行计算", ...
                "ButtonPushedFcn", @(src, event) app.runCalculation(event));
            clearButton = uibutton(grid, "Text", "清空图形", ...
                "ButtonPushedFcn", @(src, event) app.clearResult(event));
            saveButton = uibutton(grid, "Text", "保存图片", ...
                "ButtonPushedFcn", @(src, event) app.saveCurrentFigure(event));
            homeButton = uibutton(grid, "Text", "返回首页", ...
                "ButtonPushedFcn", @(src, event) app.backHome(event));
            runButton.Layout.Column = 1;
            clearButton.Layout.Column = 2;
            saveButton.Layout.Column = 1;
            homeButton.Layout.Column = 2;

            app.ResultPanel = uipanel(app.MainGrid, "Title", "结果显示");
            app.ResultPanel.Layout.Row = 1;
            app.ResultPanel.Layout.Column = 2;
            app.ResultPanel.Visible = "off";
            resultGrid = uigridlayout(app.ResultPanel, [3 1]);
            resultGrid.RowHeight = {"1x", 120, 80};
            app.UIAxes = uiaxes(resultGrid);
            app.StatsTable = uitable(resultGrid);
            app.StatsTable.ColumnName = {"项目", "数值"};
            app.MessageArea = uitextarea(resultGrid, "Editable", "off", ...
                "Value", {"等待运行。"});
        end
    end

    methods (Access = public)
        function app = ElectromagneticFieldApp
            createComponents(app);
        end

        function delete(app)
            if isvalid(app.UIFigure)
                delete(app.UIFigure);
            end
        end
    end
end
