subplot(141);surf(peaks(30));camlight(43,120);
xlabel('(a)');
subplot(142);surf(peaks(30));light('Color','r');
xlabel('(b)');
subplot(143);surf(peaks(30));lighting('phong');
xlabel('(c)');
subplot(144);surf(peaks(30));material dull;
xlabel('(d)');