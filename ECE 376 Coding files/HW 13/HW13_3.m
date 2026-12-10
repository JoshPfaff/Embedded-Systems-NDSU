w = [0:0.01:10]';
s = j*w; 
Gs = 10*s ./ ( (s+1+j*6).*(s+1-j*6) );  

T = 0.01; 
z = exp(s*T); 
Gz = 0.09896*(z-1) ./ ( z.^2 - 1.9766*z + 0.9802 ); 
plot(w,abs(Gs),'b',w,abs(Gz),'r'); 
xlabel('Frequency (rad/sec)') 
ylabel('Gain');