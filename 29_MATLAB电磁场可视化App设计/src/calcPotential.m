function V = calcPotential(charges, X, Y)
%CALCPOTENTIAL Calculate electric potential of multiple point charges.
%   charges is an N-by-3 matrix: [q, x0, y0].

if isempty(charges) || size(charges, 2) ~= 3
    error("calcPotential:InvalidCharges", ...
        "charges must be an N-by-3 matrix: [q, x0, y0].");
end

k = 8.9875517923e9;
minRadius = 1e-3;
V = zeros(size(X));

for idx = 1:size(charges, 1)
    dx = X - charges(idx, 2);
    dy = Y - charges(idx, 3);
    r = sqrt(dx.^2 + dy.^2);
    r(r < minRadius) = minRadius;
    V = V + k .* charges(idx, 1) ./ r;
end

end
