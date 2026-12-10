dt = 0.001;
t = [-30:dt:30]' + 1e-9;
h1 = (1/(2*pi)) * sin(6*t) ./ t;
h2 = (1/(2*pi)) * sin(4*t) ./ t;
h3 = (-1/pi) * sin(2*t) ./ t;
h = h1 + h2 + h3;

w = [0:0.01:10]'; 
s = j*w;
T = dt; 
z = exp(s*T);

Gw = 0*w; 
for i = 1:length(h)     
    Gw = Gw + h(i) * z .^ (1-i) * dt;     
end 
plot(w,abs(Gw))
hold on
plot([2,4],[1,1],'r--')
plot([4,6],[0.5,0.5],'r--')
xlabel('Frequency (rad/sec)') 
ylabel('Gain');