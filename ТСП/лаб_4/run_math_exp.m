T=[0 10];
m0=[1.5 2 0];
[t,m]=ode45('math_exp',T,m0);
plot(t,m),grid,title('Графики математических ожиданий'),legend('m1','m2','m3')
