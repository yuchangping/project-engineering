function plotField2D(ax, X, Y, Ex, Ey, E, V, charges, plotType, titleText)
%PLOTFIELD2D Draw quiver, streamline or potential contour plot.

if isempty(ax)
    figure("Color", "w");
    ax = axes;
end

cla(ax);
hold(ax, "on");

switch string(plotType)
    case "二维矢量图"
        scale = max(E(:));
        if scale > 0
            U = Ex ./ scale;
            W = Ey ./ scale;
        else
            U = Ex;
            W = Ey;
        end
        quiver(ax, X, Y, U, W, 0.8, "LineWidth", 1.0, "Color", [0.05 0.25 0.65]);
    case "电场线图"
        streamslice(ax, X, Y, Ex, Ey, 1.5);
    case "电势等值线图"
        contourf(ax, X, Y, V, 24, "LineColor", "none");
        contour(ax, X, Y, V, 12, "LineColor", [0.15 0.15 0.15], "LineWidth", 0.5);
        colorbar(ax);
    otherwise
        error("plotField2D:InvalidPlotType", "Unsupported 2-D plot type.");
end

for idx = 1:size(charges, 1)
    if charges(idx, 1) >= 0
        markerColor = [0.85 0.1 0.1];
        labelText = "+";
    else
        markerColor = [0.05 0.25 0.75];
        labelText = "-";
    end
    scatter(ax, charges(idx, 2), charges(idx, 3), 95, markerColor, "filled", ...
        "MarkerEdgeColor", "k");
    text(ax, charges(idx, 2), charges(idx, 3), labelText, ...
        "Color", "w", "FontWeight", "bold", "HorizontalAlignment", "center", ...
        "VerticalAlignment", "middle");
end

axis(ax, "equal");
axis(ax, [min(X(:)) max(X(:)) min(Y(:)) max(Y(:))]);
grid(ax, "on");
xlabel(ax, "x / m");
ylabel(ax, "y / m");
title(ax, titleText);
hold(ax, "off");

end
