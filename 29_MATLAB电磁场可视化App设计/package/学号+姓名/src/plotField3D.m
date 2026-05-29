function plotField3D(ax, X, Y, E, titleText)
%PLOTFIELD3D Draw clipped electric field magnitude surface.

if isempty(ax)
    figure("Color", "w");
    ax = axes;
end

cla(ax);
Eclip = clipFieldMagnitude(E, 95);
surf(ax, X, Y, Eclip, "EdgeColor", "none");
colormap(ax, "turbo");
colorbar(ax);
grid(ax, "on");
xlabel(ax, "x / m");
ylabel(ax, "y / m");
zlabel(ax, "|E| / (N/C)");
title(ax, titleText);
view(ax, 42, 28);

end
