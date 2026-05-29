function [Ex, Ey, E] = calcPointChargeField(q, x0, y0, X, Y)
%CALCPOINTCHARGEFIELD Calculate 2-D electric field of one point charge.
%   [Ex, Ey, E] = calcPointChargeField(q, x0, y0, X, Y) returns electric
%   field components and magnitude on grid X, Y. q is in coulombs and
%   position is in meters.

k = 8.9875517923e9;
minRadius = 1e-3;

dx = X - x0;
dy = Y - y0;
r = sqrt(dx.^2 + dy.^2);
r(r < minRadius) = minRadius;

Ex = k .* q .* dx ./ (r.^3);
Ey = k .* q .* dy ./ (r.^3);
E = sqrt(Ex.^2 + Ey.^2);

end
