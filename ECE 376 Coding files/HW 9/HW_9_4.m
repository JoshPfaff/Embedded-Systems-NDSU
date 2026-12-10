%% -------------------------------
% Drummer Trainer Analysis
% -------------------------------
clc;
clear;
close all;

% Paste your 1-minute data here (ms between beats)
data = [
1005,
952,
897,
992,
1035,
965,
1019,
1159,
1059,
1031,
1036,
1098,
1167,
977,
1138,
1032,
1035,
1007,
993,
954,
1060,
978,
1093,
1018,
1009,
1124,
1064,
1056,
1003,
998,
993,
1066,
1021,
1036,
1152,
1058,
1012,
1044,
1055,
942,
1057,
964,
1081,
921,
941,
980,
961,
949,
911,
892,
914,
927,
919,
892,
1003,
878,
962,
1134,
916];

n = length(data);

if n < 40
    error('You need at least 40 beats so you can compare the first 20 and last 20.');
end

beats = 1:n;

%% -------------------------------------------------
% GRAPH: beat number vs time between beats
%% -------------------------------------------------
figure;
plot(beats, data, 'o-');
xlabel('Beat Number');
ylabel('Time Between Beats (ms)');
title('Drumming Consistency Over Time');
grid on;

%% -------------------------------------------------
% POPULATIONS
% A = first 20 beats
% B = last 20 beats
%% -------------------------------------------------
A = data(1:20);
B = data(end-19:end);

nA = length(A);
nB = length(B);

%% -------------------------------------------------
% MEANS AND STANDARD DEVIATIONS
%% -------------------------------------------------
meanA = sum(A) / nA;
meanB = sum(B) / nB;

% sample standard deviations
stdA = sqrt(sum((A - meanA).^2) / (nA - 1));
stdB = sqrt(sum((B - meanB).^2) / (nB - 1));

varA = stdA^2;
varB = stdB^2;

%% -------------------------------------------------
% INDIVIDUAL TEST
% Probability that a random element of A is more than a random element of B
%
% Class-style test:
% t_ind = (meanA - meanB) / sqrt(stdA^2 + stdB^2)
%
% p-value approximated using normal distribution
%% -------------------------------------------------
t_ind = (meanA - meanB) / sqrt(varA + varB);

% one-sided probability approximation without tcdf
p_ind = 1 - normal_cdf_approx(t_ind);

%% -------------------------------------------------
% POPULATION TEST
% Probability that Population A has a mean higher than Population B
%
% Welch-style standard error:
% t_pop = (meanA - meanB) / sqrt(varA/nA + varB/nB)
%
% p-value approximated using normal distribution
%% -------------------------------------------------
t_pop = (meanA - meanB) / sqrt((varA / nA) + (varB / nB));

% one-sided probability approximation without tcdf
p_pop = 1 - normal_cdf_approx(t_pop);

%% -------------------------------------------------
% DISPLAY RESULTS
%% -------------------------------------------------
fprintf('----------------------------------------\n');
fprintf('Drummer Trainer Analysis\n');
fprintf('----------------------------------------\n');
fprintf('Total beats collected = %d\n\n', n);

fprintf('Population A = first 20 beats\n');
fprintf('Population B = last 20 beats\n\n');

fprintf('Mean A = %.3f ms\n', meanA);
fprintf('Std Dev A = %.3f ms\n\n', stdA);

fprintf('Mean B = %.3f ms\n', meanB);
fprintf('Std Dev B = %.3f ms\n\n', stdB);

fprintf('Individual test:\n');
fprintf('t_ind = %.4f\n', t_ind);
fprintf('P(random A > random B) ≈ %.4f\n\n', p_ind);

fprintf('Population test:\n');
fprintf('t_pop = %.4f\n', t_pop);
fprintf('P(mean A > mean B) ≈ %.4f\n\n', p_pop);

%% -------------------------------------------------
% INTERPRETATION
%% -------------------------------------------------
if meanA > meanB
    fprintf('Interpretation: early beats are slower than late beats on average.\n');
else
    fprintf('Interpretation: early beats are faster than or equal to late beats on average.\n');
end

if p_pop > 0.95
    fprintf('There is strong evidence that the mean of A is greater than the mean of B.\n');
elseif p_pop > 0.90
    fprintf('There is moderate evidence that the mean of A is greater than the mean of B.\n');
else
    fprintf('There is weak evidence that the mean of A is greater than the mean of B.\n');
end

%% -------------------------------------------------
% OPTIONAL: show the two groups on a second graph
%% -------------------------------------------------
figure;
plot(1:20, A, 'o-');
hold on;
plot(1:20, B, 's-');
xlabel('Beat Number Within Group');
ylabel('Time Between Beats (ms)');
title('First 20 Beats vs Last 20 Beats');
legend('Population A: First 20', 'Population B: Last 20', 'Location', 'best');
grid on;

%% -------------------------------------------------
% LOCAL FUNCTION
% Normal CDF approximation using erf
%% -------------------------------------------------
function p = normal_cdf_approx(x)
    p = 0.5 * (1 + erf(x / sqrt(2)));
end