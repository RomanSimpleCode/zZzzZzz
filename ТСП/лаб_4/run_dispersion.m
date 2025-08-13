T=[0 20];
d0=[0 0 0 0 0 0];
[t,d]=ode45('dispersion',T,d0);
plot(t,d),grid,title('Графики дисперсий'),legend('d1','d2','d3', 'd12','d13', 'd23')
