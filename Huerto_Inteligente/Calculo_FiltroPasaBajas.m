clc

Hz = 100*2*pi
a=979;
b = a;
Kv = 1;

sys=tf([Kv*a^2],[1,2*a,a^2]);
bode(sys);
bandwidth(sys)

C2=100e-9;
C1=100e-9;
R1 = roots([a^2*C1*(C2+C1*(1-Kv)),-2*a*C1,1])
R2 = 1/((a^2)*C2*C1*R1)