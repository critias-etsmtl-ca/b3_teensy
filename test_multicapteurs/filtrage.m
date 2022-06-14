clear all;
close all ;
clc ;

Array = csvread('essai.csv');
col1 = Array(:, 1);
col2 = Array(:, 2);

Fs = 1/(1e-2) ;
F1 = 10 ;
F2 = 160 ;

t = 0 : 1/Fs : length(col2)*1/Fs - 1/Fs ;

Nfft = length(col2) ;
f = (-Nfft/2 : Nfft/2-1) * Fs/Nfft ;
COL2 = fft(col2,Nfft) ;

figure
subplot(2,2,1)
plot(f,20*log(abs(fftshift(COL2))))
xlabel('fréquence [Hz]')
ylabel('amplitude [dB]')
grid on 
title ('Signal non-filtré')

pkg load signal

lp_coef = fir1(20,10/Fs,'low') ;
y = filter(lp_coef,1,col2);
Y = fft(y,Nfft)

subplot(2,2,2)
plot(f,20*log(abs(fftshift(Y))))
xlabel('fréquence [Hz]')
ylabel('amplitude [dB]')
grid on 
title ('filtre')

subplot(2,2,3)
plot(col1,col2)
xlabel('temps [s]')
ylabel('amplitude [dB]')

truc = ifft(ifftshift(Y));
T = 0 : lenght(Y)-1 ;

subplot(2,2,4)
plot(T,Y)
xlabel('temps [s]')
ylabel('amplitude [dB]')

