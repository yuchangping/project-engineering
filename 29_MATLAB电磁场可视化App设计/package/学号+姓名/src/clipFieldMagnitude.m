function Eclip = clipFieldMagnitude(E, percentileValue)
%CLIPFIELDMAGNITUDE Limit large field values for readable plots.

if nargin < 2
    percentileValue = 95;
end

finiteE = E(isfinite(E));
if isempty(finiteE)
    Eclip = E;
    return
end

limitValue = prctile(finiteE(:), percentileValue);
if limitValue <= 0
    Eclip = E;
else
    Eclip = min(E, limitValue);
end

end
