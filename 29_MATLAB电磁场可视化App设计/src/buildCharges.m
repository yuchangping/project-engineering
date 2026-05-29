function charges = buildCharges(params)
%BUILDCHARGES Convert selected model and user parameters to charge matrix.

switch string(params.model)
    case "单点正电荷"
        charges = [params.q1, params.x1, params.y1];
    case "电偶极子"
        charges = [abs(params.q1), -abs(params.x2), 0; ...
            -abs(params.q1), abs(params.x2), 0];
    case "两个同号电荷"
        charges = [abs(params.q1), -abs(params.x2), 0; ...
            abs(params.q1), abs(params.x2), 0];
    case "自定义两点电荷"
        charges = [params.q1, params.x1, params.y1; ...
            params.q2, params.x2, params.y2];
    otherwise
        error("buildCharges:InvalidModel", "Unknown model: %s", params.model);
end

end
