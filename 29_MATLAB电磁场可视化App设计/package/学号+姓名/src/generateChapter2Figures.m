function generateChapter2Figures()
%GENERATECHAPTER2FIGURES Export the six Chapter 2 report figures.
% Run from project root:
%   addpath("src")
%   generateChapter2Figures

close all;
if ~exist(fullfile("assets", "report_figures"), "dir")
    mkdir(fullfile("assets", "report_figures"));
end

[X, Y] = createFieldGrid(-2, 2, -2, 2, 41);

% Figure 2-1: single positive charge quiver.
charges = [1e-9, 0, 0];
[Ex, Ey, E] = calcMultiChargeField(charges, X, Y);
V = calcPotential(charges, X, Y);
fig = figure("Visible", "off", "Color", "w");
plotField2D(axes("Parent", fig), X, Y, Ex, Ey, E, V, charges, "二维矢量图", ...
    "图 2-1 单点电荷二维电场矢量图");
saveReportFigure(fig, "fig2_1_single_charge_quiver.jpg");
close(fig);

% Figure 2-2: two custom charges quiver.
charges = [1e-9, -0.5, 0; -1e-9, 0.5, 0];
[Ex, Ey, E] = calcMultiChargeField(charges, X, Y);
V = calcPotential(charges, X, Y);
fig = figure("Visible", "off", "Color", "w");
plotField2D(axes("Parent", fig), X, Y, Ex, Ey, E, V, charges, "二维矢量图", ...
    "图 2-2 两点电荷二维电场矢量图");
saveReportFigure(fig, "fig2_2_two_charge_quiver.jpg");
close(fig);

% Figure 2-3: dipole field lines.
fig = figure("Visible", "off", "Color", "w");
plotField2D(axes("Parent", fig), X, Y, Ex, Ey, E, V, charges, "电场线图", ...
    "图 2-3 电偶极子电场线图");
saveReportFigure(fig, "fig2_3_dipole_field.jpg");
close(fig);

% Figure 2-4: equal-sign potential contour.
chargesSame = [1e-9, -0.5, 0; 1e-9, 0.5, 0];
[ExSame, EySame, ESame] = calcMultiChargeField(chargesSame, X, Y);
VSame = calcPotential(chargesSame, X, Y);
fig = figure("Visible", "off", "Color", "w");
plotField2D(axes("Parent", fig), X, Y, ExSame, EySame, ESame, VSame, chargesSame, ...
    "电势等值线图", "图 2-4 等量同号电荷电势等值线图");
saveReportFigure(fig, "fig2_4_potential_contour.jpg");
close(fig);

% Figure 2-5: field magnitude surface.
fig = figure("Visible", "off", "Color", "w");
plotField3D(axes("Parent", fig), X, Y, E, "图 2-5 电场强度三维曲面图");
saveReportFigure(fig, "fig2_5_field_surface.jpg");
close(fig);

% Figure 2-6: parameter comparison.
fig = figure("Visible", "off", "Color", "w", "Position", [100 100 1200 420]);
distances = [0.4, 0.7, 1.0];
for idx = 1:numel(distances)
    d = distances(idx);
    compareCharges = [1e-9, -d, 0; -1e-9, d, 0];
    [ExC, EyC, EC] = calcMultiChargeField(compareCharges, X, Y);
    VC = calcPotential(compareCharges, X, Y);
    ax = subplot(1, 3, idx, "Parent", fig);
    plotField2D(ax, X, Y, ExC, EyC, EC, VC, compareCharges, ...
        "二维矢量图", sprintf("距离 d = %.1f m", d));
end
sgtitle(fig, "图 2-6 参数变化对电场分布的影响");
saveReportFigure(fig, "fig2_6_parameter_compare.jpg");
close(fig);

fprintf("Chapter 2 figures exported to assets/report_figures.\n");

end
