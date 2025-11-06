%Dibujo de Espacio de Trabajo de un Robot con 2 Grados de Libertad Codo Abajo
%Tramo 1 - Tramo Exterior 
clc; clear; close all;

l1 = 67; % Longitud de eslabón 1
l2 = 98; % Longitud de Eslabón 2
n_et = 100; % Número de pasos para simulación 

dq1 = (pi - 0) / (n_et - 1); % Delta q
q1_et = 0:dq1:pi;
q2_et = zeros(1, n_et);

for i = 1:n_et
    [x_et1(i), y_et1(i)] = CinematicaDirecta(q1_et(i), q2_et(i));
end

% Tramo 2
q1_et = zeros(1, n_et);
q2max = deg2rad(150); % Elección del diseñador
dq2 = (q2max - 0) / (n_et - 1);
q2_et = 0:dq2:q2max; 

for i = 1:n_et
    [x_et2(i), y_et2(i)] = CinematicaDirecta(q1_et(i), q2_et(i));
end

% Tramo 3
% Calculo del angulo de barrido de q1 (q1a)
phi = pi - q2max; 
R = sqrt(l1^2 + l2^2 - (2 * l1 * l2 * cos(phi)));
theta = acos((l1^2 + R^2 - l2^2) / (2 * l1 * R));
q1a = pi - theta; 
dq3 = (q1a - 0) / (n_et - 1);
q1_et = 0:dq3:q1a;
q2_et = q2max * ones(1, n_et); 

for i = 1:n_et
    [x_et3(i), y_et3(i)] = CinematicaDirecta(q1_et(i), q2_et(i));
end

% Tramo 4
dx = (-(l1 + l2) - (-R)) / (n_et - 1);
x_et4 = -R:dx:-(l1 + l2);
y_et4 = zeros(1, n_et); 

figure, plot(x_et1, y_et1, 'r'), grid, xlabel('x(m)'), ylabel('y(m)');
hold on;
plot(x_et2, y_et2, 'g');
hold on;
plot(x_et3, y_et3, 'b');
hold on; 
plot(x_et4, y_et4, 'm');
axis equal;

function [x, y] = CinematicaDirecta(q1, q2)
    l1 = 67;
    l2 = 98;
    x = l1 * cos(q1) + l2 * cos(q1 + q2);
    y = l1 * sin(q1) + l2 * sin(q1 + q2);
end