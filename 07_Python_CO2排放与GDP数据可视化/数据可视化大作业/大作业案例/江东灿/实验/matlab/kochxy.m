figure;
mov=avifile('video1.avi')
set(gcf,'Color','w','DoubleBuffer','on');
z=[0,1];
N=20;
hp=plot(real(z),imag(z),'r')
axis([0,1,0,1],'square');
for n=1:4;
    [z,A]=kochxy1(z);
    d=abs(z(2)-z(1));
    dd=d/N;
    for k=1:N;
        F=getFrame(gcf);
        mov=addframe(mov,F);
        z(3:4:end)=z(3:4:end)+dd*exp(i*A);
        set(hp,'Xdata',real(z),'Ydata',imag(z));
        pause(0.2);
    end
end
mov=close(mov);
