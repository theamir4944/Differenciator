set terminal pngcairo size 1000, 700
set output 'plot3.png'
set grid
set key outside right
set samples 2000
set xlabel 'x'
set ylabel 'y'
set yrange [-2.90866:1.09134]
plot [0.5:1.5] \
  (sin((((((5)*((x)**(3)))*(1))*(3))+(9)))+(cos(((((((1)*(3))*(x))*(5))*(1))-(7)))**(3))) with lines lw 2 lc rgb '#377eb8' title 'f(x)',  ((-0.90865863552883464)+((18.145531628226337)*((x)-(1)))) with lines lw 2 lc rgb '#e41a1c' title 'tangent at x_0=1',  ((((-0.90865863552883464)+((18.145531628226337)*((x)-(1))))+(((1681.7848019645917)*(((x)-(1))**(2)))/(2)))+(((-45738.252832241)*(((x)-(1))**(3)))/(6))) with lines lw 2 lc rgb '#4daf4a' title 'Taylor (n=3)',  '-' with points pt 7 ps 2 lc rgb 'black' title '(x_0, f(x_0))'
1 -0.908659
e
