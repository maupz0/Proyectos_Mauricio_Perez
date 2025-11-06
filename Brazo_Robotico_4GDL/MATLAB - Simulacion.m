clc; clear; close all;

q1 = 0;
q2 = 0;
q3 = 0;
q4 = 0;

Raw = [1 0 0; 0 0 1; 0 1 0]; % Convención SolidWorks

r0_0 = Raw * [0; 0; 0];
r0_1 = Raw * [0; 36; 0];
r1_2 = Raw * [0; 65; 0];
r2_3 = Raw * [0; 71; 0];
r3_4 = Raw * [27; 0; 0];
r4_5 = Raw * [73; 0; 0];

vlink(r0_0, r0_1, 'red');
vlink(r0_1, r1_2, 'red');
vlink(r1_2, r2_3, 'red');
vlink(r2_3, r3_4, 'red');
vlink(r3_4, r4_5, 'red');

function vlink(p1, p2, color)
    plot3([p1(1) p2(1)], [p1(2) p2(2)], [p1(3) p2(3)], color, 'LineWidth', 3);
    hold on;
    grid on;
    xlabel('X'); ylabel('Y'); zlabel('Z');
    axis equal;
end