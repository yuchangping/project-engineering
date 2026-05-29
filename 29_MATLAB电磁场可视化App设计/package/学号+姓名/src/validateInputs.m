function [isValid, message, params] = validateInputs(params)
%VALIDATEINPUTS Validate model, grid, range and charge parameters.
%   params is a struct used by scripts or App callbacks.

isValid = false;
message = "";

requiredFields = ["model", "plotType", "xMin", "xMax", "yMin", "yMax", ...
    "gridCount", "q1", "x1", "y1", "q2", "x2", "y2"];

for fieldName = requiredFields
    if ~isfield(params, fieldName)
        message = "缺少参数：" + fieldName;
        return
    end
end

numericFields = ["xMin", "xMax", "yMin", "yMax", "gridCount", ...
    "q1", "x1", "y1", "q2", "x2", "y2"];
for fieldName = numericFields
    value = params.(fieldName);
    if isempty(value) || ~isnumeric(value) || ~isscalar(value) || ~isfinite(value)
        message = "参数必须为有限数字：" + fieldName;
        return
    end
end

if params.xMin >= params.xMax || params.yMin >= params.yMax
    message = "坐标范围最小值必须小于最大值。";
    return
end

if params.gridCount < 10
    message = "网格数量不能小于 10。";
    return
end

if params.gridCount > 80
    params.gridCount = 80;
    message = "网格数量已自动限制为 80，避免运行过慢。";
else
    message = "输入参数合法。";
end

validModels = ["单点正电荷", "电偶极子", "两个同号电荷", "自定义两点电荷"];
if ~any(strcmp(string(params.model), validModels))
    message = "请选择合法的模型类型。";
    return
end

validPlots = ["二维矢量图", "电场线图", "电势等值线图", "三维曲面图"];
if ~any(strcmp(string(params.plotType), validPlots))
    message = "请选择合法的图形类型。";
    return
end

isValid = true;

end
