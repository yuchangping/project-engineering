% Main entry for MATLAB electric field visualization project.
% Run from the project root:
%   addpath("src")
%   main

clear; clc; close all;
addpath("src");

fprintf("Current folder: %s\n", pwd);

params = struct( ...
    "model", "电偶极子", ...
    "plotType", "二维矢量图", ...
    "xMin", -2, "xMax", 2, ...
    "yMin", -2, "yMax", 2, ...
    "gridCount", 35, ...
    "q1", 1e-9, "x1", -0.5, "y1", 0, ...
    "q2", -1e-9, "x2", 0.5, "y2", 0);

[isValid, message, params] = validateInputs(params);
fprintf("Input check: %s\n", message);
if ~isValid
    error("main:InvalidInput", "%s", message);
end

[X, Y] = createFieldGrid(params.xMin, params.xMax, params.yMin, params.yMax, params.gridCount);
charges = buildCharges(params);
[Ex, Ey, E] = calcMultiChargeField(charges, X, Y);
V = calcPotential(charges, X, Y);

figure("Color", "w", "Name", "Dipole electric field");
ax = axes;
plotField2D(ax, X, Y, Ex, Ey, E, V, charges, "二维矢量图", ...
    "电偶极子二维电场矢量图");

figure("Color", "w", "Name", "Dipole potential contour");
ax = axes;
plotField2D(ax, X, Y, Ex, Ey, E, V, charges, "电势等值线图", ...
    "电偶极子电势等值线图");

figure("Color", "w", "Name", "Field magnitude surface");
ax = axes;
plotField3D(ax, X, Y, E, "电场强度三维曲面图");

fprintf("Demo finished. Run generateChapter2Figures to export report images.\n");
