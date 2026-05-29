% MATLAB Online basic test: a + b = c
a = 2;
b = 3;
c = a + b;

fprintf("a + b = c: %g + %g = %g\n", a, b, c);

if c == 5
    disp("MATLAB is working correctly.");
else
    error("Addition test failed.");
end
