function [X, Y] = createFieldGrid(xMin, xMax, yMin, yMax, gridCount)
%CREATEFIELDGRID Create a regular 2-D mesh for field calculation.

x = linspace(xMin, xMax, gridCount);
y = linspace(yMin, yMax, gridCount);
[X, Y] = meshgrid(x, y);

end
