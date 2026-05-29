function [Ex, Ey, E] = calcMultiChargeField(charges, X, Y)
%CALCMULTICHARGEFIELD Superpose electric fields of multiple point charges.
%   charges is an N-by-3 matrix: [q, x0, y0].

if isempty(charges) || size(charges, 2) ~= 3
    error("calcMultiChargeField:InvalidCharges", ...
        "charges must be an N-by-3 matrix: [q, x0, y0].");
end

Ex = zeros(size(X));
Ey = zeros(size(Y));

for idx = 1:size(charges, 1)
    [Exi, Eyi] = calcPointChargeField(charges(idx, 1), ...
        charges(idx, 2), charges(idx, 3), X, Y);
    Ex = Ex + Exi;
    Ey = Ey + Eyi;
end

E = sqrt(Ex.^2 + Ey.^2);

end
