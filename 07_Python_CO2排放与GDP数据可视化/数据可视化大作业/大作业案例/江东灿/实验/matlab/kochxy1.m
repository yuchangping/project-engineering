function [z1,A]=kochxy1(z)
z1=z(1);A=[];
for k=1:length(z)-1;
    A=[A,angle(z(k+1)-z(k))+pi/2];
    z1=[z1,[2*z(k)+z(k+1)]/3,[z(k)+z(k+1)]/2,[z(k)+z(k+1)*2]/3,z(k+1)];
end