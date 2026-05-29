[x,y,z]=peaks(30);
figure;
subplot(131);mesh(x,y,z);view(-49,36);xlim([-3,3]);ylim([-3,3]);
xlabel('(a)');
subplot(132);surf(x,y,z);view([3,2,1]);xlim([-3,3]);ylim([-3,3]);
xlabel('(b)');
subplot(133);surf(x,y,z);view(2);xlim([-3,3]);ylim([-3,3]);
xlabel('(c)');

